#!/usr/bin/env python3
"""Inventory pinned Ace GN metadata; never edits upstream or guesses targets."""
import argparse, hashlib, json, re, subprocess
from pathlib import Path
EXPECTED='0fbc1ee935716b676dbbcd3d0bb1f10301e2214d'

def sha(p):
 h=hashlib.sha256(); h.update(p.read_bytes()); return h.hexdigest()
def main():
 ap=argparse.ArgumentParser(); ap.add_argument('--root',type=Path,default=Path.cwd()); ap.add_argument('--ace-root',default='third_party/arkui_ace_engine'); ap.add_argument('--out',default='build-m17.9-r4'); a=ap.parse_args(); root=a.root.resolve(); ace=(root/a.ace_root).resolve(); out=(root/a.out); out.mkdir(parents=True,exist_ok=True)
 def git(*args):
  try:return subprocess.check_output(['git','-C',str(ace),*args],stderr=subprocess.STDOUT,text=True).strip()
  except Exception:return ''
 commit=git('rev-parse','HEAD'); files=sorted([*ace.rglob('BUILD.gn'),*ace.rglob('*.gni')]) if ace.is_dir() else []
 imports=set(); labels=set(); deps=set(); sources=set(); platforms=set(); ohos=[]
 for p in files:
  try:s=p.read_text(errors='replace')
  except:continue
  imports.update(re.findall(r'import\(["\']([^"\']+)',s))
  labels.update(re.findall(r'(?m)^\s*(?:ohos_shared_library|ohos_source_set|ohos_executable|shared_library|source_set|static_library|executable|group)\(["\']([^"\']+)',s))
  deps.update(re.findall(r'(?m)^\s*["\']([^"\']+:[^"\']+)["\']\s*,?',s))
  sources.update(re.findall(r'"([^"\']+\.(?:cpp|cc|c|S|mm))"',s))
  if re.search(r'ohos_(?:shared_library|source_set|executable)|//build/ohos\.gni|//build/ohos/',s):ohos.append(str(p.relative_to(ace)))
 # Explicit dependency family markers; these are evidence for human classification, not automatic exclusions.
 text='\n'.join(p.read_text(errors='replace') for p in files)
 markers=['rosen','render_service','window_manager','hilog','resource_management','napi','ace_engine','arkui','skia','icu','zlib','bounds_checking_function']
 families={m:len(re.findall(re.escape(m),text,re.I)) for m in markers}
 checks={'ace_directory':ace.is_dir(),'ace_build_gn':(ace/'BUILD.gn').is_file(),'pinned_revision':commit==EXPECTED}
 report={'schema':'chromo.m17.9.r4.audit.v1','ace_root':str(ace),'expected_commit':EXPECTED,'actual_commit':commit or None,'checks':checks,'status':'AUDIT_COMPLETE' if all(checks.values()) else 'SOURCE_OR_PIN_BLOCKED','gn_metadata_files':[str(p.relative_to(ace)) for p in files], 'gn_metadata_sha256':{str(p.relative_to(ace)):sha(p) for p in files},'imports':sorted(imports),'declared_targets':sorted(labels),'dependency_labels_observed':sorted(deps),'source_paths_observed':sorted(sources),'ohos_macro_files':sorted(set(ohos)),'dependency_family_marker_counts':families,'boundary':'Static metadata inventory only. No target is selected, no OHOS dependency is silently removed, and no platform adapter is claimed implemented.'}
 (out/'M17.9-R4-ACE-SOURCE-AUDIT.json').write_text(json.dumps(report,indent=2)+'\n')
 lines=['# M17.9 R4 — Ace source audit','',f"Status: **{report['status']}**",f"Pinned commit: `{commit or 'unavailable'}`",'','## Checks']+[f"- {'PASS' if v else 'BLOCKED'} — {k}" for k,v in checks.items()]
 for title,key in [('GN imports','imports'),('Declared targets (not approved selections)','declared_targets'),('Dependency labels','dependency_labels_observed'),('OHOS macro files','ohos_macro_files'),('Dependency family marker counts','dependency_family_marker_counts')]:
  lines+=['',f'## {title}']
  val=report[key]
  if isinstance(val,dict):lines += [f'- `{k}`: {v}' for k,v in val.items()]
  else:lines += [f'- `{x}`' for x in val] or ['- None observed']
 lines+=['','## Boundary',report['boundary']]
 (out/'M17.9-R4-ACE-SOURCE-AUDIT.md').write_text('\n'.join(lines)+'\n')
 print(f"[R4] {report['status']} GN_files={len(files)} targets={len(labels)} sources={len(sources)}")
 print(f"[R4] report={out/'M17.9-R4-ACE-SOURCE-AUDIT.md'}")
 return 0 if all(checks.values()) else 2
if __name__=='__main__':raise SystemExit(main())
