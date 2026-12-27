#!/usr/bin/env python3
"""Complete M17.9 R4 source/dependency/platform analysis. Static analysis only."""
from pathlib import Path
import argparse, json, re, subprocess, sys

TARGET_RE = re.compile(r'\b([A-Za-z_][A-Za-z0-9_]*)\s*\(\s*[\"\']([^\"\']+)[\"\']\s*\)\s*\{')
STRING_RE = re.compile(r'[\"\']([^\"\']+)[\"\']')
CORE = ["libace", "ace_base", "ace_components_base", "ace_components_render",
        "ace_resource", "ace_network", "ace_kit", "ace_uicontent",
        "ace_core_extra", "ace_components_event", "ace_components_layout",
        "ace_components_manager", "ace_components_pattern", "ace_components_property"]
OHOS_MARKERS = ["ohos", "window", "rosen", "render_service", "napi", "hilog",
                "resource_manager", "samgr", "ability", "input_method", "display",
                "graphic_2d", "ui_service", "surface", "vsync", "accessibility"]
ANDROID_MARKERS = ["android", "bionic", "egl", "vulkan", "opengles", "native_window", "jni"]

def read_text(p):
    try: return p.read_text(errors="ignore")
    except Exception: return ""

def block_at(s, brace):
    depth=0; quote=None; esc=False
    for i in range(brace, len(s)):
        c=s[i]
        if quote:
            if esc: esc=False
            elif c=='\\': esc=True
            elif c==quote: quote=None
            continue
        if c in ('"', "'"): quote=c; continue
        if c=='{': depth+=1
        elif c=='}':
            depth-=1
            if depth==0: return s[brace:i+1]
    return s[brace:]

def array_values(block, key):
    m=re.search(r'\b'+re.escape(key)+r'\s*\+=?\s*\[', block)
    if not m: return []
    start=block.find('[',m.start()); depth=0; quote=None; esc=False; end=len(block)
    for i in range(start,len(block)):
        c=block[i]
        if quote:
            if esc: esc=False
            elif c=='\\': esc=True
            elif c==quote: quote=None
            continue
        if c in ('"',"'"): quote=c
        elif c=='[': depth+=1
        elif c==']':
            depth-=1
            if depth==0: end=i; break
    return STRING_RE.findall(block[start+1:end])

