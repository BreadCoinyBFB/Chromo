#!/usr/bin/env bash
# Usage: tests/run_tests.sh /path/to/chromo
# Tests the CLI against synthetic fixtures. The "stand-in VM" tests exercise ONLY the
# process bridge (spawn/capture/exit-status); they are NOT evidence that Ark works.
set -u
ROOT=$(cd "$(dirname "$0")/.." && pwd); CH=$(realpath "${1:?path to chromo}"); T=$(mktemp -d); pass=0; fail=0
chk() { # name expected_exit cmd...
  local n=$1 want=$2; shift 2; out=$("$@" 2>&1); got=$?
  if [ "$got" = "$want" ]; then pass=$((pass+1)); echo "PASS $n"; else fail=$((fail+1)); echo "FAIL $n (exit $got, want $want)"; echo "$out"; fi
}
has() { # name pattern cmd...
  local n=$1 p=$2; shift 2; if "$@" 2>&1 | grep -q -- "$p"; then pass=$((pass+1)); echo "PASS $n"; else fail=$((fail+1)); echo "FAIL $n"; fi
}
cd "$T"; mkdir -p h/ets h/libs/arm65-v8a h/resources/base/element h/resources/rawfile h/resources/media
make_abc() { python3 - "$1" "$2" <<'PYABC'
import struct,sys
path,declared=sys.argv[1],int(sys.argv[2])
h=struct.pack('<8sI4B11I',b'PANDA\0\0\0',0,12,0,6,0,declared,*([0]*10))
open(path,'wb').write(h)
PYABC
}
make_region_abc() { python3 - "$1" <<'PYABC'
import struct,sys
h=struct.pack('<8sI4B11I',b'PANDA\0\0\0',0,12,0,6,0,140,0,0,0,0,0,0,0,0,1,100)
# ArkTS v12+ IndexHeader: class count/off, method-string-literal count/off, then reserved words.
# Poison reserved words to ensure the parser never treats them as index counts.
r=struct.pack('<10I',60,100,0,0,0,0,0xffffffff,0xffffffff,0xffffffff,0xffffffff)
open(sys.argv[1],'wb').write(h+b'\0'*40+r)
PYABC
}
make_class_abc() { python3 - "$1" <<'PYABC'
import struct,sys
name=b'Ldemo/Main;'
encoded=(len(name)<<1)|1
prefix=bytes([encoded])
class_off=64
payload=prefix+name+b'\0'
size=60+4+len(payload)
h=struct.pack('<8sI4B11I',b'PANDA\0\0\0',0,0,0,0,2,size,0,0,1,60,0,0,0,0,0,0)
open(sys.argv[1],'wb').write(h+struct.pack('<I',class_off)+payload)
PYABC
}
make_class_metadata_abc() { python3 - "$1" <<'PYABC'
import struct,sys
name=b'Ldemo/Main;'
record=bytes([(len(name)<<1)|1])+name+b'\0'+struct.pack('<I',0)+bytes([1,2,3])
class_off=64
size=60+4+len(record)
h=struct.pack('<8sI4B11I',b'PANDA\0\0\0',0,12,0,6,0,size,0,0,1,60,0,0,0,0,0,0)
open(sys.argv[1],'wb').write(h+struct.pack('<I',class_off)+record)
PYABC
}
make_member_abc() { python3 - "$1" <<'PYABC'
import struct,sys
path=sys.argv[1]
def uleb(v):
    out=bytearray()
    while True:
        b=v&0x7f; v >>= 7
        if v: out.append(b|0x80)
        else: out.append(b); return bytes(out)
cls=b'Ldemo/Main;'; field=b'count'; method=b'compute'
class_prefix=bytes([(len(cls)<<1)|1])+cls+b'\0'+struct.pack('<I',0)+uleb(1)+uleb(1)+uleb(1)+b'\0'
member_start=64+len(class_prefix)
strings_off=member_start+20
field_rec=struct.pack('<HHI',0,5,strings_off)+uleb(8)+b'\0'
method_rec=struct.pack('<HHI',0,0,strings_off+len(field)+2)+uleb(9)+b'\0'
strings=bytes([(len(field)<<1)|1])+field+b'\0'+bytes([(len(method)<<1)|1])+method+b'\0'
body=class_prefix+field_rec+method_rec+strings
size=60+4+len(body)
h=struct.pack('<8sI4B11I',b'PANDA\0\0\0',0,12,0,6,0,size,0,0,1,60,0,0,0,0,0,0)
open(path,'wb').write(h+struct.pack('<I',64)+body)
PYABC
}
make_code_window_abc() { python3 - "$1" <<'PYCODE'
import struct,sys
p=bytearray(80)
struct.pack_into('<8sI4B11I',p,0,b'PANDA\0\0\0',0,12,0,6,0,len(p),0,0,0,0,0,0,0,0,0,0)
p[60:68]=bytes([0x01,0xfd,0x22,0xfe,0x33,0xfc,0x44,0xaa])
open(sys.argv[1],'wb').write(p)
PYCODE
}
make_bad_member_abc() { python3 - "$1" <<'PYABC'
import struct,sys
name=b'Ldemo/Main;'; record=bytes([(len(name)<<1)|1])+name+b'\0'+struct.pack('<I',0)+bytes([1,1,0])
size=60+4+len(record); h=struct.pack('<8sI4B11I',b'PANDA\0\0\0',0,12,0,6,0,size,0,0,1,60,0,0,0,0,0,0)
open(sys.argv[1],'wb').write(h+struct.pack('<I',64)+record)
PYABC
}
make_bad_class_metadata_abc() { python3 - "$1" <<'PYABC'
import struct,sys
name=b'Ldemo/Main;'
record=bytes([(len(name)<<1)|1])+name+b'\0'+struct.pack('<I',0)+bytes([0x80])
class_off=64; size=60+4+len(record)
h=struct.pack('<8sI4B11I',b'PANDA\0\0\0',0,12,0,6,0,size,0,0,1,60,0,0,0,0,0,0)
open(sys.argv[1],'wb').write(h+struct.pack('<I',class_off)+record)
PYABC
}
make_bad_class_abc() { python3 - "$1" <<'PYABC'
import struct,sys
# A class index points to a truncated ULEB128 string length.
size=65
h=struct.pack('<8sI4B11I',b'PANDA\0\0\0',0,0,0,0,2,size,0,0,1,60,0,0,0,0,0,0)
open(sys.argv[1],'wb').write(h+struct.pack('<I',64)+b'\x80')
PYABC
}
make_bad_region_abc() { python3 - "$1" <<'PYABC'
import struct,sys
h=struct.pack('<8sI4B11I',b'PANDA\0\0\0',0,12,0,6,0,100,0,0,0,0,0,0,0,0,1,80)
r=struct.pack('<10I',90,70,0,0,0,0,0,0,0,0)
open(sys.argv[1],'wb').write(h+b'\0'*20+r)
PYABC
}
cat > h/module.json5 <<'J'
{ // comment
  "app": { "bundleName": "com.t.x", "versionName": "1.0" },
  "module": { "name": "entry", "type": "entry", "mainElement": "A", "compileMode": "esmodule", "deviceTypes": ["phone"],
    "abilities": [ { "name": "A", "srcEntry": "./ets/entryability/A.ets", }, ], },
}
J
make_abc h/ets/modules.abc 60
# Minimal RestoolV2 resources.index with two KEYS configurations and one
# STRING resource containing default and qualified values.
printf 'RestoolV2 6.1.0.003' > h/resources.index
head -c 109 /dev/zero >> h/resources.index
# total length=271, keyCount=2, DATA block offset=217
printf '\x0f\x01\x00\x00\x02\x00\x00\x00\xd9\x00\x00\x00' >> h/resources.index
# KEYS configId=1 with one color-mode parameter, followed by default configId=0
printf 'KEYS\x01\x00\x00\x00\x01\x00\x00\x00\x06\x00\x00\x00\x00\x00\x00\x00' >> h/resources.index
printf 'KEYS\x00\x00\x00\x00\x00\x00\x00\x00' >> h/resources.index
# IDSS: length=45, one type, one resource
printf 'IDSS\x2d\x00\x00\x00\x01\x00\x00\x00\x01\x00\x00\x00' >> h/resources.index
# ResType STRING(9): length=29, count=1; ResIndex name=title
printf '\x09\x00\x00\x00\x1d\x00\x00\x00\x01\x00\x00\x00' >> h/resources.index
printf '\x01\x00\x00\x01\x01\x01\x00\x00\x05\x00\x00\x00title' >> h/resources.index
# DATA: length=40, idCount=1; default payload at 257, config 1 at 264
printf 'DATA\x28\x00\x00\x00\x01\x00\x00\x00' >> h/resources.index
printf '\x01\x00\x00\x01\x1c\x00\x00\x00\x02\x00\x00\x00' >> h/resources.index
printf '\x00\x00\x00\x00\x01\x01\x00\x00' >> h/resources.index
printf '\x01\x00\x00\x00\x08\x01\x00\x00' >> h/resources.index
printf '\x05\x00hello\x05\x00world' >> h/resources.index
 echo x > h/resources/base/a.json
 echo image > h/resources/base/icon.png
 echo sound > h/resources/media/tone.mp3
 echo text > h/resources/rawfile/readme.txt
 echo '{"string":"hello"}' > h/resources/base/element/string.json
