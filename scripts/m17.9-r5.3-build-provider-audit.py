#!/usr/bin/env python3
"""M17.9 R5.3: locate real providers for missing GN imports and labels.
Read-only. Does not synthesize BUILD.gn files, args, stubs, or libraries."""
import json, re
from pathlib import Path

ROOT=Path.cwd().resolve()
ACE=ROOT/'third_party/arkui_ace_engine'
R4=ROOT/'build-m17.9-r4'/'M17.9-R4-COMPLETE-ANALYSIS.json'
R52=ROOT/'build-m17.9-r5'/'M17.9-R5.2-DEPENDENCY-EVIDENCE.md'
OUT=ROOT/'build-m17.9-r5'/'M17.9-R5.3-BUILD-PROVIDER-AUDIT.md'
LABELS=[
 '$ace_root/build:libace_static_ohos_ng',
 '${ace_graphic}/rosen/modules/render_service_client:librender_service_client_static',
 '//third_party/bounds_checking_function:libsec_static',
 '//third_party/libuv:uv_static',
]

def iter_imports(obj):
 if isinstance(obj,dict):
  for k,v in obj.items():
   if k=='missing_imports' and isinstance(v,list):
    for x in v:
     if isinstance(x,dict) and x.get('import'): yield x['import']
   yield from iter_imports(v)
 elif isinstance(obj,list):
  for x in obj: yield from iter_imports(x)

def read(p):
 try:return p.read_text(errors='replace')
 except (OSError,IsADirectoryError):return ''

if not ACE.is_dir(): raise SystemExit(f'Pinned Ace source directory missing: {ACE}')
if not R4.is_file(): raise SystemExit(f'R4 analysis JSON missing: {R4}')
data=json.loads(read(R4))
imports=sorted(set(iter_imports(data)))
# Index GN files across the actual workspace, excluding generated/build output trees.
skip={'.git','node_modules','.cache','proc','sys','dev'}
gn=[]
for p in ROOT.rglob('*.gni'):
 if not any(x in skip for x in p.parts) and 'build-m17.9-r' not in str(p): gn.append(p)
for p in ROOT.rglob('BUILD.gn'):
 if not any(x in skip for x in p.parts) and 'build-m17.9-r' not in str(p): gn.append(p)
# Avoid repeated paths.
gn=sorted(set(gn))
texts={p:read(p) for p in gn}
lines=['# M17.9 R5.3 — Build Provider Audit','',f'- Workspace: `{ROOT}`',f'- Pinned Ace source: `{ACE}`',f'- GN files indexed across workspace: **{len(gn)}**',f'- Missing import references from R4: **{len(imports)}**','', '## Missing import provider search']
for imp in imports:
 rel=imp.lstrip('/')
 exact=[]
 for p in ROOT.rglob(Path(rel).name):
  if p.is_file() and p.as_posix().endswith('/'+rel): exact.append(p)
 lines += ['',f'### `{imp}`',f'- Exact path providers found: **{len(exact)}**']
 for p in exact[:8]: lines.append(f'  - `{p.relative_to(ROOT)}`')
 if not exact: lines.append('- No exact provider path found in the current workspace.')
lines += ['', '## Unresolved label provider search']
for label in LABELS:
 target=label.split(':')[-1]
 hits=[]
 for p,txt in texts.items():
  if target in txt:
   for i,line in enumerate(txt.splitlines()):
    if target in line:
     hits.append((p,i+1,line.strip()[:240]))
 lines += ['',f'### `{label}`',f'- Literal target-name occurrences: **{len(hits)}**']
 for p,n,line in hits[:20]: lines.append(f'  - `{p.relative_to(ROOT)}:{n}` — `{line}`')
 if not hits: lines.append('- No literal provider occurrence found in workspace GN files.')
lines += ['', '## Build-root availability', '- `build/ohos.gni`: '+('PRESENT' if (ROOT/'build/ohos.gni').is_file() else 'MISSING'), '- `ace-android-port/BUILD.gn`: '+('PRESENT' if (ROOT/'ace-android-port/BUILD.gn').is_file() else 'MISSING'), '- `config/m17.9-r5-android-args.gn`: '+('PRESENT' if (ROOT/'config/m17.9-r5-android-args.gn').is_file() else 'MISSING'), '', '## R5.3 conclusion']
lines += ['- This audit searches for real providers in the current workspace; it does not infer that a name occurrence is a valid dependency provider.', '- A GN label is resolved only after its BUILD.gn directory, target declaration, conditions, and transitive dependencies are validated by GN in the intended build root.', '- Missing OpenHarmony imports require the matching pinned upstream build sources or a deliberately implemented and reviewed Chromo compatibility layer.', '- No source files, GN files, build arguments, adapters, stubs, or libraries were created or modified.']
OUT.parent.mkdir(parents=True,exist_ok=True); OUT.write_text('\n'.join(lines)+'\n')
print('M17.9 R5.3 BUILD PROVIDER AUDIT COMPLETE')
print('WORKSPACE_GN_FILES=',len(gn))
print('MISSING_IMPORTS_CHECKED=',len(imports))
print('UNRESOLVED_LABELS_CHECKED=',len(LABELS))
print('REPORT=',OUT)
print('READ_ONLY=YES')
