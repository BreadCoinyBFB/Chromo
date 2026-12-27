#!/usr/bin/env python3
"""M17.10 source/linkage preflight with automatic recovery of M17.9 artifact paths.

This script never fabricates a revision pin, Ace library, or successful link
manifest. It searches the active ~/Chromo tree for the actual M17.9 outputs,
validates them, and writes a report explaining any remaining genuine blocker.
"""
from __future__ import annotations
import argparse, json, re, subprocess
from pathlib import Path

ROOT_MARKERS = ('CMakeLists.txt', 'chromo', 'include/chromo')
HEADER_HINTS = (
 'frameworks/core/components_ng/base/frame_node.h',
 'frameworks/core/pipeline_ng/pipeline_context.h',
 'frameworks/bridge/declarative_frontend',
)
PATTERNS = {
 'frame_node': re.compile(r'class\s+FrameNode\b|CreateFrameNode\b'),
 'pipeline_context': re.compile(r'class\s+PipelineContext\b|GetCurrentContext\b'),
 'view_stack_processor': re.compile(r'class\s+ViewStackProcessor\b|GetInstance\s*\('),
 'ace_application': re.compile(r'class\s+AceApplicationInfo\b|AceApplicationInfo::'),
 'frontend': re.compile(r'class\s+DeclarativeFrontend\b|class\s+Frontend\b'),
}

def find_root(start: Path) -> Path:
    for p in (start, *start.parents):
        if all((p / x).exists() for x in ROOT_MARKERS): return p
    raise RuntimeError(f'Cannot locate Chromo root above {start}')

def read_manifest(path: Path):
    text = path.read_text(errors='replace')
    return re.findall(r'IMPORTED_LOCATION\s+"([^"]+)"', text)

def discover_manifest(root: Path):
    preferred = root/'build-m17.9/ace-link/ace-artifacts.cmake'
    if preferred.is_file(): return preferred, [preferred]
    # Search build outputs only; do not crawl source dependencies or Android storage.
    candidates = sorted(root.glob('build*/**/ace-artifacts.cmake'))
    if len(candidates) == 1: return candidates[0], candidates
    return None, candidates