# A host ELF fixture validates that inspect reads ELF metadata, not just filenames.
if [ -x /bin/ls ]; then cp /bin/ls h/libs/arm65-v8a/libfixture.so; fi
(cd h && zip -q -r ../ok.hap .)
mkdir -p bad-index
printf 'not a resources index' > bad-index/resources.index
(cd bad-index && zip -q ../bad-index.hap resources.index)
make_abc ok.abc 60
make_abc trunc.abc 64
make_region_abc region.abc
make_bad_region_abc bad-region.abc
make_class_abc class.abc
make_bad_class_abc bad-class.abc
make_class_metadata_abc class-metadata.abc
make_bad_class_metadata_abc bad-class-metadata.abc
make_member_abc members.abc
has m911-abc-class-registration "\[M9.11\] ABC class metadata registration: PASS" "$CH" runtime vm abc-class-demo members.abc
make_bad_member_abc bad-members.abc
make_code_window_abc code-window.abc
# Explicit-offset literal-array fixture: encoded count 4 => two scalar entries.
python3 - <<'PYLIT'
import struct
p=bytearray(0x54)
struct.pack_into('<8sI4B11I',p,0,b'PANDA\0\0\0',0,12,0,6,0,len(p),0,0,0,0,0,0,0,0,0,0)
struct.pack_into('<I',p,60,4)
p[64]=2; struct.pack_into('<I',p,65,42)
p[69]=5; struct.pack_into('<I',p,70,0x50)
p[0x50:0x54]=b'demo'
open('literals.abc','wb').write(p)
open('bad-literals.abc','wb').write(p[:70])
PYLIT
echo junk-not-abc-file-at-all > junk.abc; echo "not zip" > bad.hap
chk version 0 "$CH" --version
has version-m72 "0.14.7-m14.7" "$CH" --version
chk abc-inspect-valid-unknown-range 0 env CHROMO_ES2ABC="$T/missing-es2abc" "$CH" abc inspect ok.abc
has abc-inspect-header "Header size *: 60 bytes" env CHROMO_ES2ABC="$T/missing-es2abc" "$CH" abc inspect ok.abc
has abc-inspect-checksum-boundary "algorithm/value not verified" env CHROMO_ES2ABC="$T/missing-es2abc" "$CH" abc inspect ok.abc
has abc-inspect-structure-depth "global indexes, region headers and index bounds validated" env CHROMO_ES2ABC="$T/missing-es2abc" "$CH" abc inspect ok.abc
has abc-inspect-modern-layout "ArkTS v12+" env CHROMO_ES2ABC="$T/missing-es2abc" "$CH" abc inspect region.abc
has abc-inspect-reserved-ignored "method/string/literal=0" env CHROMO_ES2ABC="$T/missing-es2abc" "$CH" abc inspect region.abc
has abc-inspect-no-entity-decode "class/method/string/code records remain opaque" env CHROMO_ES2ABC="$T/missing-es2abc" "$CH" abc inspect ok.abc
has abc-inspect-no-execution-claim "Execution readiness *: NOT ESTABLISHED" env CHROMO_ES2ABC="$T/missing-es2abc" "$CH" abc inspect ok.abc
chk abc-inspect-truncated 1 "$CH" abc inspect trunc.abc
chk abc-inspect-region-valid 0 "$CH" abc inspect region.abc
has abc-inspect-region-count "Index regions *: 1 region" "$CH" abc inspect region.abc
chk abc-inspect-region-invalid 1 "$CH" abc inspect bad-region.abc
chk abc-inspect-invalid-magic 1 "$CH" abc inspect junk.abc
chk abc-classes-decode 0 "$CH" abc classes class.abc
has abc-classes-name "Ldemo/Main;" "$CH" abc classes class.abc
has abc-classes-decoded-count "Decoded classes *: 1 / 1" "$CH" abc classes class.abc
has abc-structure-class-name-pass "Class-name decoding *: PASS" "$CH" abc structure class.abc
chk abc-classes-truncated-uleb 1 "$CH" abc classes bad-class.abc
chk abc-class-metadata-decode 0 "$CH" abc class-metadata class-metadata.abc
has abc-class-metadata-name "Ldemo/Main;" "$CH" abc class-metadata class-metadata.abc
has abc-class-metadata-fields "fields *: 2" "$CH" abc class-metadata class-metadata.abc
has abc-class-metadata-methods "methods *: 3" "$CH" abc class-metadata class-metadata.abc
chk abc-class-metadata-truncated 1 "$CH" abc class-metadata bad-class-metadata.abc
chk abc-members-decode 0 "$CH" abc members members.abc
has abc-members-field-name "FIELD Ldemo/Main;.count" "$CH" abc members members.abc
has abc-members-method-name "METHOD Ldemo/Main;.compute" "$CH" abc members members.abc
has abc-members-field-total "Decoded fields *: 1" "$CH" abc members members.abc
has abc-members-method-total "Decoded methods *: 1" "$CH" abc members members.abc
has abc-members-not-executed "Execution readiness *: NOT ESTABLISHED" "$CH" abc members members.abc
chk abc-members-truncated-record 1 "$CH" abc members bad-members.abc
chk abc-literals-explicit-offset 0 "$CH" abc literals literals.abc 60
has abc-literals-integer "INTEGER" "$CH" abc literals literals.abc 60
has abc-literals-string-offset "STRING_OFFSET" "$CH" abc literals literals.abc 60
chk abc-literals-truncated-payload 1 "$CH" abc literals bad-literals.abc 60
chk abc-literals-invalid-offset 1 "$CH" abc literals literals.abc 0
chk abc-bytecode-window-valid 0 "$CH" abc bytecode-window code-window.abc 60 8
has abc-bytecode-window-prefixes "fd:22 fe:33 fc:44" "$CH" abc bytecode-window code-window.abc 60 8
has abc-bytecode-window-raw "01 fd 22 fe 33 fc 44 aa" "$CH" abc bytecode-window code-window.abc 60 8
has abc-bytecode-window-no-disassembly "Instruction decode *: NOT ESTABLISHED" "$CH" abc bytecode-window code-window.abc 60 8
chk abc-bytecode-window-out-of-bounds 1 "$CH" abc bytecode-window code-window.abc 76 8
chk abc-bytecode-window-zero-length 2 "$CH" abc bytecode-window code-window.abc 60 0
chk abc-bytecode-window-too-long 2 "$CH" abc bytecode-window code-window.abc 60 4097
chk abc-report-valid 0 "$CH" abc report members.abc
has abc-report-heading "Unified ABC Inspection Report (M6.12)" "$CH" abc report members.abc
has abc-report-members "Field/method records    : PASS (1 fields, 1 methods)" "$CH" abc report members.abc
has abc-report-crossrefs "Cross-reference result  : PASS" "$CH" abc report members.abc
has abc-report-no-execution "Execution readiness     : NOT ESTABLISHED" "$CH" abc report members.abc
chk abc-report-invalid 1 "$CH" abc report missing.abc
chk abc-crossrefs-compat-alias 0 "$CH" abc crossrefs members.abc
has abc-crossrefs-alias-result "Cross-reference result  : PASS" "$CH" abc crossrefs members.abc
cat > es2abc-range <<'E'
#!/bin/sh
case "$1" in
  --bc-version) echo 12.0.6.0 ;;
  --bc-min-version) echo 12.0.0.0 ;;
  *) exit 2 ;;
