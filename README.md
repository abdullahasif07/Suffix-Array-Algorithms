# Suffix Array Construction: An Experimental Comparison

## Project

A comparison of four suffix array construction algorithms implemented in C++17:

- **Naive**: sort suffixes with direct string comparison
- **Prefix Doubling**: rank by pairs of ranks, doubling the prefix length each round
- **DC3** (skew algorithm)
- **SA-IS** (induced sorting)

We measure running time and peak memory on random, repetitive and real-world texts of different sizes and alphabet sizes.

## Authors

- Muhammad Abdullah
- Sakina Salim Sayed

## Build

```bash
make
```

This builds `build/sa_run` (runs one algorithm) and `build/sa_check` (checks a suffix array). Use `make clean` to remove `build/` and `out/`.

Usage:

```bash
./build/sa_run <naive|pd|dc3|sais> <input> [output]
./build/sa_check <input> <sa_file>
```

## Generate inputs

```bash
python3 scripts/generate_inputs.py
```

Writes test inputs to `data/` (random, repetitive, and trimmed Pizza&Chili English/DNA texts).

## Run tests

```bash
bash scripts/test_all.sh
```

## Benchmark

```bash
python3 scripts/benchmark.py
```

Writes `results/results.csv` (median of 5 runs per input and algorithm).

## Plot

```bash
python3 scripts/plot.py
```

Saves plots to `plots/`.

## Machine specs

_TODO: fill in before benchmarking._

- CPU:
- RAM:
- OS:
- Compiler (`g++ --version`):
- Python version:

## Folder structure

```
include/   shared headers (sa.h, io.h)
src/       algorithm implementations and file I/O
tools/     command-line programs (run.cpp, check.cpp)
scripts/   input generation, testing, benchmarking, plotting
data/      generated input texts (not tracked by git)
out/       suffix array outputs (not tracked by git)
build/     compiled programs (not tracked by git)
results/   benchmark CSV files
plots/     generated figures
report/    final report
notes.md   experiment observations
```
