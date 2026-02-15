#!/usr/bin/env bash
set -u

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
GDBASIC_BIN="$ROOT_DIR/target/debug/gdbasic"

if [[ ! -x "$GDBASIC_BIN" ]]; then
  echo "Missing gdbasic binary at $GDBASIC_BIN"
  echo "Build it first with: cargo build"
  exit 1
fi

fails=0

while IFS= read -r bas; do
  bin="/tmp/$(basename "${bas%.BAS}")_gdbasic"

  echo "==> $bas"

  if ! "$GDBASIC_BIN" compile "$bas" -o "$bin" >/dev/null; then
    echo "COMPILE_FAIL $bas"
    fails=$((fails + 1))
  fi
done < <(find "$ROOT_DIR/examples" -type f -name '*.BAS' | sort)

echo "TOTAL_FAILS=$fails"

if [[ $fails -ne 0 ]]; then
  exit 1
fi