esac
E
chmod +x es2abc-range
chk abc-inspect-range-match 0 env CHROMO_ES2ABC="$T/es2abc-range" "$CH" abc inspect ok.abc
has abc-inspect-range-result "WITHIN REPORTED TOOLCHAIN RANGE" env CHROMO_ES2ABC="$T/es2abc-range" "$CH" abc inspect ok.abc
cat > es2abc-narrow <<'E'
#!/bin/sh
case "$1" in
  --bc-version|--bc-min-version) echo 13.0.1.0 ;;
  *) exit 2 ;;
esac
E
chmod +x es2abc-narrow
chk abc-inspect-range-outside 3 env CHROMO_ES2ABC="$T/es2abc-narrow" "$CH" abc inspect ok.abc
chk inspect-ok 0 "$CH" inspect ok.hap
chk hap-load-ok 0 "$CH" load ok.hap
has hap-load-stage "HAP package loaded (M2.6)" "$CH" load ok.hap
has hap-load-members "ZIP members.*validated" "$CH" load ok.hap
has hap-load-abc "ABC modules *: 1" "$CH" load ok.hap
has hap-load-stage-type "Module type *: entry" "$CH" load ok.hap
has hap-load-compile-mode "Compile mode *: esmodule" "$CH" load ok.hap
has hap-load-main-ability "Main ability *: A" "$CH" load ok.hap
has hap-load-normalized-entry "Source entry *: ets/entryability/A.ets" "$CH" load ok.hap
has hap-load-stage-resolution "Resolution *: success" "$CH" load ok.hap
has hap-load-m25-banner "HAP package loaded (M2.6)" "$CH" load ok.hap
has hap-load-abc-registry "ABC module registry (M2.3)" "$CH" load ok.hap
has hap-load-abc-logical-name "Logical name *: modules" "$CH" load ok.hap
has hap-load-abc-role "Role *: application module bundle" "$CH" load ok.hap
has hap-load-abc-version-map "ABC version *: 12.0.6.0" "$CH" load ok.hap
has hap-load-abc-entry-candidate "Entry map *: candidate only" "$CH" load ok.hap
has hap-load-abc-no-false-execution "Execution *: not started" "$CH" load ok.hap
has hap-load-resource-integration "Resource integration (M2.4)" "$CH" load ok.hap
has hap-load-native-registry "Native registry (M2.5)" "$CH" load ok.hap
has hap-load-native-no-load "Loading *: not attempted (registry only)" "$CH" load ok.hap
has hap-load-native-abi "Package ABI *: arm65-v8a" "$CH" load ok.hap
has hap-load-native-dependency-total "Dependency totals: packaged=" "$CH" load ok.hap
has hap-load-m26-banner "Application initialization (M2.6)" "$CH" load ok.hap
has hap-load-m26-state "State *: initialized with warnings" "$CH" load ok.hap
has hap-load-m26-ability "Main Ability *: A" "$CH" load ok.hap
has hap-load-m26-abc "ABC candidates *: 1" "$CH" load ok.hap
has hap-load-m26-resources "Resources *: attached" "$CH" load ok.hap
has hap-load-m26-no-launch "Launch *: not started" "$CH" load ok.hap
has hap-load-resource-index "Index *: decoded" "$CH" load ok.hap
has hap-load-resource-entry-count "Index entries: 2" "$CH" load ok.hap
has hap-load-resource-lookup-default "Value *: hello" "$CH" load ok.hap --resource 0x01000001
has hap-load-resource-lookup-dark "Value *: world" "$CH" load ok.hap --resource 0x01000001 --qualifier dark
chk hap-load-resource-invalid-id 64 "$CH" load ok.hap --resource not-an-id
chk hap-load-resource-missing-id 4 "$CH" load ok.hap --resource 0xdeadbeef
has inspect-stage "App model    : stage" "$CH" inspect ok.hap
has inspect-abc "ets/modules.abc" "$CH" inspect ok.hap
has inspect-json5 "com.t.x" "$CH" inspect ok.hap
has inspect-compile-mode "Compile mode : esmodule" "$CH" inspect ok.hap
has inspect-entry-source "Entry source : ./ets/entryability/A.ets" "$CH" inspect ok.hap
chk resources-ok 0 "$CH" resources ok.hap
has resources-count "Resource files      : 5" "$CH" resources ok.hap
has resources-image "Images *: 1" "$CH" resources ok.hap
has resources-media "Media *: 1" "$CH" resources ok.hap
has resources-strings "String data *: 1" "$CH" resources ok.hap
has resources-rawfile "Raw files *: 1" "$CH" resources ok.hap
has resources-index "resources.index *: present" "$CH" resources ok.hap
has resources-index-version "Format version *: RestoolV2 6.1.0.003" "$CH" resources ok.hap
has resources-index-entry "string *title" "$CH" resources ok.hap
has resources-index-value "value: hello" "$CH" resources ok.hap
has resources-index-qualified "[dark]" "$CH" resources ok.hap
has resolve-default "Value *: hello" "$CH" resolve ok.hap 0x01000001
has resolve-dark "Value *: world" "$CH" resolve ok.hap 0x01000001 dark
has resolve-dark-case-insensitive "Value *: world" "$CH" resolve ok.hap 0x01000001 DARK
has resolve-explicit-default "Value *: hello" "$CH" resolve ok.hap 0x01000001 default
has resolve-fallback "Selected *: default (default fallback)" "$CH" resolve ok.hap 0x01000001 tablet
chk resolve-invalid-id 64 "$CH" resolve ok.hap not-an-id
chk resolve-missing-id 4 "$CH" resolve ok.hap 0xdeadbeef
chk resources-badzip 1 "$CH" resources bad.hap
chk resources-index-invalid 3 "$CH" resources bad-index.hap
chk resources-missing 1 "$CH" resources nope.hap
has inspect-abc-version "version 12.0.6.0" "$CH" inspect ok.hap
cat > es2abc-range <<'E'
#!/bin/sh
case "$1" in
  --bc-version) echo 13.0.1.0 ;;
  --bc-min-version) echo 0.0.0.2 ;;
  *) exit 2 ;;
