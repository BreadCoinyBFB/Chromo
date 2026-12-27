#!/usr/bin/env bash
# Host check: export names and native imports of the Calc_Demo fixture.
set -euo pipefail
R="$(cd "$(dirname "$0")/.." && pwd)"
python3 - "$R" <<'PY'
import sys; r=sys.argv[1]; sys.path.insert(0, r+'/tools')
from abc_modules import records
m={n.rsplit('/entry/',1)[1].rstrip(';'):v for n,v in records(open(r+'/modules.abc','rb').read())}
assert [e[0] for e in m['ets/MainAbility/MainAbility']['exports']]==['default']
assert '@ohos:app.ability.UIAbility' in m['ets/MainAbility/MainAbility']['requests']
nat={q for v in m.values() for q in v['requests'] if q.startswith('@ohos:')}
assert len(nat)==7, nat
print('PASS module exports and native imports')
PY