def discover_revision(root: Path, ace: Path):
    expected_files = [root/'arkcompiler/ACE_ENGINE_REVISION.expected']
    expected_files += sorted(root.glob('**/ACE_ENGINE_REVISION.expected'))
    expected_files += sorted(root.glob('**/*ACE*REVISION*'))
    seen=set(); expected_files=[p for p in expected_files if not (str(p) in seen or seen.add(str(p))) and p.is_file()]
    for p in expected_files:
        m=re.search(r'^COMMIT=([0-9a-f]{40})$',p.read_text(errors='replace'),re.M)
        if m: return m.group(1), p, expected_files
    # The M17.9 report records both the pin and checked-out HEAD. It is valid
    # evidence only when the values agree and the current checkout still agrees.
    reports=sorted(root.glob('build*/**/M17.9-ACE-BUILD-LINK-REPORT.json'))
    for p in reports:
        try: d=json.loads(p.read_text())
        except Exception: continue
        exp=d.get('expected_commit'); actual=d.get('actual_commit')
        if exp and exp == actual and re.fullmatch(r'[0-9a-f]{40}', exp):
            try: head=subprocess.check_output(['git','-C',str(ace),'rev-parse','HEAD'],text=True,stderr=subprocess.DEVNULL).strip()
            except Exception: head=None
            if head == exp: return exp, p, expected_files
    return None, (expected_files[0] if expected_files else root/'arkcompiler/ACE_ENGINE_REVISION.expected'), expected_files

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root',type=Path,default=Path.cwd())
    ap.add_argument('--manifest',type=Path,default=None)
    ap.add_argument('--out',type=Path,default=Path('build-m17.10/M17.10-ARKUI-EXECUTION-REPORT.json'))
    a=ap.parse_args(); root=find_root(a.root.resolve())
    ace=root/'third_party/arkui_ace_engine'
    manifest=None; candidates=[]
    if a.manifest:
        manifest=a.manifest if a.manifest.is_absolute() else root/a.manifest
        candidates=[manifest]
    else: manifest,candidates=discover_manifest(root)
    expected,revision_evidence,revision_files=discover_revision(root,ace)
    checks=[]
    def add(k,ok,detail): checks.append({'check':k,'pass':bool(ok),'detail':str(detail)})
    add('ace_source_checkout',(ace/'BUILD.gn').is_file(),ace)
    add('pinned_revision_evidence',bool(expected),f'{revision_evidence}; commit={expected}')
    add('m17.9_link_manifest',bool(manifest and manifest.is_file()),
        manifest if manifest else ('ambiguous candidates: '+', '.join(map(str,candidates)) if candidates else 'No ace-artifacts.cmake found under build*/'))
    libs=[]
    if manifest and manifest.is_file():
        try: libs=read_manifest(manifest)
        except Exception as e: add('manifest_parse',False,e)
        add('manifest_has_imported_libraries',bool(libs),f'{len(libs)} imported locations')
        for i,x in enumerate(libs):
            p=Path(x); p=p if p.is_absolute() else root/p
            add(f'ace_library_{i}_exists',p.is_file() and p.stat().st_size>0,p)
    for rel in HEADER_HINTS:
        p=ace/rel; add('header_'+re.sub(r'[^a-z0-9]+','_',rel.lower()),p.exists(),p)
    inventory={k:[] for k in PATTERNS}; files=[]
    for base in (ace/'frameworks/core',ace/'frameworks/bridge/declarative_frontend'):
        if base.exists(): files.extend(base.rglob('*.h'))
    for f in files:
        try: s=f.read_text(errors='ignore')
        except OSError: continue
        for key,pat in PATTERNS.items():
            if pat.search(s): inventory[key].append(str(f.relative_to(ace)))
    for k,v in inventory.items(): add('api_inventory_'+k,bool(v),f'{len(v)} source headers matched')
    candidates_cpp=list((root/'chromo').rglob('*.cpp')) if (root/'chromo').exists() else []
    texts='\n'.join(p.read_text(errors='ignore') for p in candidates_cpp)
    add('ark_lifecycle_source_present','ark_lifecycle' in texts.lower() or 'onWindowStageCreate' in texts,'Chromo C++ source scan')
    out=a.out if a.out.is_absolute() else root/a.out; out.parent.mkdir(parents=True,exist_ok=True)
    blockers=[x['check'] for x in checks if not x['pass']]
    report={'schema':'chromo.m17.10.arkui-execution-preflight.v2','root':str(root),'ace_root':str(ace),
      'm17_9_manifest':str(manifest) if manifest else None,'manifest_candidates':[str(x) for x in candidates],
      'revision_evidence':str(revision_evidence),'revision_candidates':[str(x) for x in revision_files],
      'pinned_commit':expected,'libraries':libs,'api_inventory':inventory,'checks':checks,'blockers':blockers,
      'status':'PREFLIGHT_READY' if checks and not blockers else 'BLOCKED',
      'acceptance_note':'Path discovery and source inventory only. This does not claim ArkUI execution or component-tree construction.'}
    out.write_text(json.dumps(report,indent=2)+'\n')
    print('[M17.10] status='+report['status'])
    print('[M17.10] report='+str(out))
    print('[M17.10] manifest='+str(manifest) if manifest else '[M17.10] manifest=NOT FOUND')
    print('[M17.10] revision_evidence='+str(revision_evidence))
    print('[M17.10] api inventory: '+', '.join(f'{k}={len(v)}' for k,v in inventory.items()))
    print('[M17.10] blockers='+str(len(blockers)))
    return 0 if not blockers else 2
if __name__=='__main__': raise SystemExit(main())
