#!/usr/bin/env python3
"""Bounded R5.4 provider check. Scans only directories relevant to the four unresolved labels."""
from pathlib import Path
import re, json, hashlib
ROOT=Path.home()/'Chromo'
ACE=ROOT/'third_party/arkui_ace_engine'
REPORT=ROOT/'build-m17.9-r5/M17.9-R5.3-BUILD-PROVIDER-AUDIT.md'
OUT=ROOT/'build-m17.9-r5'
LABELS=[
 '$ace_root/build:libace_static_ohos_ng',
 '${ace_graphic}/rosen/modules/render_service_client:librender_service_client_static',
 '//third_party/bounds_checking_function:libsec_static',
 '//third_party/libuv:uv_static',
]
IMPORTS=[
 '//build/ohos.gni','//build/ohos_var.gni','//build/test.gni',
 '//build/config/components/ets_frontend/es2abc_config.gni',
 '//build/config/components/ets_frontend/ets2abc_config.gni',
 '//build/config/components/idl_tool/idl.gni',
 '//build/ohos/sa_profile/sa_profile.gni','//build/templates/abc/ohos_abc.gni',
 '//foundation/arkui/ace_engine/ace_config.gni',
 '//foundation/arkui/ace_engine/adapter/ohos/build/common.gni',
 '//foundation/arkui/ace_engine/adapter/ohos/services/uiservice/uiservicems.gni',
 '//foundation/arkui/ace_engine/adapter/preview/build/config.gni',
 '//foundation/arkui/ace_engine/adapter/preview/sdk/sharedlib_config.gni',
 '//foundation/arkui/ace_engine/build/ace_ext.gni','//foundation/arkui/ace_engine/build/ace_gen_obj.gni',
 '//foundation/arkui/ace_engine/build/ace_lib.gni','//foundation/arkui/ace_engine/build/uicast.gni',
 '//foundation/arkui/ace_engine/frameworks/core/components_ng/components.gni',
 '//foundation/arkui/ace_engine/interfaces/napi/kits/napi_lib.gni']
TYPE=r'ohos_shared_library|ohos_static_library|ohos_source_set|shared_library|static_library|source_set|group|action|action_foreach'
SKIP={'.git','node_modules','.cache','__pycache__','out','build','dist'}

def main():
    if not REPORT.is_file(): raise SystemExit(f'R5.3 report missing: {REPORT}')
    if not ACE.is_dir(): raise SystemExit(f'Pinned Ace source directory missing: {ACE}')
    report=REPORT.read_bytes(); wanted={x.rsplit(':',1)[-1] for x in LABELS}
    rx={n:re.compile(r'\b(?:'+TYPE+r')\s*\(\s*["\']'+re.escape(n)+r'["\']') for n in wanted}
    found={n:[] for n in wanted}; scanned=0; roots=[]
    # The unresolved labels identify these four source areas; avoid a workspace-wide walk.
    candidates=[ACE, ROOT/'foundation/arkui/ace_engine', ROOT/'foundation/graphic', ROOT/'third_party/bounds_checking_function', ROOT/'third_party/libuv']
    seen=set()
    for root in candidates:
        if not root.is_dir(): continue
        real=str(root.resolve())
        if real in seen: continue
        seen.add(real); roots.append(str(root.relative_to(ROOT)))
        for base,dirs,files in __import__('os').walk(root):
            dirs[:]=[d for d in dirs if d not in SKIP]
            if 'BUILD.gn' not in files: continue
            p=Path(base)/'BUILD.gn'; scanned+=1
            try: s=p.read_text(errors='ignore')
            except OSError: continue
            rel=str(p.relative_to(ROOT))
            for name,pat in rx.items():
                if len(found[name])<20 and pat.search(s): found[name].append(rel)
    labels=[]
    for label in LABELS:
        leaf=label.rsplit(':',1)[-1]; hits=found[leaf]
        labels.append({'label':label,'provider_candidates':hits,'status':'CANDIDATE_FOUND_REQUIRES_COMPATIBILITY_REVIEW' if hits else 'NO_EXACT_PROVIDER_IN_RELEVANT_ROOTS'})
    imports=[]
    for imp in IMPORTS:
        path=ROOT/imp[2:]
        imports.append({'import':imp,'expected_path_exists':path.exists(),'classification':'SOURCE_PRESENT_REVIEW_TEMPLATE_COMPATIBILITY' if path.exists() else 'MISSING_BUILD_INFRASTRUCTURE_OR_SOURCE'})
    data={'phase':'M17.9 R5.4','input_report':'build-m17.9-r5/M17.9-R5.3-BUILD-PROVIDER-AUDIT.md','input_report_sha256':hashlib.sha256(report).hexdigest(),'scan_strategy':'bounded_relevant_roots_only','scan_roots':roots,'workspace_build_gn_files_scanned':scanned,'upstream_ace_modified':False,'unresolved_labels':labels,'representative_imports':imports,'limitations':'Provider candidates are searched only in relevant source roots inferred from the unresolved labels; this is not a whole-workspace absence proof.','implementation_rules':['Do not create placeholder GN targets.','Do not map OHOS service targets to Android libraries without source/API compatibility evidence.','Keep upstream Ace immutable; implement Android adapters and GN templates in a Chromo-owned port root.','Derive GN args from verified compiler/sysroot/ABI/API values.','A successful gn gen is graph validation, not proof of compilation or runtime.']}
    OUT.mkdir(parents=True,exist_ok=True)
    (OUT/'M17.9-R5.4-ANDROID-PORT-IMPLEMENTATION-MAP.json').write_text(json.dumps(data,indent=2)+'\n')
    lines=['# M17.9 R5.4 — Android Port Implementation Map','','- Scan strategy: **bounded relevant roots only**',f'- Relevant roots scanned: `{", ".join(roots) if roots else "none"}`',f'- BUILD.gn files scanned: **{scanned}**','- Upstream Ace modified: **NO**','', '> This bounded scan is not a whole-workspace absence proof.','', '## Unresolved target providers','']
    for x in labels:
        lines += [f'### `{x["label"]}`',f'- Status: **{x["status"]}**']+[f'- Candidate: `{p}`' for p in x['provider_candidates']]
        if not x['provider_candidates']: lines.append('- No exact declaration found in the relevant roots scanned.')
        lines.append('')
    lines += ['## Representative GN imports','','| Import | Path | Result |','|---|---|---|']
    lines += [f'| `{x["import"]}` | {"present" if x["expected_path_exists"] else "missing"} | {x["classification"]} |' for x in imports]
    lines += ['', '## Gate','This is a bounded source inventory only. It does not create Android GN files, generate a GN graph, or compile Ace. R5 remains blocked pending verified platform adapters and build templates.','']
    md=OUT/'M17.9-R5.4-ANDROID-PORT-IMPLEMENTATION-MAP.md'; md.write_text('\n'.join(lines))
    print('M17.9 R5.4 BOUNDED IMPLEMENTATION MAP COMPLETE')
    print('RELEVANT_ROOTS_SCANNED=',len(roots))
    print('BUILD_GN_FILES_SCANNED=',scanned)
    print('UNRESOLVED_LABELS=',len(labels))
    print('EXACT_PROVIDER_CANDIDATES=',sum(bool(x['provider_candidates']) for x in labels))
    print('REPRESENTATIVE_IMPORTS_CHECKED=',len(imports))
    print('REPORT=',md)
    print('UPSTREAM_ACE_MODIFIED=NO')
if __name__=='__main__': main()
