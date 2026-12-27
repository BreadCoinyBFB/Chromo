#!/usr/bin/env bash
# Stage 1: run OpenHarmony runtime_core's Ruby/ERB generators for libpandabase.
# Mirrors the ark_gen_file / action rules in arkcompiler_runtime_core/libpandabase/BUILD.gn (v6.1-Release).
# Usage: scripts/gen-base.sh [build-dir]    (default: build)
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
RC=$ROOT/third_party/arkcompiler_runtime_core
B=${1:-$ROOT/build}; OUT=$B/ark/gen/libpandabase
[ -d "$RC" ] || { echo "missing $RC (run scripts/pin-sources.sh)"; exit 1; }
command -v ruby >/dev/null || { echo "ruby not installed (pkg install ruby)"; exit 1; }
command -v python3 >/dev/null || { echo "python not installed"; exit 1; }
# Ruby >= 3.5 no longer ships ostruct; use our shim (does not modify OpenHarmony sources).
export RUBYOPT="-I$ROOT/scripts/rubyshim -rostruct -rerb_compat"
mkdir -p "$OUT/include" "$OUT/generated" "$B/ark/gen"
gen() { ruby "$RC/isa/gen.rb" --template "$1" --data "$2" --require "$3" --output "$4"; echo "  generated $(basename "$4")"; }

# No plugins are enabled (plugins/ecmascript has no subproject_sources.gn) -> default file only.
# Some source checkouts omit this tracked template (for example, incomplete/sparse worktrees).
# Keep the upstream v6.1 default content as a fallback; logger_gen only needs the empty plugin list.
if [ -f "$RC/templates/plugin_options.yaml" ]; then
  cp "$RC/templates/plugin_options.yaml" "$B/ark/gen/plugin_options.yaml"
else
  echo "  upstream plugin_options.yaml absent; using the upstream empty-plugin default"
  cat > "$B/ark/gen/plugin_options.yaml" <<'YAML'
module:
  name: language_plugins_options

plugins:
YAML
fi
L=$RC/libpandabase
gen "$L/events/events_gen.h.erb"      "$L/events/events.yaml" "$L/events/events.rb"   "$OUT/events_gen.h"
gen "$RC/templates/options/options.h.erb" "$L/options.yaml"   "$RC/templates/common.rb" "$OUT/generated/base_options.h"
ruby "$RC/libpandabase/templates/logger_gen.rb" -p "$B/ark/gen/plugin_options.yaml" -d "$L/templates/logger.yaml" -o "$OUT/logger.yaml"
echo "  generated logger.yaml"
gen "$L/templates/logger_enum_gen.h.erb"     "$OUT/logger.yaml" "$L/templates/logger.rb" "$OUT/include/logger_enum_gen.h"
gen "$L/templates/logger_impl_gen.inc.erb"   "$OUT/logger.yaml" "$L/templates/logger.rb" "$OUT/include/logger_impl_gen.inc"
bash "$RC/gn/build/make_version_file.sh" "$RC" "$L/templates/ark_version.h.in" "$OUT/ark_version.h"
echo "  generated ark_version.h"
for f in events_gen.h generated/base_options.h include/logger_enum_gen.h include/logger_impl_gen.inc ark_version.h; do
  [ -s "$OUT/$f" ] || { echo "FAILED: $OUT/$f missing or empty"; exit 1; }
done
echo "gen-base: OK ($OUT)"