def get_revision(root):
    try:
        return subprocess.check_output(["git","-C",str(root),"rev-parse","HEAD"],stderr=subprocess.DEVNULL,text=True).strip()
    except Exception: return "UNAVAILABLE"

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--root',default=str(Path.home()/"Chromo"))
    args=ap.parse_args(); project=Path(args.root).resolve()
    ace=project/'third_party'/'arkui_ace_engine'
    if not ace.is_dir():
        print('[R4] SOURCE_NOT_FOUND', ace); return 2
    build_files=sorted(ace.rglob('BUILD.gn'))
    if not build_files:
        print('[R4] NO_BUILD_GN_FILES'); return 2
    revision=get_revision(ace)
    expected_file=ace/'arkcompiler'/'ACE_ENGINE_REVISION.expected'
    expected=read_text(expected_file).strip() if expected_file.exists() else '0fbc1ee935716b676dbbcd3d0bb1f10301e2214d'
    targets=[]; imports=set(); marker_files={m:[] for m in OHOS_MARKERS+ANDROID_MARKERS}
    for p in build_files:
        rel=p.relative_to(ace).as_posix(); s=read_text(p)
        for imp in re.findall(r'^\s*import\s*\(\s*[\"\']([^\"\']+)[\"\']\s*\)',s,re.M): imports.add(imp)
        for kind,name in TARGET_RE.findall(s):
            pos=s.find(kind+'("'+name+'")')
            if pos<0: pos=s.find(kind+"('"+name+"')")
            brace=s.find('{',pos)
            if brace<0: continue
            b=block_at(s,brace)
            targets.append({'kind':kind,'name':name,'file':rel,
                            'deps':array_values(b,'deps'),
                            'public_deps':array_values(b,'public_deps'),
                            'sources':array_values(b,'sources'),
                            'configs':array_values(b,'configs'),
                            'defines':array_values(b,'defines')})
        low=s.lower()
        for marker in marker_files:
            if marker in low: marker_files[marker].append(rel)
    by_name={}
    for t in targets: by_name.setdefault(t['name'],[]).append(t)
    selected={}
    for n in CORE:
        if n in by_name: selected[n]=by_name[n]
    # Follow GN deps by exact target name; retain unresolved labels for manual review.
    closure=set(selected); unresolved=set(); queue=list(selected)
    while queue:
        n=queue.pop(0)
        for t in by_name.get(n,[]):
            for dep in t['deps']+t['public_deps']:
                dn=dep.rsplit(':',1)[-1] if ':' in dep else dep.rsplit('/',1)[-1]
                if dn in by_name and dn not in closure:
                    closure.add(dn); queue.append(dn)
                elif not dn or dn not in by_name:
                    unresolved.add(dep)
    # GN imports are evaluated against the complete Chromo checkout, not Ace alone.
    missing_imports=[]
    for imp in sorted(imports):
        if imp.startswith('//'):
            candidate=project/imp[2:]
        elif imp.startswith('$ace_root/'):
            candidate=ace/imp[len('$ace_root/'):]
        else:
            continue
        if not candidate.exists(): missing_imports.append({'import':imp,'expected_path':str(candidate)})
    ohos={k:v for k,v in marker_files.items() if k in OHOS_MARKERS and v}
    android={k:v for k,v in marker_files.items() if k in ANDROID_MARKERS and v}
    report={
      'status':'R4_COMPLETE_ANALYSIS', 'project_root':str(project), 'ace_root':str(ace),
      'pinned_revision_expected':expected, 'checkout_revision':revision,
      'revision_match': revision==expected if revision!='UNAVAILABLE' else None,
      'build_gn_count':len(build_files), 'target_declaration_count':len(targets),
      'source_entry_count':sum(len(t['sources']) for t in targets),
      'imports':sorted(imports), 'missing_imports':missing_imports,
      'core_target_candidates':selected, 'dependency_closure_target_names':sorted(closure),
      'dependency_closure_target_count':len(closure), 'unresolved_dependency_labels':sorted(unresolved),
      'ohos_marker_file_counts':{k:len(v) for k,v in ohos.items()},
      'android_marker_file_counts':{k:len(v) for k,v in android.items()},
      'ohos_marker_files':ohos, 'android_marker_files':android,
      'interpretation':{
       'upstream_source_mutation':'Not performed',
       'android_gn_args':'Not generated; must be based on verified port decisions',
       'build_claim':'No Ace compilation was performed by this static analysis',
       'dependency_closure':'Approximate static GN-label closure; conditional/dynamic GN expressions require GN evaluation in a valid build root'
      }
    }
    out=project/'build-m17.9-r4'; out.mkdir(parents=True,exist_ok=True)
    (out/'M17.9-R4-COMPLETE-ANALYSIS.json').write_text(json.dumps(report,indent=2,sort_keys=True)+'\n')
    lines=['# M17.9 R4 — Complete Ace source and Android-port analysis','',
      '**Status: COMPLETE_ANALYSIS**','',f'- Ace checkout revision: `{revision}`',f'- Expected pinned revision: `{expected}`',
      f'- Revision match: **{report["revision_match"]}**',f'- GN files: **{len(build_files)}**',
      f'- Target declarations: **{len(targets)}**',f'- Source entries: **{report["source_entry_count"]}**',
      f'- Core target candidates found: **{len(selected)}/{len(CORE)}**',
      f'- Static dependency-closure target names: **{len(closure)}**','',
      '## Core target candidates','']
    for n in CORE:
        entries=selected.get(n,[])
        lines.append(f'### `{n}`')
        if not entries: lines.append('- No exact declaration found.')
        for t in entries:
            lines += [f'- Declaration: `{t["kind"]}` in `{t["file"]}`',
                      f'- Direct deps: {len(t["deps"])}; public deps: {len(t["public_deps"])}; sources: {len(t["sources"])}']
            for d in t['deps']+t['public_deps']: lines.append(f'  - `{d}`')
    lines += ['', '## Static dependency closure', '',f'- Target names in closure: **{len(closure)}**']
    for n in sorted(closure): lines.append(f'- `{n}`')
    lines += ['', '## Unresolved dependency labels','']
    lines += [f'- `{x}`' for x in sorted(unresolved)] or ['- None detected by this scanner.']
    lines += ['', '## Missing GN imports in the Chromo checkout','']
    lines += [f'- `{x["import"]}` → `{x["expected_path"]}`' for x in missing_imports] or ['- None detected for resolvable import forms.']
    lines += ['', '## Platform dependency evidence','', '### OHOS-related markers']
    lines += [f'- `{k}`: {len(v)} files' for k,v in ohos.items()] or ['- No marker files found.']
    lines += ['', '### Android-related markers']
    lines += [f'- `{k}`: {len(v)} files' for k,v in android.items()] or ['- No marker files found.']
    lines += ['', '## R4 Android-port architecture outcome','',
      '1. Keep the pinned upstream Ace Engine checkout unchanged.',
      '2. Put Android GN compatibility templates, args, and platform adapters in a Chromo-owned port root.',
      '3. Separate framework/core sources from OHOS window, graphics, resource, logging, ability, and NAPI services.',
      '4. Map each required service to an Android/Bionic implementation only after its concrete call sites and ABI contracts are inspected.',
      '5. Keep unavailable OHOS services explicitly unsupported until implemented; do not substitute preview/Linux libraries or OHOS binaries.',
      '6. Select a minimal target only after its full dependency closure is reviewed.', '',
      '## Boundaries and next gate','',
      '- This is static source/dependency analysis, not an Ace build.',
      '- GN conditional evaluation and generated targets may change the actual closure.',
      '- No Android GN args or target allowlist are fabricated by R4.',
      '- R5 should consume this report to implement and validate a Chromo-owned GN graph.']
    (out/'M17.9-R4-COMPLETE-ANALYSIS.md').write_text('\n'.join(lines)+'\n')
    blueprint='''# M17.9 R4 — Android port architecture blueprint\n\n## Ownership\n- Upstream: `third_party/arkui_ace_engine` remains pinned and unmodified.\n- Port: `ace-android-port/` is Chromo-owned.\n- Build: port root imports only Chromo-maintained compatibility templates; it does not pretend the OHOS build root exists.\n\n## Required boundaries\n- Ace framework/core and component implementation.\n- Ark runtime/bridge and NAPI-facing integration.\n- Window and surface lifecycle.\n- Graphics/render backend and synchronization.\n- Resource and asset loading.\n- Logging, tracing, and diagnostics.\n- Input, focus, accessibility, and ability lifecycle.\n\n## Adapter policy\nEvery adapter must be backed by inspected upstream call sites, type signatures, ownership/lifetime rules, threading assumptions, and error semantics. Android implementations must use Android/Bionic APIs and the supported Android graphics stack. Do not link OHOS `.so` files or Linux preview libraries into the Android target.\n\n## Build policy\nDo not create GN args or approve targets from names alone. Derive them from the selected target's transitive dependency closure and required generated artifacts. Keep unsupported dependencies as explicit blockers.\n\n## Acceptance\nR4 supplies source evidence and architecture. R5 must produce a real GN graph from this evidence. R6 must compile the approved Ace target(s), then verify ELF machine, Android ABI, imported symbols, and runtime loadability.\n'''
    (out/'M17.9-R4-ANDROID-PORT-ARCHITECTURE.md').write_text(blueprint)
    print('[R4] COMPLETE_ANALYSIS')
    print(f'[R4] GN_files={len(build_files)} targets={len(targets)} source_entries={report["source_entry_count"]}')
    print(f'[R4] core_targets_found={len(selected)}/{len(CORE)} dependency_closure={len(closure)}')
    print(f'[R4] missing_imports={len(missing_imports)} unresolved_dep_labels={len(unresolved)}')
    print(f'[R4] revision_match={report["revision_match"]}')
    print(f'[R4] report={out}/M17.9-R4-COMPLETE-ANALYSIS.md')
    print(f'[R4] architecture={out}/M17.9-R4-ANDROID-PORT-ARCHITECTURE.md')
    return 0
if __name__=='__main__': sys.exit(main())
