#!/usr/bin/env python3
"""M17.9 automatic Ace GN output discovery, build, ELF verification and CMake linkage.

Use --auto to discover real shared-library outputs from the existing GN/Ninja graph.
No placeholder target names or artifact paths are required. The generated manifest is
written only after every selected output builds and passes AArch64 ELF checks.
"""
from __future__ import annotations
import argparse, hashlib, json, os, platform, re, shlex, subprocess, sys
from pathlib import Path


def run(cmd, cwd=None, timeout=3600):
    try:
        p = subprocess.run(cmd, cwd=cwd, text=True, stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT, timeout=timeout)
        return p.returncode, p.stdout
    except (OSError, subprocess.TimeoutExpired) as e:
        return 127, str(e)


def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open('rb') as f:
        for block in iter(lambda: f.read(1024 * 1024), b''):
            h.update(block)
    return h.hexdigest()


def quote(value: str) -> str:
    return '"' + value.replace('\\', '\\\\').replace('"', '\\"').replace(';', '\\;') + '"'


def ace_output_candidates(targets):
    terms = ('ace', 'arkui', 'declarative_frontend', 'pipeline')
    excluded = ('test', 'unittest', 'mock', 'example', 'benchmark', 'fuzz')
    return sorted(t for t in targets
                  if any(k in t.lower() for k in terms)
                  and not any(k in t.lower() for k in excluded))


def _candidate_build_graphs(root: Path):
    """Find generated Ninja graphs in Chromo and likely sibling OpenHarmony roots.

    A standalone Ace checkout does not itself provide the OpenHarmony build
    environment. Search the project plus bounded, conventional OHOS roots.
    """
    roots = [root, Path.home()]
    for p in (root.parent, root.parent.parent):
        if p not in roots:
            roots.append(p)
    for name in ('OpenHarmony', 'openharmony', 'ohos', 'HarmonyOS', 'harmonyos'):
        p = Path.home() / name
        if p.is_dir() and p not in roots:
            roots.append(p)
    found = set()
    skip = {'.git', 'node_modules', '.cache', '.gradle', '.npm', 'proc', 'sys', 'dev'}
    for base in roots:
        if not base.is_dir():
            continue
        # Avoid crawling the entire Termux prefix or shared storage. Project
        # roots are searched recursively; external roots are depth bounded.
        try:
            rel = base.resolve().relative_to(Path.home().resolve())
            external_home = base.resolve() != root.resolve()
        except ValueError:
            external_home = True
        max_depth = 7 if external_home else 12
        for current, dirs, files in os.walk(base):
            depth = len(Path(current).relative_to(base).parts)
            dirs[:] = [d for d in dirs if d not in skip]
            if depth >= max_depth:
                dirs[:] = []
            if 'build.ninja' in files:
                found.add((Path(current) / 'build.ninja').parent.resolve())
    return sorted(found)


def discover_build(root: Path, requested: Path | None, ninja_cmd):
    if requested:
        p = (root / requested).resolve()
        return p if (p / 'build.ninja').is_file() else None, []
    paths = _candidate_build_graphs(root)
    ranked = []
    diagnostics = []
    for path in paths:
        rc, output = run(ninja_cmd + ['-C', str(path), '-t', 'targets', 'all'], timeout=90)
        targets = parse_targets(output) if rc == 0 else []
        candidates = ace_output_candidates(targets)
        diagnostics.append({'path': str(path), 'ninja_ok': rc == 0,
                            'ace_outputs': len(candidates), 'sample': candidates[:8]})
        # A graph with zero Ace outputs is never selected over a graph that
        # actually exposes Ace shared objects. If all graphs are empty, retain
        # the best diagnostic candidate but report the missing OHOS graph.
        preferred_rank = 0 if ('m16.5' in str(path) or 'ace_engine' in str(path)) else 1
        ranked.append((-len(candidates), preferred_rank, len(str(path)), path))
    if not ranked:
        return None, diagnostics
    ranked.sort()
    return ranked[0][3], diagnostics


