#!/usr/bin/env python3
"""M17.9 R2b/R3 fail-closed Android Ace integration preflight.

This script inventories the real pinned source/build environment. It does not
invent GN args/targets, patch upstream Ace, or claim a build from source presence.
"""
from __future__ import annotations
import argparse, hashlib, json, os, platform, re, shutil, subprocess
from pathlib import Path

EXPECTED='0fbc1ee935716b676dbbcd3d0bb1f10301e2214d'

def run(cmd, cwd=None):
    try:
        p=subprocess.run(cmd,cwd=cwd,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=25)
        return p.returncode,p.stdout.strip()
    except Exception as e: return 127,str(e)

def probe(name,args=['--version']):
    p=shutil.which(name)
    if not p:return {'path':None,'ok':False,'output':'not found'}
    rc,out=run([p]+args)
    return {'path':p,'ok':rc==0,'output':out[:1000]}

def sha(path):
    h=hashlib.sha256()
    with open(path,'rb') as f:
        for b in iter(lambda:f.read(1024*1024),b''):h.update(b)
    return h.hexdigest()

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root',type=Path,default=Path.cwd())
    ap.add_argument('--ace-root',default='third_party/arkui_ace_engine')
    ap.add_argument('--ohos-root',type=Path,default=None,help='Full OpenHarmony source root containing build/ohos.gni and foundation/arkui/ace_engine')
    ap.add_argument('--gn',default='gn'); ap.add_argument('--ninja',default='ninja')
    ap.add_argument('--clang',default='clang'); ap.add_argument('--clangxx',default='clang++')
    ap.add_argument('--out',default='build-m17.9-r2b-r3')
    a=ap.parse_args(); root=a.root.resolve(); ace=(root/a.ace_root).resolve(); oh=a.ohos_root.resolve() if a.ohos_root else root
    tools={n:probe(n) for n in (a.gn,a.ninja,a.clang,a.clangxx,'llvm-readelf','readelf')}
    def target_probe(tool):
        p=tools[tool]['path']
        return run([p,'-dumpmachine'])[1] if p else ''
    triple=target_probe(a.clang)
    macro=''
    if tools[a.clang]['path']:
        macro=run([tools[a.clang]['path'],'-dM','-E','-x','c','-'],cwd=root)[1]
    android_macro=bool(re.search(r'^#define __ANDROID__\b',macro,re.M))
    bionic_macro=bool(re.search(r'^#define __BIONIC__\b',macro,re.M))
    try: head=run(['git','-C',str(ace),'rev-parse','HEAD'])[1]
    except Exception: head=''
    ace_build=(ace/'BUILD.gn').is_file()
    ohos_marker=(oh/'build/ohos.gni').is_file()
    source_root_ok=(oh/'foundation/arkui/ace_engine/BUILD.gn').is_file() or (oh/'foundation/arkui/ace_engine/ace_config.gni').is_file()
    # A checkout in third_party is not itself a full OpenHarmony build root.
    if oh==root: source_root_ok=False
    gn_files=list(ace.rglob('BUILD.gn'))+list(ace.rglob('*.gni')) if ace.is_dir() else []
    ace_text='\n'.join(p.read_text(errors='ignore') for p in gn_files[:4000])
    imports=sorted(set(re.findall(r'import\(["\']([^"\']+)',ace_text)))
    target_labels=sorted(set(re.findall(r'(?m)^\s*(?:ohos_shared_library|ohos_source_set|shared_library|source_set|group)\(["\']([^"\']+)',ace_text)))
    forbidden=['//build/ohos.gni','//build/ohos/','//base/hiviewdfx/hilog','//foundation/graphic/graphic_2d/rosen','window_manager:','hilog:','resource_management']
    dep_flags={x:any(x in s for s in ace_text.splitlines()) for x in forbidden}
    checks=[
      ('ace_source_present',ace_build,str(ace)),
      ('ace_revision_exact',head==EXPECTED,f'expected={EXPECTED}; actual={head or "unavailable"}'),
      ('gn_available',tools[a.gn]['ok'],tools[a.gn]['output']),
      ('ninja_available',tools[a.ninja]['ok'],tools[a.ninja]['output']),
      ('clang_android_target',bool(re.search(r'(aarch64|arm64).*android|android.*(aarch64|arm64)',triple,re.I)),triple or 'unknown'),
      ('android_bionic_macros',android_macro and bionic_macro,f'__ANDROID__={android_macro}; __BIONIC__={bionic_macro}'),
      ('openharmony_build_root',ohos_marker,str(oh/'build/ohos.gni')),
      ('openharmony_ace_source_layout',source_root_ok,str(oh/'foundation/arkui/ace_engine')),
    ]
    out=(root/a.out).resolve(); out.mkdir(parents=True,exist_ok=True)
    report={'schema':'chromo.m17.9.r2b-r3.preflight.v1','host':{'system':platform.system(),'machine':platform.machine()},
      'root':str(root),'ace_root':str(ace),'ace_commit':head,'expected_commit':EXPECTED,'openharmony_root':str(oh),
      'tools':tools,'android_target_triple':triple,'android_macros':{'__ANDROID__':android_macro,'__BIONIC__':bionic_macro},
      'ace_gn_files_scanned':len(gn_files),'observed_imports':imports,'observed_target_names':target_labels,
      'dependency_markers':dep_flags,'checks':[{'name':n,'pass':bool(ok),'evidence':ev} for n,ok,ev in checks],
      'blockers':[n for n,ok,_ in checks if not ok],
      'status':'PREFLIGHT_READY' if all(ok for _,ok,_ in checks) else 'BLOCKED',
      'boundary':'No GN graph was generated and no Ace binary was compiled by this preflight.'}
    (out/'M17.9-R2b-R3-PREFLIGHT.json').write_text(json.dumps(report,indent=2)+'\n')
    lines=['# M17.9 R2b + R3 preflight','',f"Status: **{report['status']}**",'',f"Ace commit: `{head or 'unavailable'}`",f"Android target: `{triple or 'unknown'}`",'', '## Gates']
    lines += [f"- {'PASS' if ok else 'BLOCKED'} — `{n}`: {ev}" for n,ok,ev in checks]
    lines += ['', '## Observed upstream GN target names (not approved build selections)'] + [f'- `{x}`' for x in target_labels[:100]]
    lines += ['', '## Build boundary','',report['boundary'],'', 'Do not select an Ace target merely because its name looks plausible. Confirm the target and output with the generated graph and `gn desc` first.']
    (out/'M17.9-R2b-R3-PREFLIGHT.md').write_text('\n'.join(lines)+'\n')
    print(f"[R2b/R3] status={report['status']} target={triple or 'unknown'}")
    for n,ok,ev in checks: print(f"[{'PASS' if ok else 'BLOCKED'}] {n}: {ev}")
    print(f"[R2b/R3] report={out/'M17.9-R2b-R3-PREFLIGHT.md'}")
    return 0 if all(ok for _,ok,_ in checks) else 2
if __name__=='__main__': raise SystemExit(main())
