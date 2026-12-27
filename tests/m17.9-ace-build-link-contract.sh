#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DRIVER="$ROOT/scripts/m17.9-ace-build-link.py"
[[ -s "$DRIVER" ]]
python3 -m py_compile "$DRIVER"
python3 "$DRIVER" --help | grep -q -- '--auto'
grep -q 'ACE_ENGINE_REVISION.expected' "$DRIVER"
grep -q 'ninja.*-t.*targets.*all' "$DRIVER"
grep -q 'Machine:' "$DRIVER"
grep -q 'ace-artifacts.cmake' "$DRIVER"
grep -q 'CHROMO_ACE_LINK_MANIFEST' "$ROOT/CMakeLists.txt"
grep -q 'No compatibility-renderer fallback is allowed' "$ROOT/CMakeLists.txt"
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
mkdir -p "$T/third_party/arkui_ace_engine/.git" "$T/gn-out/obj/ace" "$T/bin" "$T/arkcompiler"
printf 'COMMIT=0fbc1ee935716b676dbbcd3d0bb1f10301e2214d\n' > "$T/arkcompiler/ACE_ENGINE_REVISION.expected"
printf 'source_set("ace") {}\n' > "$T/third_party/arkui_ace_engine/BUILD.gn"
printf 'graph\n' > "$T/gn-out/build.ninja"
cat > "$T/bin/git" <<'EOF'
#!/usr/bin/env bash
printf '%s\n' '0fbc1ee935716b676dbbcd3d0bb1f10301e2214d'
EOF
cat > "$T/bin/ninja" <<'EOF'
#!/usr/bin/env bash
if [[ "$1" == --version ]]; then echo '1.12.1'; exit 0; fi
if [[ "$*" == *'-t targets all'* ]]; then echo 'obj/ace/libace_pipeline.so: phony'; exit 0; fi
if [[ "$*" == *'obj/ace/libace_pipeline.so'* ]]; then
  mkdir -p "$FAKE_GN_OUT/obj/ace"
  printf '\177ELF\002\001\001\000' > "$FAKE_GN_OUT/obj/ace/libace_pipeline.so"
  exit 0
fi
exit 2
EOF
cat > "$T/bin/llvm-readelf" <<'EOF'
#!/usr/bin/env bash
if [[ "$1" == --version ]]; then echo 'LLVM readelf'; exit 0; fi
if [[ "$1" == -h ]]; then echo '  Type: DYN (Shared object file)'; echo '  Machine: AArch64'; exit 0; fi
if [[ "$1" == -d ]]; then echo ' 0x00000001 (NEEDED) Shared library: [libc.so]'; exit 0; fi
exit 2
EOF
chmod +x "$T/bin/"*
# Exercise automatic target/output discovery, real build invocation, ELF verification and manifest generation.
PATH="$T/bin:$PATH" FAKE_GN_OUT="$T/gn-out" python3 "$DRIVER" --root "$T" --build-dir gn-out --auto --execute --out-dir build-m17.9/ace-link
[[ -s "$T/build-m17.9/ace-link/ace-artifacts.cmake" ]]
grep -q 'ChromoAceImported0' "$T/build-m17.9/ace-link/ace-artifacts.cmake"
echo 'M17.9-ACE-BUILD-LINK-CONTRACT-OK (automatic GN output discovery exercised with fake-tool fixture; real Ace compilation remains device-side)'
# A project-only Ninja graph with no Ace outputs must produce a precise
# missing-OpenHarmony-graph diagnosis, not the obsolete auto_ace_shared_outputs_discovered blocker.
python3 "$DRIVER" --root "$T" --build-dir missing-gn-out --auto --execute \
  --ninja "$T/bin/ninja" --readelf "$T/bin/llvm-readelf" --out-dir build-no-graph >/dev/null 2>&1 || true
python3 - "$T/build-no-graph/M17.9-ACE-BUILD-LINK-REPORT.json" <<'PY'
import json,sys
r=json.load(open(sys.argv[1]))
names={x['name'] for x in r['checks']}
assert 'ace_gn_graph_ready' in names
assert 'auto_ace_shared_outputs_discovered' not in names
assert r['status']=='BLOCKED'
PY
echo 'M17.9-GN-GRAPH-DIAGNOSIS-CONTRACT-OK'