esac
E
chmod +x es2abc-range
has inspect-abc-range-match "within es2abc supported range" env CHROMO_ES2ABC="$T/es2abc-range" "$CH" inspect ok.hap
cat > es2abc-narrow <<'E'
#!/bin/sh
case "$1" in
  --bc-version|--bc-min-version) echo 13.0.1.0 ;;
  *) exit 2 ;;
esac
E
chmod +x es2abc-narrow
chk inspect-abc-range-reject 3 env CHROMO_ES2ABC="$T/es2abc-narrow" "$CH" inspect ok.hap
if [ -f h/libs/arm65-v8a/libfixture.so ]; then
  has inspect-elf-architecture "ELF architecture: " "$CH" inspect ok.hap
  has inspect-elf-needed "DT_NEEDED:" "$CH" inspect ok.hap
fi
chk inspect-badzip 1 "$CH" inspect bad.hap
mkdir -p no-meta; echo payload > no-meta/payload.bin; (cd no-meta && zip -q ../no-meta.hap payload.bin)
chk hap-load-no-metadata 1 "$CH" load no-meta.hap
# A metadata srcEntry is untrusted package input: traversal must be rejected.
cp -r h h-unsafe
sed 's#./ets/entryability/A.ets#../escape.ets#' h/module.json5 > h-unsafe/module.json5
(cd h-unsafe && zip -q -r ../unsafe-src-entry.hap .)
chk hap-load-unsafe-src-entry 1 "$CH" load unsafe-src-entry.hap
has hap-load-unsafe-src-entry-diagnostic "unsafe path component" "$CH" load unsafe-src-entry.hap
chk hap-load-badzip 1 "$CH" load bad.hap
chk inspect-missing 1 "$CH" inspect nope.hap
chk abc-junk 1 "$CH" run-bytecode junk.abc
chk abc-trunc 1 "$CH" run-bytecode trunc.abc
chk no-runtime 4 env CHROMO_ARK_VM="$T/missing-ark-js-vm" PATH=/nonexistent "$CH" run-bytecode ok.abc
chk hap-abc-missing 1 "$CH" run-hap-abc ok.hap missing.abc
chk hap-abc-invalid 64 "$CH" run-hap-abc ok.hap resources/base/a.json
chk hap-abc-bridge 0 env CHROMO_SKIP_ELF_CHECK=1 CHROMO_ARK_VM=/bin/echo "$CH" run-hap-abc ok.hap ets/modules.abc
has hap-abc-bridge-entry "chromo-m19-abc-" env CHROMO_SKIP_ELF_CHECK=1 CHROMO_ARK_VM=/bin/echo "$CH" run-hap-abc ok.hap ets/modules.abc
cat > ark-suffix-check <<'E'
#!/bin/sh
for last do :; done
case "$last" in
  *.abc) [ -f "$last" ] || exit 8; echo "accepted ABC path: $last" ;;
  *) echo "missing .abc suffix: $last" >&2; exit 9 ;;
esac
E
chmod +x ark-suffix-check
chk hap-abc-suffix-required 0 env CHROMO_SKIP_ELF_CHECK=1 CHROMO_ARK_VM="$T/ark-suffix-check" "$CH" run-hap-abc ok.hap ets/modules.abc
has hap-abc-suffix-path "accepted ABC path: .*entry.abc" env CHROMO_SKIP_ELF_CHECK=1 CHROMO_ARK_VM="$T/ark-suffix-check" "$CH" run-hap-abc ok.hap ets/modules.abc
cat > ark-no-standalone-entry <<'E'
#!/bin/sh
echo "ReferenceError: Cannot find module '_GLOBAL::func_main_0' , which is application Entry Point" >&2
echo "Cannot execute ark file '$3' with entry '_GLOBAL::func_main_0'" >&2
exit 255
E
chmod +x ark-no-standalone-entry
has hap-abc-entrypoint-diagnostic "HAP launch requires module/ability loading" env CHROMO_SKIP_ELF_CHECK=1 CHROMO_ARK_VM="$T/ark-no-standalone-entry" "$CH" run-hap-abc ok.hap ets/modules.abc
[ "$(uname -m)" != aarch64 ] && chk wrong-arch-vm 4 env CHROMO_ARK_VM=/bin/true "$CH" run-bytecode ok.abc  # only meaningful on non-aarch64 hosts
chk vnc-unimpl 2 "$CH" vnc start
# process-bridge tests: /bin/echo and /bin/false stand in for the VM (NOT Ark!)
chk bridge-exit0 0 env CHROMO_SKIP_ELF_CHECK=1 CHROMO_ARK_VM=/bin/echo "$CH" run-bytecode ok.abc
has bridge-stdout "ok.abc" env CHROMO_SKIP_ELF_CHECK=1 CHROMO_ARK_VM=/bin/echo "$CH" run-bytecode ok.abc
chk bridge-exit1 6 env CHROMO_SKIP_ELF_CHECK=1 CHROMO_ARK_VM=/bin/false "$CH" run-bytecode ok.abc
has accept-banner "Chromo M2.7 HAP acceptance" "$CH" accept ok.hap
has accept-zip "\[PASS\].*zip_validation" "$CH" accept ok.hap
has accept-stage "\[PASS\].*stage_metadata" "$CH" accept ok.hap
has accept-abc "\[PASS\].*abc_discovery" "$CH" accept ok.hap
has accept-resources "\[PASS\].*resource_integration" "$CH" accept ok.hap
has accept-app-init "\[PASS\].*application_initialization" "$CH" accept ok.hap
has accept-no-execution "Runtime : not launched" "$CH" accept ok.hap
chk accept-json-file 0 "$CH" accept ok.hap --report acceptance.json
has accept-json-milestone '"milestone": "M2.7"' grep -F '"milestone": "M2.7"' acceptance.json
has accept-json-result '"result": "ACCEPTED_WITH_WARNINGS"' grep -F '"result": "ACCEPTED_WITH_WARNINGS"' acceptance.json
chk accept-invalid-hap 1 "$CH" accept bad.hap
has api-registry-banner "Chromo HarmonyOS API Registry (M3.1)" "$CH" api list
has api-registry-count "Registered modules: 8" "$CH" api list
has api-registry-ability "@ohos.app.ability" "$CH" api list
has api-registry-resource "@ohos.resourceManager" "$CH" api list
has api-registry-status-note "Registry metadata only; per-module implementation status is listed above" "$CH" api list
has api-inspect-name "Name *: @ohos.hilog" "$CH" api inspect @ohos.hilog
has api-inspect-not-callable "Callable *: no" "$CH" api inspect @ohos.hilog
chk api-unknown-module 4 "$CH" api inspect @ohos.notRegistered
nhas_api_dummy=0
cat > imports.ets <<'ETS'
import ability from '@ohos.app.ability';
import hilog from '@ohos.hilog';
import unknown from '@ohos.notRegistered';
const lazy = import('@ohos.resourceManager');
ETS
has api-resolve-registered "Resolution: registered" "$CH" api resolve @ohos.app.ability
has api-resolve-not-callable "Callable  : no" "$CH" api resolve @ohos.app.ability
has api-resolve-status "API status: native lifecycle foundation implemented; ArkTS binding pending" "$CH" api resolve @ohos.app.ability
has api-resolve-resource-status "API status: native resource-index lookup foundation implemented; ArkTS binding pending" "$CH" api resolve @ohos.resourceManager
chk api-resolve-unknown 4 "$CH" api resolve @ohos.notRegistered
chk api-scan-mixed 1 "$CH" api scan imports.ets
has api-scan-registered "\[REGISTERED; NOT CALLABLE\] @ohos.hilog" "$CH" api scan imports.ets
has api-scan-unknown "\[UNKNOWN\] @ohos.notRegistered" "$CH" api scan imports.ets

