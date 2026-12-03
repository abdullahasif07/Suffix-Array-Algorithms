#!/bin/sh
# Owner: Sakina
# Small correctness/integration checks for the implemented algorithms.
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

python3 - "$TMP" <<'PY'
from pathlib import Path
import random
import sys

out = Path(sys.argv[1])
cases = {
    "empty": b"",
    "single": b"x",
    "cacao": b"cacao",
    "banana": b"banana",
    "same": b"a" * 128,
    "periodic": (b"abc" * 43)[:127],
}
rng = random.Random(600)
for size in (17, 64, 129, 257):
    cases[f"random_{size}"] = bytes(rng.randrange(4) for _ in range(size))
for name, data in cases.items():
    (out / f"{name}.txt").write_bytes(data)
PY

for input in "$TMP"/*.txt; do
    "$ROOT/build/sa_run" naive "$input" "$TMP/reference.sa" >/dev/null
    "$ROOT/build/sa_check" "$input" "$TMP/reference.sa" >/dev/null
    for algorithm in pd dc3; do
        "$ROOT/build/sa_run" "$algorithm" "$input" "$TMP/current.sa" >/dev/null
        "$ROOT/build/sa_check" "$input" "$TMP/current.sa" >/dev/null
        if ! cmp -s "$TMP/reference.sa" "$TMP/current.sa"; then
            echo "FAIL: $algorithm differs from naive on $(basename "$input")" >&2
            exit 1
        fi
    done
done

# Regression check: a bad order that an LCP-reuse checker can miss.
printf 'aaab' > "$TMP/bad_order.txt"
printf '0\n1\n3\n2\n' > "$TMP/bad_order.sa"
if "$ROOT/build/sa_check" "$TMP/bad_order.txt" "$TMP/bad_order.sa" >/dev/null 2>&1; then
    echo "FAIL: checker accepted an incorrectly ordered suffix array" >&2
    exit 1
fi

echo "PASS: naive, prefix doubling, and DC3 agree on 10 small inputs."
