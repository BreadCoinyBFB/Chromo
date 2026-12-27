#!/usr/bin/env python3
"""Read-only static audit of the pinned Ace Engine platform build configuration."""
from pathlib import Path
import os, re, subprocess, sys

home = Path.home()
chromo = Path(os.environ.get("CHROMO_ROOT", str(home / "Chromo"))).expanduser()
ace = chromo / "third_party" / "arkui_ace_engine"
expected = "0fbc1ee935716b676dbbcd3d0bb1f10301e2214d"
report_dir = Path(os.environ.get("CHROMO_REPORT_DIR", str(chromo / "reports"))).expanduser()
report_dir.mkdir(parents=True, exist_ok=True)
out = report_dir / "M17.9-R2-ace-platform-audit.txt"

files = [
    "BUILD.gn",
    "ace_config.gni",
    "build/BUILD.gn",
    "build/ace_lib.gni",
    "adapter/ohos/build/config.gni",
    "adapter/ohos/build/common.gni",
    "adapter/preview/build/preview_common.gni",
    "adapter/preview/osal/BUILD.gn",
    "adapter/preview/entrance/BUILD.gn",
]
patterns = re.compile(
    r'(^\s*import\(|platform_deps|external_deps|ohos_shared_library|'
    r'ohos_source_set|libace_target|current_os\s*==|use_linux|use_mac|'
    r'use_mingw_win|target_os|target_cpu|sources\s*=|deps\s*=|'
    r'ace_platforms|preview_support|use_build_in_js_engine|'
    r'rosen|hilog|curl|window_manager|resource_management)', re.I)

lines = [
    "Chromo M17.9 R2 — Pinned Ace platform/build configuration audit",
    f"Chromo root: {chromo}", f"Ace root: {ace}",
    f"Expected revision: {expected}",
    "Read-only: source files are not modified; no build is run.", "",
]
if not ace.is_dir():
    lines.append("STATUS: BLOCKED — pinned Ace source directory is missing.")
else:
    try:
        actual = subprocess.check_output(["git", "-C", str(ace), "rev-parse", "HEAD"], text=True, stderr=subprocess.DEVNULL).strip()
    except Exception:
        actual = "unavailable (not a valid Git checkout)"
    lines += [f"Actual revision: {actual}", f"Revision match: {'YES' if actual == expected else 'NO'}", ""]
    for rel in files:
        p = ace / rel
        lines += [f"===== {rel} ====="]
        if not p.is_file():
            lines.append("MISSING")
            continue
        content = p.read_text(errors="replace").splitlines()
        matched = [f"{i+1}: {line}" for i, line in enumerate(content) if patterns.search(line)]
        lines.extend(matched[:240] if matched else ["No matching build markers found."])
        lines.append("")
    lines += [
        "===== STATIC INTERPRETATION =====",
        "Compare the OHOS platform config with the preview config.",
        "Identify the preview entrance/OSAL dependencies that are not Android-native.",
        "Do not treat a Linux preview binary or OHOS shared library as an Android Bionic artifact.",
        "A Chromo Android port needs an explicit target configuration, compatible source/dependency closure,",
        "and an Android NDK toolchain; unsupported OS-specific calls must be implemented or excluded deliberately.",
    ]

out.write_text("\n".join(lines) + "\n")
print(f"M17.9 R2 audit complete.\nReport: {out}\nNo source files were modified.")