has api-ability-foundation-banner "Application and Ability API Foundation (M3.3)" "$CH" api ability inspect
has api-ability-context "ApplicationContext *: native metadata container" "$CH" api ability inspect
has api-ability-lifecycle-states "CREATED, FOREGROUND, BACKGROUND, TERMINATED" "$CH" api ability inspect
has api-ability-not-callable "ArkTS callable *: no" "$CH" api ability inspect
chk api-ability-demo 0 "$CH" api ability demo com.example.demo entry MainAbility
has api-ability-create-state "create     -> CREATED" "$CH" api ability demo com.example.demo entry MainAbility
has api-ability-foreground-state "foreground -> FOREGROUND" "$CH" api ability demo com.example.demo entry MainAbility
has api-ability-background-state "background -> BACKGROUND" "$CH" api ability demo com.example.demo entry MainAbility
has api-ability-terminate-state "terminate  -> TERMINATED" "$CH" api ability demo com.example.demo entry MainAbility
has api-ability-demo-result "lifecycle sequence passed" "$CH" api ability demo com.example.demo entry MainAbility
has api-ability-no-os-claim "no ArkTS execution or OS Ability service integration" "$CH" api ability demo com.example.demo entry MainAbility
chk api-ability-empty-argument 64 "$CH" api ability demo "" entry MainAbility
has api-resource-manager-banner "ResourceManager API Foundation (M3.4)" "$CH" api resource inspect ok.hap
has api-resource-manager-index "Resource index *: decoded" "$CH" api resource inspect ok.hap
has api-resource-manager-arkts-boundary "ArkTS callable *: no" "$CH" api resource inspect ok.hap
chk api-resource-manager-get-default 0 "$CH" api resource get ok.hap 0x01000001
has api-resource-manager-value-default "Value *: hello" "$CH" api resource get ok.hap 0x01000001
has api-resource-manager-get-dark "Value *: world" "$CH" api resource get ok.hap 0x01000001 dark
has api-resource-manager-fallback "default fallback" "$CH" api resource get ok.hap 0x01000001 tablet
chk api-resource-manager-invalid-id 64 "$CH" api resource get ok.hap invalid
chk api-resource-manager-missing-id 4 "$CH" api resource get ok.hap 0xdeadbeef
chk api-resource-manager-bad-hap 1 "$CH" api resource inspect bad.hap
has api-hilog-inspect-banner "HiLog API Foundation (M3.5)" "$CH" api hilog inspect
has api-hilog-levels "DEBUG, INFO, WARN, ERROR, FATAL" "$CH" api hilog inspect
has api-hilog-not-callable "ArkTS callable *: no" "$CH" api hilog inspect
has api-hilog-no-system-claim "HarmonyOS service *: not integrated" "$CH" api hilog inspect
chk api-hilog-demo 0 "$CH" api hilog demo
has api-hilog-demo-info "\[INFO\].*\[Application\].*Ability initialized" "$CH" api hilog demo
has api-hilog-demo-debug "\[DEBUG\].*\[ResourceManager\].*Resource index attached" "$CH" api hilog demo
has api-hilog-demo-warn "\[WARN\].*API implementation pending" "$CH" api hilog demo
has api-hilog-demo-record-count "4 native log records emitted" "$CH" api hilog demo
chk api-hilog-write 0 "$CH" api hilog write INFO 0xD001100 TestTag "hello from test"
has api-hilog-write-format "\[INFO\].*domain=0x0d001100.*\[TestTag\].*hello from test" "$CH" api hilog write INFO 0xD001100 TestTag "hello from test"
chk api-hilog-invalid-level 64 "$CH" api hilog write TRACE 1 Tag message
chk api-hilog-invalid-domain 64 "$CH" api hilog write INFO nope Tag message
chk api-hilog-empty-tag 64 "$CH" api hilog write INFO 1 "" message
chk api-hilog-empty-message 64 "$CH" api hilog write INFO 1 Tag ""
has api-window-inspect-banner "Window API Foundation (M3.6)" "$CH" api window inspect
has api-window-lifecycle "CREATED, SHOWN, HIDDEN, DESTROYED" "$CH" api window inspect
has api-window-no-display-claim "Display integration *: not implemented" "$CH" api window inspect
chk api-window-demo 0 "$CH" api window demo
has api-window-demo-show "show    -> SHOWN" "$CH" api window demo
has api-window-demo-resize "resize  -> 1024x768" "$CH" api window demo
has api-window-demo-destroy "destroy -> DESTROYED" "$CH" api window demo
has api-window-demo-result "window state sequence passed" "$CH" api window demo
has api-window-no-vnc-claim "no real display surface or OS window service" "$CH" api window demo
chk api-window-create 0 "$CH" api window create MainWindow 1280 720
has api-window-create-size "Size   : 1280x720" "$CH" api window create MainWindow 1280 720
chk api-window-zero-width 64 "$CH" api window create MainWindow 0 720
chk api-window-negative-height 64 "$CH" api window create MainWindow 1280 -1
chk api-window-overflow 64 "$CH" api window create MainWindow 16385 720
chk api-window-empty-name 64 "$CH" api window create "" 800 600
has api-m37-banner "API Compatibility Check (M3.7)" "$CH" api compatibility
has api-m37-registry "Registry modules *: 8 (expected 8) \[PASS\]" "$CH" api compatibility
has api-m37-foundations "Native API foundations: 4 (expected 4) \[PASS\]" "$CH" api compatibility
has api-m37-pending "Registered-only modules: 4 (expected 4) \[PASS\]" "$CH" api compatibility
has api-m37-unknown-rejected "Unknown namespace reject: \[PASS\]" "$CH" api compatibility
has api-m37-no-arkts "ArkTS callable modules *: 0" "$CH" api compatibility
has api-m37-boundary "not full HarmonyOS API conformance" "$CH" api compatibility
chk api-m37-exit 0 "$CH" api compatibility
chk api-m37-unknown-command-args 64 "$CH" api compatibility extra
has api-surface-inspect "Display Surface, Drawing, Text & UI (M4.5)" "$CH" api surface inspect
has api-surface-format "RGBA8888" "$CH" api surface inspect
has api-surface-memory-cap "64 MiB" "$CH" api surface inspect
has api-surface-no-vnc-claim "not implemented (M5 planned)" "$CH" api surface inspect
chk api-surface-demo 0 "$CH" api surface demo
has api-surface-demo-pixel "getPixel *-> (2,1) = 0xFF0000FF" "$CH" api surface demo
has api-surface-demo-checksum "checksum *-> 0x26F923AB67931593" "$CH" api surface demo
has api-surface-demo-bounds "out-of-range pixel rejected: PASS" "$CH" api surface demo
has api-surface-demo-scope "no display surface, compositor, ArkTS, or VNC output" "$CH" api surface demo
chk api-surface-create 0 "$CH" api surface create MainSurface 1280 720
has api-surface-create-memory "Memory *: 3686400 bytes" "$CH" api surface create MainSurface 1280 720
chk api-surface-zero-width 64 "$CH" api surface create MainSurface 0 720
chk api-surface-negative-height 64 "$CH" api surface create MainSurface 1280 -1
chk api-surface-dimension-overflow 64 "$CH" api surface create MainSurface 16385 720
chk api-surface-memory-cap 64 "$CH" api surface create MainSurface 8192 8192
chk api-surface-empty-name 64 "$CH" api surface create "" 8 8
chk api-surface-unknown-command-args 64 "$CH" api surface create MainSurface 8 8 extra

