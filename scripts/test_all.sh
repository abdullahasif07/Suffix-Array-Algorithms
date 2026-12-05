#!/usr/bin/env bash
# Owner: Sakina
#
# Run all algorithms on small inputs (n <= 10^4), diff each output against
# naive, run sa_check on some large outputs, print PASS/FAIL.
#
# Usage (from anywhere, after `make`):
#   bash scripts/test_all.sh
set -eu

# Algorithms compared against naive (naive itself is the reference).
ALGOS="pd dc3 sais"

ROOT=$(cd "$(dirname "$0")/.." && pwd)
SA_RUN="$ROOT/build/sa_run"
SA_CHECK="$ROOT/build/sa_check"

if [ ! -x "$SA_RUN" ] || [ ! -x "$SA_CHECK" ]; then
    echo "FAIL: build/sa_run or build/sa_check not found, run 'make' first"
    exit 1
fi

# All test files live in a temporary folder that is deleted at the end.
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

fail() {
    echo "FAIL: $1"
    exit 1
}

# ---------------------------------------------------------------------------
# 1. Small inputs: every algorithm must give exactly the same output as naive.
# ---------------------------------------------------------------------------
mkdir "$TMP/small"
python3 - "$TMP/small" <<'PY'
import random
import sys
from pathlib import Path

out = Path(sys.argv[1])
rng = random.Random(600)

def fibonacci(n):
    a, b = b"a", b"ab"
    while len(b) < n:
        a, b = b, b + a
    return b[:n]

cases = {
    "empty": b"",
    "single": b"x",
    "cacao": b"cacao",
    "banana": b"banana",
    "mississippi": b"mississippi",
    "all_bytes": bytes(range(256)),
}
for alphabet in (2, 4, 26, 256):
    for n in (10, 100, 1000, 10000):
        cases[f"random_s{alphabet}_n{n}"] = bytes(rng.randrange(alphabet) for _ in range(n))
for n in (1000, 10000):
    cases[f"aaaa_n{n}"] = b"a" * n
    cases[f"periodic_n{n}"] = (b"abc" * n)[:n]
    cases[f"fib_n{n}"] = fibonacci(n)

for name, data in cases.items():
    (out / f"{name}.txt").write_bytes(data)
PY

count=0
for input in "$TMP"/small/*.txt; do
    name=$(basename "$input")
    "$SA_RUN" naive "$input" "$TMP/naive.sa" > /dev/null
    "$SA_CHECK" "$input" "$TMP/naive.sa" > /dev/null || fail "sa_check rejected naive on $name"
    for algo in $ALGOS; do
        "$SA_RUN" "$algo" "$input" "$TMP/$algo.sa" > /dev/null
        cmp -s "$TMP/naive.sa" "$TMP/$algo.sa" || fail "$algo differs from naive on $name"
    done
    count=$((count + 1))
done
echo "PASS: $ALGOS match naive on $count small inputs (n <= 10^4)"

# ---------------------------------------------------------------------------
# 2. Large inputs: naive is too slow here, so sa_check verifies each output.
#    Also uses the real English/DNA files if generate_inputs.py has made them.
# ---------------------------------------------------------------------------
mkdir "$TMP/large"
python3 - "$TMP/large" <<'PY'
import random
import sys
from pathlib import Path

out = Path(sys.argv[1])
rng = random.Random(601)

def fibonacci(n):
    a, b = b"a", b"ab"
    while len(b) < n:
        a, b = b, b + a
    return b[:n]

for n in (100000, 1000000):
    (out / f"random_s4_n{n}.txt").write_bytes(bytes(rng.randrange(4) for _ in range(n)))
    (out / f"aaaa_n{n}.txt").write_bytes(b"a" * n)
    (out / f"fib_n{n}.txt").write_bytes(fibonacci(n))
PY

for real in english_1MB.txt dna_1MB.txt; do
    if [ -f "$ROOT/data/$real" ]; then
        cp "$ROOT/data/$real" "$TMP/large/"
    fi
done

count=0
for input in "$TMP"/large/*.txt; do
    name=$(basename "$input")
    for algo in $ALGOS; do
        "$SA_RUN" "$algo" "$input" "$TMP/$algo.sa" > /dev/null
        "$SA_CHECK" "$input" "$TMP/$algo.sa" > /dev/null || fail "sa_check rejected $algo on $name"
    done
    count=$((count + 1))
done
echo "PASS: sa_check accepts $ALGOS on $count large inputs (n up to 10^6)"

# ---------------------------------------------------------------------------
# 3. The checker itself must reject a wrong suffix array.
#    For "aaab" the correct order is 0 1 2 3; here 3 and 2 are swapped.
# ---------------------------------------------------------------------------
printf 'aaab' > "$TMP/bad_order.txt"
printf '0\n1\n3\n2\n' > "$TMP/bad_order.sa"
if "$SA_CHECK" "$TMP/bad_order.txt" "$TMP/bad_order.sa" > /dev/null 2>&1; then
    fail "sa_check accepted an incorrectly ordered suffix array"
fi
echo "PASS: sa_check rejects a wrong suffix array"

echo "ALL TESTS PASSED"
