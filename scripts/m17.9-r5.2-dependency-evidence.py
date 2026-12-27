#!/usr/bin/env python3
import json, re
from pathlib import Path

HOME = Path.home()
ROOT = Path.cwd()
REPORT = ROOT / 'build-m17.9-r5' / 'M17.9-R5.2-DEPENDENCY-EVIDENCE.md'
JSON_REPORT = ROOT / 'build-m17.9-r4' / 'M17.9-R4-COMPLETE-ANALYSIS.json'
ACE = ROOT / 'third_party' / 'arkui_ace_engine'
UNRESOLVED = [
 '$ace_root/build:libace_static_ohos_ng',
 '${ace_graphic}/rosen/modules/render_service_client:librender_service_client_static',
 '//third_party/bounds_checking_function:libsec_static',
 '//third_party/libuv:uv_static',
]

def walk(obj):
    if isinstance(obj, dict):
        for k,v in obj.items():
            if k == 'missing_imports' and isinstance(v,list):
                for x in v:
                    if isinstance(x,dict): yield ('IMPORT', str(x.get('import','')), str(x.get('expected_path','')))
            yield from walk(v)
    elif isinstance(obj,list):
        for x in obj: yield from walk(x)

def context(path, text, token, radius=3):
    lines=text.splitlines(); out=[]
    for i,line in enumerate(lines):
        if token in line:
            lo=max(0,i-radius); hi=min(len(lines),i+radius+1)
            out.append((i+1, '\n'.join(f'{j+1}: {lines[j]}' for j in range(lo,hi))))
    return out

if not JSON_REPORT.is_file():
    raise SystemExit(f'R4 JSON missing: {JSON_REPORT}')
data=json.loads(JSON_REPORT.read_text(errors='replace'))
imports=[]
for typ, imp, expected in walk(data):
    if imp and (imp,expected) not in imports: imports.append((imp,expected))

build_files=list(ACE.rglob('BUILD.gn')) if ACE.is_dir() else []
lines=['# M17.9 R5.2 — Dependency Resolution Evidence','',f'- Workspace: `{ROOT}`',f'- Ace root: `{ACE}`',f'- Ace BUILD.gn files scanned: **{len(build_files)}**','', '## Missing GN imports']
for imp, expected in imports:
    p=Path(expected)
    exists=p.exists()
    lines.append(f'- `{imp}` — '+('PRESENT' if exists else 'MISSING')+f' (`{expected}`)')
lines += ['', '## Unresolved dependency labels and source context']
for label in UNRESOLVED:
    lines += ['', f'### `{label}`']
    found=[]
    needles=[label, label.split(':')[-1]]
    for p in build_files:
        try: txt=p.read_text(errors='ignore')
        except OSError: continue
        hits=[]
        for needle in needles:
            if needle and needle in txt: hits.extend(context(p,txt,needle,2))
        if hits:
            found.append((p,hits[:4]))
    if not found:
        lines.append('- No literal occurrence found in Ace BUILD.gn files; label may be variable-expanded or supplied by external workspace.')
    else:
        for p,hits in found[:12]:
            lines.append(f'- Source: `{p.relative_to(ROOT)}`')
            for n, block in hits:
                lines += ['```gn', block, '```']
lines += ['', '## Platform adapter source markers']
markers=['OHOS_', 'Rosen', 'RenderService', 'WindowManager', 'Window', 'ResourceManager', 'Hilog', 'NAPI', 'Ace::Platform', 'Platform::']
for marker in markers:
    count=0; samples=[]
    for p in ACE.rglob('*'):
        if not p.is_file() or p.suffix not in ('.h','.hpp','.cpp','.cc','.gn','.gni'): continue
        try: txt=p.read_text(errors='ignore')
        except OSError: continue
        c=txt.count(marker)
        if c:
            count += c
            if len(samples)<5: samples.append(str(p.relative_to(ROOT)))
    lines.append(f'- `{marker}`: {count} occurrences; samples: '+(', '.join(f'`{x}`' for x in samples) if samples else 'none'))
lines += ['', '## Interpretation', '- This is source evidence only. It does not create GN templates, platform stubs, build arguments, or a synthetic graph.', '- Missing imports must be supplied by the matching pinned OpenHarmony build sources or replaced through a proven Chromo-owned compatibility implementation.', '- Each unresolved label must be resolved to its real target or excluded only when the selected target dependency graph proves it is unnecessary.', '- Do not proceed to GN generation until the chosen target closure and platform adapter contracts are explicit.']
REPORT.parent.mkdir(parents=True,exist_ok=True)
REPORT.write_text('\n'.join(lines)+'\n')
print('M17.9 R5.2 DEPENDENCY EVIDENCE COMPLETE')
print('ACE_BUILD_GN_SCANNED=',len(build_files))
print('MISSING_IMPORTS_EXTRACTED=',len(imports))
print('UNRESOLVED_LABELS_ANALYZED=',len(UNRESOLVED))
print('REPORT=',REPORT)
print('This is evidence collection only; no source or build files modified.')