has api-m42-primitives "Drawing primitives *: line, outline/fill circle, clipped rectangle" "$CH" api surface inspect
has api-m42-alpha "source-over RGBA8888 pixel blending" "$CH" api surface inspect
has api-m42-demo-drawing "clipped line, clipped rectangle, circle outline, filled circle: PASS" "$CH" api surface demo
has api-m42-demo-pixel-validation "clipped=0x0000FFFF outline=0xFF0000FF filled=0x00FF00FF: PASS" "$CH" api surface demo
has api-m42-demo-blend "source-over blend result 0x800000FF: PASS" "$CH" api surface demo
has api-m42-demo-result "framebuffer and drawing primitives passed" "$CH" api surface demo

has api-m43-banner "Display Surface, Drawing, Text & UI (M4.5)" "$CH" api surface inspect
has api-m43-font "built-in 5x7 bitmap ASCII glyphs" "$CH" api surface inspect
has api-m43-utf8 "UTF-8 decode, newline, tab, scale 1..8, clipping" "$CH" api surface inspect
chk api-m43-text-demo 0 "$CH" api surface text-demo
has api-m43-text-glyphs "ASCII glyphs, spacing and cursor advance: PASS" "$CH" api surface text-demo
has api-m43-text-layout "newline, tab support, scale 1..8: PASS" "$CH" api surface text-demo
has api-m43-text-utf8 "unsupported codepoint replaced with '\?'" "$CH" api surface text-demo
has api-m43-text-clipping "partially off-surface text safely clipped: PASS" "$CH" api surface text-demo
has api-m43-text-scale "invalid scale rejected: PASS" "$CH" api surface text-demo
has api-m43-text-result "bitmap text rendering passed" "$CH" api surface text-demo

# M4.4 native UI component and layout engine
chk api-m44-inspect 0 "$CH" api ui inspect
has api-m44-components "Panel, Label, Button" "$CH" api ui inspect
has api-m44-containers "Row, Column" "$CH" api ui inspect
has api-m44-layout "main-axis justify" "$CH" api ui inspect
has api-m44-safety "native framebuffer" "$CH" api ui inspect
has api-m44-no-arkui "ArkTS/ArkUI *: not implemented" "$CH" api ui inspect
chk api-m44-demo 0 "$CH" api ui demo
has api-m44-demo-components "rounded panel corner clipping: PASS" "$CH" api ui demo
has api-m44-demo-layout "start, center and end text placement: PASS" "$CH" api ui demo
has api-m44-demo-styling "reusable UiStyle applied to components: PASS" "$CH" api ui demo
has api-m44-demo-render "two-pixel border thickness verified: PASS" "$CH" api ui demo
has api-m44-demo-count "nodes *-> 8 (labels=2 buttons=2 panels=1 containers=3)" "$CH" api ui demo
has api-m44-demo-result "native UI styling and refinement passed" "$CH" api ui demo

# M4.5 UI styling and alignment
chk api-m45-inspect 0 "$CH" api ui inspect
has api-m45-style "reusable UiStyle" "$CH" api ui inspect
has api-m45-rounded "rounded corners" "$CH" api ui inspect
has api-m45-alignment "main-axis justify" "$CH" api ui inspect
chk api-m45-demo 0 "$CH" api ui demo
has api-m45-rounded-demo "rounded panel corner clipping: PASS" "$CH" api ui demo
has api-m45-border-demo "two-pixel border thickness verified: PASS" "$CH" api ui demo
has api-m45-align-demo "start, center and end text placement: PASS" "$CH" api ui demo
has api-m45-style-demo "reusable UiStyle applied to components: PASS" "$CH" api ui demo
has api-m45-sizing-demo "fixed/flexible layout retained: PASS" "$CH" api ui demo
has api-m45-scope "no pointer input, click handling, ArkUI, compositor, or VNC" "$CH" api ui demo


# M4.6 native UI pointer interaction foundation
chk api-m46-input-inspect 0 "$CH" api ui input inspect
has api-m46-hit-testing "nested Panel, Row, Column and Button bounds" "$CH" api ui input inspect
has api-m46-states "IDLE, HOVERED, PRESSED" "$CH" api ui input inspect
chk api-m46-input-demo 0 "$CH" api ui input demo
has api-m46-hit-demo "nested Panel/Row/Button targeting: PASS" "$CH" api ui input demo
has api-m46-hover-demo "button hover state: PASS" "$CH" api ui input demo
has api-m46-press-demo "pointer DOWN enters PRESSED state: PASS" "$CH" api ui input demo
has api-m46-click-demo "DOWN+UP on same button dispatches click: PASS" "$CH" api ui input demo
has api-m46-cancel-demo "release outside button does not click: PASS" "$CH" api ui input demo
has api-m46-leave-demo "pointer leave clears hover and pressed state: PASS" "$CH" api ui input demo
has api-m46-scope "synthetic pointer events only; no hardware, ArkTS, compositor or VNC" "$CH" api ui input demo