def discover_ace_root(root: Path, requested: Path) -> Path:
    p = (root / requested).resolve()
    if (p / 'BUILD.gn').is_file():
        return p
    for candidate in root.glob('**/arkui_ace_engine/BUILD.gn'):
        if '.git' not in candidate.parts and 'node_modules' not in candidate.parts:
            return candidate.parent
    return p


def discover_revision(root: Path, ace: Path):
    manifests = [root / 'arkcompiler/ACE_ENGINE_REVISION.expected']
    manifests += list(root.glob('**/ACE_ENGINE_REVISION.expected'))
    expected = None; evidence = None
    for path in manifests:
        if path.is_file():
            m = re.search(r'^COMMIT=([0-9a-f]{40})$', path.read_text(errors='replace'), re.M)
            if m:
                expected, evidence = m.group(1), str(path.resolve()); break
    actual = None
    if (ace / '.git').exists():
        rc, out = run(['git', '-C', str(ace), 'rev-parse', 'HEAD'], timeout=20)
        actual = out.strip() if rc == 0 else None
    return expected, actual, evidence


def parse_targets(output: str):
    # `ninja -t targets all` prints output-path: rule. GN aliases may also appear;
    # only concrete shared-object output paths are considered for --auto.
    found = set()
    for line in output.splitlines():
        if ': ' not in line:
            continue
        target = line.rsplit(': ', 1)[0].strip()
        if target.endswith('.so') and not target.startswith('phony'):
            found.add(target)
    return sorted(found)



def _ace_graph_evidence(build, diagnostics, candidates):
    if candidates:
        return f'{len(candidates)} genuine Ace-like shared outputs from {build}; sample={candidates[:12]}'
    lines = ['No generated GN/Ninja graph exposes Ace shared-library outputs.']
    if diagnostics:
        lines.append('Scanned graphs:')
        lines.extend(f"{d['path']} (ninja_ok={d['ninja_ok']}, ace_outputs={d['ace_outputs']})" for d in diagnostics)
    lines.append('A standalone third_party/arkui_ace_engine checkout is insufficient: Ace Engine BUILD.gn imports the OpenHarmony build system and dependencies.')
    lines.append('Required: an OpenHarmony source root with build.sh, the matching foundation/arkui/ace_engine checkout, and its generated out/<product>/build.ninja graph for ace_engine.')
    lines.append('No target or library was fabricated; generate the real graph from the OpenHarmony root before retrying.')
    return ' '.join(lines)

