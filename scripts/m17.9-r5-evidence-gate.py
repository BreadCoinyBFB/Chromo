#!/usr/bin/env python3
import argparse, json, re, shutil, subprocess
from pathlib import Path

PIN = "0fbc1ee935716b676dbbcd3d0bb1f10301e2214d"
CORE = ["libace", "ace_base", "ace_components_base", "ace_components_render",
        "ace_resource", "ace_network", "ace_kit", "ace_uicontent"]
def run(cmd):
    try:
        p=subprocess.run(cmd, text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=30)
        return p.returncode, p.stdout.strip()
    except Exception as e:
        return 999, str(e)
def main():
    ap=argparse.ArgumentParser()
    ap.add_argument("--root", default=str(Path.home()/"Chromo"))
    a=ap.parse_args()
    root=Path(a.root).resolve()
    out=root/"build-m17.9-r5"
    out.mkdir(parents=True, exist_ok=True)
    ace=root/"third_party/arkui_ace_engine"
    report=out/"M17.9-R5-EVIDENCE-GATE.md"
    lines=["# M17.9 R5 — Android GN graph evidence gate","",
           "This gate does not fabricate OHOS templates, Android platform adapters, GN args, or target selections.",
           "It inventories the R4 outputs and determines whether a genuine Chromo-owned Android GN root can be generated safely.",""]
    checks=[]
    def add(name, ok, detail):
        checks.append((name, bool(ok), detail))
        lines.append(f"- {'PASS' if ok else 'BLOCK'} — **{name}**: {detail}")
    add("Ace source directory", ace.is_dir(), str(ace))
    rev=""
    if ace.is_dir():
        rc, rev=run(["git","-C",str(ace),"rev-parse","HEAD"])
        add("Pinned upstream revision", rc==0 and rev==PIN, rev or "unable to read git revision")
    else:
        add("Pinned upstream revision", False, "Ace source directory missing")
    gn=shutil.which("gn"); ninja=shutil.which("ninja"); clang=shutil.which("clang++")
    add("GN executable", bool(gn), gn or "not found")
    add("Ninja executable", bool(ninja), ninja or "not found")
    add("Clang++ executable", bool(clang), clang or "not found")
    r4json=root/"build-m17.9-r4/M17.9-R4-COMPLETE-ANALYSIS.json"
    r4md=root/"build-m17.9-r4/M17.9-R4-COMPLETE-ANALYSIS.md"
    add("R4 JSON report", r4json.is_file(), str(r4json))
    add("R4 Markdown report", r4md.is_file(), str(r4md))
    data={}
    if r4json.is_file():
        try:
            data=json.loads(r4json.read_text(errors="replace"))
            add("R4 JSON parse", isinstance(data,(dict,list)), "valid JSON")
        except Exception as e:
            add("R4 JSON parse", False, str(e))
    else:
        add("R4 JSON parse", False, "no JSON report")
    # Check R4's analysis products without guessing their schema.
    flat=json.dumps(data, ensure_ascii=False).lower() if data else ""
    for token, label in [("unresolved","Unresolved dependency evidence"),
                         ("ohos","OHOS platform dependency evidence"),
                         ("android","Android adapter evidence"),
                         ("target","Target inventory evidence")]:
        found=(token in flat) or (r4md.is_file() and token in r4md.read_text(errors="replace").lower())
        add(label, found, "present in R4 report" if found else "not found in R4 report")
    args=root/"config/m17.9-r5-android-args.gn"
    port=root/"ace-android-port/BUILD.gn"
    add("Explicit Android GN args", args.is_file(), str(args))
    add("Chromo-owned Android GN root", port.is_file(), str(port))
    # Never invoke GN on upstream Ace BUILD.gn. Only generate an explicitly supplied port root.
    gn_graph=False
    if gn and ninja and args.is_file() and port.is_file():
        builddir=root/"build-m17.9-r5/gn-out"
        rc, output=run([gn,"gen",str(builddir),"--root="+str(root/"ace-android-port"),"--args="+args.read_text()])
        (out/"gn-gen-output.txt").write_text(output+"\n")
        gn_graph=(rc==0 and (builddir/"build.ninja").is_file())
        add("Chromo Android GN graph generation", gn_graph, "build.ninja generated" if gn_graph else "GN generation failed; see gn-gen-output.txt")
    else:
        add("Chromo Android GN graph generation", False,
            "not attempted: requires GN, Ninja, explicit args file, and Chromo-owned ace-android-port/BUILD.gn")
    ready=all(ok for _,ok,_ in checks)
    lines += ["", "## Interpretation","",
      ("R5 GN graph generation succeeded." if gn_graph else
       "R5 remains blocked. The gate did not create guessed build arguments or a synthetic GN graph."),
      "",
      "## Required next evidence","",
      "If blocked, use the exact failed checks above. R4 source inventory is not equivalent to an Android dependency closure. "
      "A real port must supply Android/Bionic implementations for required OHOS services and compatible GN templates before graph generation.",
      "",
      "## Check summary","",
      f"- Passed: {sum(ok for _,ok,_ in checks)}",
      f"- Blocked: {sum(not ok for _,ok,_ in checks)}",
      f"- GN graph generated: {'yes' if gn_graph else 'no'}",
      ""]
    report.write_text("\n".join(lines))
    print("M17.9 R5 EVIDENCE GATE FINISHED")
    print(f"Report: {report}")
    print(f"Passed: {sum(ok for _,ok,_ in checks)} / {len(checks)}")
    print(f"GN graph generated: {'YES' if gn_graph else 'NO'}")
    print("No upstream Ace files were modified.")
if __name__=="__main__": main()