# M4.7 native UI keyboard focus and activation
$CH --version >/dev/null
chk api-m47-keyboard-inspect 0 "$CH" api ui keyboard inspect
has api-m47-focusable "Button components" "$CH" api ui keyboard inspect
has api-m47-navigation "TAB (next), SHIFT+TAB (previous), wraps" "$CH" api ui keyboard inspect
has api-m47-activation "ENTER and SPACE activate focused button" "$CH" api ui keyboard inspect
has api-m47-clear "ESCAPE clears focus" "$CH" api ui keyboard inspect
chk api-m47-keyboard-demo 0 "$CH" api ui keyboard demo
has api-m47-focus-demo "TAB traverses nested buttons in tree order: PASS" "$CH" api ui keyboard demo
has api-m47-reverse-demo "SHIFT+TAB moves to previous button: PASS" "$CH" api ui keyboard demo
has api-m47-wrap-demo "forward focus wraps to first button: PASS" "$CH" api ui keyboard demo
has api-m47-activate-demo "ENTER and SPACE activate focused button: PASS" "$CH" api ui keyboard demo
has api-m47-clear-demo "ESCAPE clears keyboard focus: PASS" "$CH" api ui keyboard demo
has api-m47-empty-demo "tree without buttons remains unfocused: PASS" "$CH" api ui keyboard demo
has api-m47-scope "synthetic key events only; no physical keyboard, ArkTS, compositor or VNC" "$CH" api ui keyboard demo


# M4.8 native editable text input
chk api-m48-text-inspect 0 "$CH" api ui text inspect
has api-m48-textfield "TextField" "$CH" api ui text inspect
has api-m48-editing "UTF-8 insertion, Backspace, Delete" "$CH" api ui text inspect
has api-m48-cursor "Left, Right, Home, End" "$CH" api ui text inspect
chk api-m48-text-demo 0 "$CH" api ui text demo
has api-m48-insert "cursor-position text insertion: PASS" "$CH" api ui text demo
has api-m48-movement "Left, Right, Home and End: PASS" "$CH" api ui text demo
has api-m48-delete "Backspace and Delete: PASS" "$CH" api ui text demo
has api-m48-utf8 "codepoint-safe cursor and deletion: PASS" "$CH" api ui text demo
has api-m48-limits "maximum byte length enforced: PASS" "$CH" api ui text demo
has api-m48-result "native editable text input passed" "$CH" api ui text demo

# M4.9 native UI state and data binding
chk api-m49-state-inspect 0 "$CH" api ui state inspect
has api-m49-state-store "keyed string values" "$CH" api ui state inspect
has api-m49-text-binding "Label and TextField content synchronization" "$CH" api ui state inspect
has api-m49-enabled-binding "state-driven component enabled/disabled flag" "$CH" api ui state inspect
chk api-m49-state-demo 0 "$CH" api ui state demo
has api-m49-sync "Label and TextField synchronized from shared state: PASS" "$CH" api ui state demo
has api-m49-update "changing state refreshes bound components: PASS" "$CH" api ui state demo
has api-m49-action "enabled Button updates action counter: PASS" "$CH" api ui state demo
has api-m49-disabled "disabled Button rejects action dispatch: PASS" "$CH" api ui state demo
has api-m49-validation "unbound/non-button actions rejected: PASS" "$CH" api ui state demo


# M4.10 integrated UI rendering and interaction
chk api-m410-integrated-inspect 0 "$CH" api ui integrated inspect
has api-m410-pipeline "state sync -> component render -> pointer dispatch -> state update" "$CH" api ui integrated inspect
chk api-m410-integrated-demo 0 "$CH" api ui integrated demo
has api-m410-render "Label, TextField and Button rendered to framebuffer: PASS" "$CH" api ui integrated demo
has api-m410-hover "pointer hover updates button visual state: PASS" "$CH" api ui integrated demo
has api-m410-press "pressed visual state rendered: PASS" "$CH" api ui integrated demo
has api-m410-action "pointer click dispatches bound button action: PASS" "$CH" api ui integrated demo
has api-m410-binding "updated state refreshes Label and TextField: PASS" "$CH" api ui integrated demo
has api-m410-disabled "disabled appearance and action rejection: PASS" "$CH" api ui integrated demo

# M4.11 native UI runtime and application surface
chk api-m411-runtime-inspect 0 "$CH" api ui runtime inspect
has api-m411-lifecycle "CREATED -> MOUNTED -> UNMOUNTED" "$CH" api ui runtime inspect
has api-m411-invalidation "dirty flag; coalesced until render" "$CH" api ui runtime inspect
chk api-m411-runtime-demo 0 "$CH" api ui runtime demo
has api-m411-mount "component root mounted once: PASS" "$CH" api ui runtime demo
has api-m411-render "dirty frame rendered and clean frame skipped: PASS" "$CH" api ui runtime demo
has api-m411-refresh "invalidation schedules next caller-driven render: PASS" "$CH" api ui runtime demo
has api-m411-resize "viewport resize marks frame dirty and redraws: PASS" "$CH" api ui runtime demo
has api-m411-safety "invalid lifecycle and dimensions rejected: PASS" "$CH" api ui runtime demo

# M4.12 native UI event loop and frame scheduling
chk api-m412-loop-inspect 0 "$CH" api ui loop inspect
has api-m412-bounded-queue "bounded FIFO, maximum 128 events" "$CH" api ui loop inspect
chk api-m412-loop-demo 0 "$CH" api ui loop demo
has api-m412-coalesce "multiple invalidations produce one requested frame: PASS" "$CH" api ui loop demo
has api-m412-overflow "queue overflow and post-after-shutdown rejected: PASS" "$CH" api ui loop demo
has api-m412-shutdown "queued shutdown stops event processing: PASS" "$CH" api ui loop demo

# M4.13 UI application lifecycle and runtime coordination
has m72-version "0.14.7-m14.7" "$CH" --version
chk api-m413-app-inspect 0 "$CH" api ui application inspect
has api-m413-lifecycle "CREATED -> RUNNING -> STOPPING -> STOPPED" "$CH" api ui application inspect
chk api-m413-app-demo 0 "$CH" api ui application demo
has api-m413-startup "runtime mount and initial frame scheduling: PASS" "$CH" api ui application demo
has api-m413-coordination "application owns runtime and event loop: PASS" "$CH" api ui application demo
has api-m413-updates "queued invalidations coalesce into one frame: PASS" "$CH" api ui application demo
has api-m413-shutdown "event loop shutdown and runtime unmount: PASS" "$CH" api ui application demo
has api-m413-safety "duplicate start, invalid dimensions and post-stop work rejected: PASS" "$CH" api ui application demo

# M4.14 UI integration and stability
chk api-m414-app-inspect 0 "$CH" api ui application inspect
has api-m414-integration-inspect "UiApplication coordinates UiRuntime, UiEventLoop and framebuffer" "$CH" api ui application inspect
has api-m414-resize-inspect "validated resize; schedules deterministic redraw" "$CH" api ui application inspect
chk api-m414-app-demo 0 "$CH" api ui application demo
has api-m414-integration "application, runtime, event loop and framebuffer: PASS" "$CH" api ui application demo
has api-m414-coalescing "repeated invalidations render one frame: PASS" "$CH" api ui application demo
has api-m414-clean-frame "redundant frame request skips rendering: PASS" "$CH" api ui application demo
has api-m414-resize "viewport resize schedules redraw at 160x64: PASS" "$CH" api ui application demo
has api-m414-safety "invalid dimensions and post-stop operations rejected: PASS" "$CH" api ui application demo
has api-m414-isolation "independent application lifecycle: PASS" "$CH" api ui application demo

