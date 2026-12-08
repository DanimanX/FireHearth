#!/usr/bin/env bash
# Optional Ghidra smoke test: import a synthetic SH-2 program into a
# throwaway project, export symbols and check the SH-2 language, the Saturn
# memory blocks and the entry function are all in place.
#
# Requires pyghidra + Ghidra (see docs/TOOLCHAIN.md). Not part of `make test`
# because it starts a JVM: run `make test-ghidra` explicitly.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

cd "$ROOT"
python3 - "$TMP" <<'EOF'
import os
import sys
sys.path.insert(0, "tests")
import fixture
prog = fixture.SH2_PROGRAM
prog += bytes(0x100 - len(prog))
with open(os.path.join(sys.argv[1], "1ST_READ.BIN"), "wb") as f:
    f.write(prog)
EOF

echo "== smoke: import synthetic SH-2 program =="
FIREHEARTH_BIN="$TMP/1ST_READ.BIN" \
FIREHEARTH_PROJ="$TMP/proj" \
FIREHEARTH_SYMBOLS="$TMP/symbols.txt" \
  "$ROOT/tools/ghidra/bootstrap.sh" 2>&1 | tee "$TMP/boot.log"

fail=0
expect() {  # description, pattern, file
  if grep -q -- "$2" "$3"; then
    echo "ok   : $1"
  else
    echo "FAIL : $1 (pattern '$2' not in $3)"
    fail=1
  fi
}

expect "SH-2 language selected"        "SuperH:BE:32:SH-2"     "$TMP/boot.log"
expect "entry function created"        "entry function: _start" "$TMP/boot.log"
expect "Saturn memory blocks created"  "saturn blocks: 13 created" "$TMP/boot.log"
expect "_start exported"               "_start"                "$TMP/symbols.txt"

echo
if [[ "$fail" == "0" ]]; then
  echo "ghidra smoke: OK"
else
  echo "ghidra smoke: FAILED"
fi
exit "$fail"
