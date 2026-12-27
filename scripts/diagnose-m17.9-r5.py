#!/usr/bin/env python3
from pathlib import Path
import json, re
root=Path.home()/"Chromo"
r5=root/"build-m17.9-r5/M17.9-R5-EVIDENCE-GATE.md"
r4=root/"build-m17.9-r4/M17.9-R4-COMPLETE-ANALYSIS.json"
print("M17.9 R5 DIAGNOSTIC")
if not r5.is_file():
    print("R5_REPORT=MISSING")
else:
    lines=r5.read_text(errors="replace").splitlines()
    blocked=[x.strip() for x in lines if x.startswith("- BLOCK")]
    print("BLOCKED_CHECKS:")
    for x in blocked: print(x)
    print("BLOCKED_COUNT=",len(blocked))
if not r4.is_file():
    print("R4_JSON=MISSING")
else:
    try:
        d=json.loads(r4.read_text(errors="replace"))
        print("R4_JSON=VALID")
        for k in ("revision_match","build_gn_count","target_declaration_count","source_entry_count",
                  "dependency_closure_target_count"):
            print(f"{k}={d.get(k,'FIELD_NOT_PRESENT')}")
        print("missing_imports_count=",len(d.get("missing_imports",[])))
        print("unresolved_dependency_labels_count=",len(d.get("unresolved_dependency_labels",[])))
        print("core_target_candidates_count=",len(d.get("core_target_candidates",{})))
    except Exception as e:
        print("R4_JSON=INVALID",type(e).__name__)
print("DETAIL_REPORT=build-m17.9-r5/M17.9-R5-EVIDENCE-GATE.md")