def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root', type=Path, default=Path(__file__).resolve().parents[1])
    ap.add_argument('--ace-root', type=Path, default=Path('third_party/arkui_ace_engine'))
    ap.add_argument('--build-dir', type=Path, help='GN output directory; auto-discovered if omitted')
    ap.add_argument('--unit', action='append', default=[], metavar='TARGET=ARTIFACT.so')
    ap.add_argument('--auto', action='store_true', help='discover and build actual Ace shared-library outputs from Ninja graph')
    ap.add_argument('--max-auto-units', type=int, default=32, help='safety cap for automatic shared-library selection')
    ap.add_argument('--ninja', default=os.environ.get('NINJA', 'ninja'))
    ap.add_argument('--readelf', default=os.environ.get('READELF', 'llvm-readelf'))
    ap.add_argument('--expected-machine', default='AArch64')
    ap.add_argument('--execute', action='store_true')
    ap.add_argument('--out-dir', type=Path, default=Path('build-m17.9/ace-link'))
    a = ap.parse_args()
    root = a.root.resolve(); ace = discover_ace_root(root, a.ace_root)
    ninja = shlex.split(a.ninja); readelf = shlex.split(a.readelf)
    build, build_diagnostics = discover_build(root, a.build_dir, ninja)
    outdir = (root / a.out_dir).resolve(); outdir.mkdir(parents=True, exist_ok=True)
    checks = []
    def check(name, ok, evidence): checks.append({'name': name, 'pass': bool(ok), 'evidence': str(evidence)})

    expected, head, pin_path = discover_revision(root, ace)
    check('pinned_ace_source_present', (ace / 'BUILD.gn').is_file(), ace)
    check('pinned_revision_manifest', bool(expected), pin_path or 'ACE_ENGINE_REVISION.expected not found')
    check('pinned_commit_matches_manifest', bool(expected and head == expected), f'expected={expected}; actual={head}')
    check('generated_ninja_graph_present', bool(build and (build / 'build.ninja').is_file()), build or 'no build.ninja discovered')
    nrc, nver = run(ninja + ['--version'], timeout=20)
    check('ninja_available', nrc == 0, nver.strip())
    rrc, rver = run(readelf + ['--version'], timeout=20)
    check('readelf_available', rrc == 0, (rver.splitlines() or [''])[0])

    targets = []; units = []
    trc, tout = (1, 'GN build graph unavailable')
    if build and (build / 'build.ninja').is_file():
        trc, tout = run(ninja + ['-C', str(build), '-t', 'targets', 'all'], timeout=90)
        targets = parse_targets(tout)
    if a.auto:
        candidates = ace_output_candidates(targets)
        # Prioritize central runtime/pipeline/frontend outputs; keep remaining real
        # Ace shared libraries as additional modules, bounded by explicit safety cap.
        candidates.sort(key=lambda t: (0 if any(k in t.lower() for k in ('ace_engine', 'ace_pipeline', 'declarative_frontend')) else 1, t))
        if a.max_auto_units < 1:
            ap.error('--max-auto-units must be positive')
        candidates = candidates[:a.max_auto_units]
        units = [(t, t) for t in candidates]
        check('ace_gn_graph_ready', bool(units), _ace_graph_evidence(build, build_diagnostics, candidates))
    else:
        for raw in a.unit:
            if '=' not in raw: ap.error(f'--unit must be TARGET=ARTIFACT.so, got {raw!r}')
            target, rel = raw.split('=', 1); p = Path(rel)
            if not target.strip() or not rel.strip() or p.is_absolute() or '..' in p.parts:
                ap.error(f'invalid --unit {raw!r}')
            units.append((target.strip(), p.as_posix()))
        check('explicit_units_supplied', bool(units), 'use --auto or one or more --unit arguments')
        target_set = set(targets)
        for i, (target, _) in enumerate(units):
            check(f'unit_{i}_target_in_graph', trc == 0 and target in target_set, target)
    if a.auto and trc != 0:
        check('ninja_target_inventory', False, tout[-3000:])

    # Never build if the immutable source pin or toolchain graph is not verified.
    blockers = [c for c in checks if not c['pass']]
    compile_rc = None; compile_log = ''; artifacts = []
    if a.execute and not blockers:
        logs = []
        for target, rel in units:
            rc, log = run(ninja + ['-C', str(build), '-v', target])
            logs.append(f'### {target} (exit {rc})\n{log}')
            if rc != 0:
                compile_rc = rc; break
        else:
            compile_rc = 0
        compile_log = '\n'.join(logs)
        check('all_ninja_targets_compiled', compile_rc == 0, compile_log[-9000:])
        if compile_rc == 0:
            for i, (target, rel) in enumerate(units):
                path = (build / rel).resolve(); inside = path == build or build in path.parents
                exists = inside and path.is_file() and path.stat().st_size > 0
                item = {'target': target, 'path': str(path), 'exists_nonempty': exists}
                check(f'unit_{i}_artifact_exists', exists, path)
                if exists:
                    with path.open('rb') as f: magic = f.read(4)
                    erc, eout = run(readelf + ['-h', str(path)], timeout=30)
                    machine = re.search(r'^\s*Machine:\s*(.+)$', eout, re.M)
                    typ = re.search(r'^\s*Type:\s*(.+)$', eout, re.M)
                    shared = bool(typ and 'DYN' in typ.group(1).upper())
                    item.update({'elf_magic': magic == b'\x7fELF', 'machine': machine.group(1).strip() if machine else None,
                                 'elf_type': typ.group(1).strip() if typ else None, 'size_bytes': path.stat().st_size,
                                 'sha256': sha256(path)})
                    check(f'unit_{i}_elf_shared_object', erc == 0 and item['elf_magic'] and shared, item['elf_type'])
                    check(f'unit_{i}_arm64', bool(machine and a.expected_machine.lower() in machine.group(1).lower()), item['machine'])
                    drc, dout = run(readelf + ['-d', str(path)], timeout=30)
                    item['needed_libraries'] = re.findall(r'Shared library: \[(.*?)\]', dout)
                    check(f'unit_{i}_dynamic_section_readable', drc == 0, dout[-1000:])
                artifacts.append(item)
    elif a.execute:
        compile_log = 'Compilation not started: preflight blockers exist.'

    passed = a.execute and bool(units) and all(c['pass'] for c in checks)
    if passed:
        lines = ['# Generated by M17.9; verified upstream Ace shared objects.', 'set(CHROMO_ACE_IMPORTED_TARGETS)']
        for i, item in enumerate(artifacts):
            name = f'ChromoAceImported{i}'
            lines += [f'add_library({name} SHARED IMPORTED GLOBAL)',
                      f'set_target_properties({name} PROPERTIES IMPORTED_LOCATION {quote(item["path"])})',
                      f'list(APPEND CHROMO_ACE_IMPORTED_TARGETS {name})']
        lines += ['target_link_libraries(chromo PRIVATE ${CHROMO_ACE_IMPORTED_TARGETS})',
                  'target_compile_definitions(chromo PRIVATE CHROMO_HAS_UPSTREAM_ACE=1)']
        (outdir / 'ace-artifacts.cmake').write_text('\n'.join(lines) + '\n')
    report = {'schema':'chromo.m17.9.ace-build-link.v2', 'host':{'system':platform.system(),'machine':platform.machine()},
              'ace_root':str(ace),'expected_commit':expected,'actual_commit':head,'revision_evidence':pin_path,
              'build_dir':str(build) if build else None,'build_graph_candidates':build_diagnostics,'auto_discovery':a.auto,
              'units':[{'target':t,'artifact':p} for t,p in units],'execute_requested':a.execute,
              'compile_returncode':compile_rc,'compile_log_tail':compile_log[-16000:],'artifacts':artifacts,
              'checks':checks,'blockers':[c['name'] for c in checks if not c['pass']],
              'status':'PASS' if passed else 'BLOCKED',
              'cmake_manifest':str(outdir/'ace-artifacts.cmake') if passed else None,
              'limitations':['Automatic mode builds only actual Ace shared-object outputs exposed by a generated OpenHarmony GN/Ninja graph.',
                             'A standalone Ace repository checkout is not a complete OpenHarmony build root; the required OpenHarmony build.sh/dependency tree and generated product graph must exist.',
                             'ARM64 ELF verification does not prove Android/Bionic runtime loading or API completeness.',
                             'M17.9 linkage does not itself prove ArkUI execution or rendering.']}
    report_path = outdir/'M17.9-ACE-BUILD-LINK-REPORT.json'
    report_path.write_text(json.dumps(report,indent=2)+'\n')
    print(f'[M17.9] status={report["status"]} host={platform.system()}/{platform.machine()}')
    print(f'[M17.9] ace_root={ace}'); print(f'[M17.9] build_dir={build}')
    print(f'[M17.9] discovered_units={len(units)} auto={a.auto}')
    if a.auto and not units:
        print('[M17.9] GN graph scan:')
        for item in build_diagnostics:
            print(f"  {item['path']}: {item['ace_outputs']} Ace-like shared outputs; ninja_ok={item['ninja_ok']}")
    for c in checks: print(f'[{"PASS" if c["pass"] else "BLOCKED"}] {c["name"]}: {c["evidence"]}')
    print(f'[M17.9] report={report_path}')
    if passed: print(f'[M17.9] CMake link manifest={outdir/"ace-artifacts.cmake"}')
    return 0 if passed else 1

if __name__ == '__main__': raise SystemExit(main())