# M4.15 final native UI acceptance and release checkpoint
chk api-m415-acceptance-inspect 0 "$CH" api ui acceptance inspect
has api-m415-coverage "framebuffer, rendering, components, styling, pointer and keyboard input" "$CH" api ui acceptance inspect
has api-m415-boundaries "no ArkTS/ArkUI execution, OS compositor, physical input or VNC transport" "$CH" api ui acceptance inspect
chk api-m415-acceptance-demo 0 "$CH" api ui acceptance demo
has api-m415-all-subsystems "Subsystems  : 9/9 passed" "$CH" api ui acceptance demo
has api-m415-final-result "M4 native UI final acceptance PASSED" "$CH" api ui acceptance demo
has api-m415-release-boundary "VNC integration remains M5" "$CH" api ui acceptance demo

# M5.1 VNC protocol and native framebuffer streaming foundation
chk m51-vnc-inspect 0 "$CH" vnc inspect
has m51-rfb-version "RFB 3.8" "$CH" vnc inspect
has m51-loopback "TCP IPv4 loopback by default" "$CH" vnc inspect
has m51-raw-encoding "Raw rectangles; incremental dirty-region updates" "$CH" vnc inspect
has m52-input-dispatch "Input          : keyboard and pointer dispatch to native UI" "$CH" vnc inspect
chk m51-vnc-demo 0 "$CH" vnc demo
has m51-server-init "ServerInit packet: PASS" "$CH" vnc demo
has m51-raw-update "full-frame RGB rectangle encoding: PASS" "$CH" vnc demo
has m51-invalid-frame "invalid framebuffer dimensions rejected: PASS" "$CH" vnc demo
chk m51-invalid-port 2 "$CH" vnc serve 0



# M6.1 namespaced static HAP inspection CLI. Legacy alias remains supported.
chk m61-hap-inspect-valid 0 "$CH" hap inspect ok.hap
has m61-hap-inspect-bundle "com.t.x" "$CH" hap inspect ok.hap
has m61-hap-inspect-static-only "Unsupported  : none detected" "$CH" hap inspect ok.hap
chk m61-hap-inspect-invalid 1 "$CH" hap inspect bad.hap
chk m61-hap-inspect-missing 1 "$CH" hap inspect missing.hap
chk m61-hap-inspect-legacy-alias 0 "$CH" inspect ok.hap
chk m61-hap-missing-subcommand 64 "$CH" hap
chk m61-hap-unknown-subcommand 64 "$CH" hap unknown ok.hap

# M14.9 real API-12 fixture: static Ability metadata plus full method-window validation.
if ! bash "$ROOT/tests/m14.9_ability_metadata_plan.sh" "$CH"; then
  fail=$((fail+1)); echo "FAIL m14.9-ability-metadata-plan"
else
  pass=$((pass+1)); echo "PASS m14.9-ability-metadata-plan"
fi
if ! bash "$ROOT/tests/m14.9_invocation_contract_audit.sh" "$CH"; then
  fail=$((fail+1)); echo "FAIL m14.9-invocation-contract-audit"
else
  pass=$((pass+1)); echo "PASS m14.9-invocation-contract-audit"
fi
if ! bash "$ROOT/tests/m14.9_ability_plan_name_preservation.sh" "$CH"; then
  fail=$((fail+1)); echo "FAIL m14.9-ability-plan-name-preservation"
else
  pass=$((pass+1)); echo "PASS m14.9-ability-plan-name-preservation"
fi

if ! bash "$ROOT/tests/m14.9_static_lifecycle_contract.sh" "$CH"; then
  fail=$((fail+1)); echo "FAIL m14.9-static-lifecycle-contract"
else
  pass=$((pass+1)); echo "PASS m14.9-static-lifecycle-contract"
fi

if ! bash "$ROOT/tests/m14.9_static_lifecycle_contract.sh" "$CH"; then
  fail=$((fail+1)); echo "FAIL m14.9-static-lifecycle-contract"
else
  pass=$((pass+1)); echo "PASS m14.9-static-lifecycle-contract"
fi

if ! bash "$ROOT/tests/m14.9_ark_export_api_contract.sh"; then
  fail=$((fail+1)); echo "FAIL m14.9-ark-export-api-contract"
else
  pass=$((pass+1)); echo "PASS m14.9-ark-export-api-contract"
fi

if bash "$ROOT/scripts/verify-pinned-ark-sources.sh"; then
  pass=$((pass+1)); echo "PASS m14.9-pinned-source-identity"
else
  rc=$?
  if [ "$rc" -eq 2 ]; then
    echo "SKIP m14.9-pinned-source-identity (source worktrees absent)"
  else
    fail=$((fail+1)); echo "FAIL m14.9-pinned-source-identity"
  fi
fi

if ! bash "$ROOT/tests/m14.9_ark_export_resolution_contract.sh"; then
  fail=$((fail+1)); echo "FAIL m14.9-ark-export-resolution-contract"
else
  pass=$((pass+1)); echo "PASS m14.9-ark-export-resolution-contract"
fi

if ! bash "$ROOT/tests/m14.9_increment_12_probe_contract.sh"; then
  fail=$((fail+1)); echo "FAIL m14.9-increment-12-runtime-probe-contract"
else
  pass=$((pass+1)); echo "PASS m14.9-increment-12-runtime-probe-contract"
fi
if ! bash "$ROOT/tests/m14.9_increment_13_invocation_adapter_contract.sh"; then
  fail=$((fail+1)); echo "FAIL m14.9-increment-13-invocation-adapter-contract"
else
  pass=$((pass+1)); echo "PASS m14.9-increment-13-invocation-adapter-contract"
fi
if ! bash "$ROOT/tests/m14.9_increment_14_lifecycle_surface_contract.sh"; then
  fail=$((fail+1)); echo "FAIL m14.9-increment-14-lifecycle-surface-contract"
else
  pass=$((pass+1)); echo "PASS m14.9-increment-14-lifecycle-surface-contract"
fi

if ! bash "$ROOT/tests/m14.9_increment_15_noarg_invocation_contract.sh"; then
  fail=$((fail+1)); echo "FAIL m14.9-increment-15-noarg-invocation-contract"
else
  pass=$((pass+1)); echo "PASS m14.9-increment-15-noarg-invocation-contract"
fi
if ! bash "$ROOT/tests/m14.9-persistent-ark-session-contract.sh"; then
  fail=$((fail+1)); echo "FAIL m14.9-persistent-ark-session-contract"
else
  pass=$((pass+1)); echo "PASS m14.9-persistent-ark-session-contract"
fi
if ! bash "$ROOT/tests/m14.12_release_boundary_contract.sh"; then
  fail=$((fail+1)); echo "FAIL m14.12-release-boundary-contract"
else
  pass=$((pass+1)); echo "PASS m14.12-release-boundary-contract"
fi

# Keep the test runner in a live directory before running post-suite contracts.
cd "$ROOT"
# M14.10 persistent HAP/Ark foreground session ownership.
"$ROOT/tests/m14.10-hap-ark-session-contract.sh"

# M14.11 Ark VM native callback bridge contract.
"$ROOT/tests/m14.11-native-bridge-contract.sh"

echo "passed=$pass failed=$fail"
rm -rf "$T"
[ "$fail" -eq 0 ]

# M14.12 HAP-to-VNC transport acceptance (not original ArkUI acceptance).
"$ROOT/tests/m14.12-vnc-hap-contract.sh"
python3 "$ROOT/tests/m14.12_vnc_hap_transport.py" "$CH" "$ROOT/Calc_Demo.hap"
"$CH" vnc calc-demo-test
