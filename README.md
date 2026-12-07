# Suffix Array Construction: An Experimental Comparison

## Project

A comparison of four suffix array construction algorithms implemented in C++17:

- **Naive**: sort suffixes with direct string comparison
- **Prefix Doubling**: rank by pairs of ranks, doubling the prefix length each round
- **DC3** (skew algorithm)
- **SA-IS** (induced sorting)

For a step-by-step explanation of how to run everything and why, see [GUIDE.md](GUIDE.md).

We measure running time and peak memory on random, repetitive and real-world texts of different sizes and alphabet sizes.

## Authors

- Muhammad Abdullah
- Sakina Salim Sayed

## Build

```bash
make
```

This builds `build/sa_run` (runs one algorithm) and `build/sa_check` (checks a suffix array). Use `make clean` to remove `build/` and `out/`.

### Run from VS Code without typing commands

Open this folder in VS Code, then choose **Terminal → Run Task...** and select:

- **Build project** to compile everything.
- **Run DC3 on cacao** to create the suffix array for the included example.
- **Check DC3 result** to run DC3 and verify its output.
- **Run correctness checks** to test Prefix Doubling, DC3 and SA-IS against Naive and the checker.
- **Run planned benchmarks (4 algorithms)** to collect the selected experiment results.
- **Make plots from results** after the benchmark CSV has data.

Task output appears inside VS Code. The existing “build active file” task is kept, but use “Build project” for the complete program because it needs all algorithm and I/O files linked together.

Usage:

```bash
./build/sa_run <naive|pd|dc3|sais> <input> [output]
./build/sa_check <input> <sa_file>
```

## Generate inputs

```bash
python3 scripts/generate_inputs.py
```

This one command creates every input in `data/`:

1. **Synthetic texts**: random strings with alphabet sizes 2, 4, 26 and 256, and repetitive
   strings (`aaaa…`, periodic `abcabc…`, Fibonacci), sizes 10^3 to 10^7.
2. **Real texts** from the [Pizza&Chili corpus](https://pizzachili.dcc.uchile.cl/texts.html):
   - The script downloads the 50MB English and DNA files into `data/raw/` **only if they are not
     already there**, so later runs are fast and work offline.
   - It keeps the first 1MB and 10MB of English text. For DNA, it keeps the first 1MB and 10MB
     A/C/G/T symbols after removing line breaks and other non-base bytes.
   - The resulting files are `english_1MB.txt`, `english_10MB.txt`, `dna_1MB.txt`, and
     `dna_10MB.txt`.

Source files (about 20 MB and 14 MB compressed):

- English: https://pizzachili.dcc.uchile.cl/texts/nlang/english.50MB.gz
- DNA: https://pizzachili.dcc.uchile.cl/texts/dna/dna.50MB.gz

If the download fails (no internet, site down), the script prints a message and still creates the
synthetic inputs. To fix it, download the two `.gz` files from the links above, put them in
`data/raw/`, and run the script again.

`data/` is not tracked by git, so each person runs this script on their own machine.
`benchmark.py` only uses the `.txt` files directly inside `data/`, never the originals in `data/raw/`.

## Run tests

```bash
bash scripts/test_all.sh
```

Runs three groups of checks (about 3 seconds) and stops at the first failure:

1. **Small inputs (n ≤ 10^4):** edge cases, random texts with alphabet sizes 2/4/26/256, and
   `aaaa`, periodic and Fibonacci texts. Every algorithm's output must be identical to naive's.
2. **Large inputs (10^5 and 10^6):** random, `aaaa` and Fibonacci texts, plus `english_1MB.txt`
   and `dna_1MB.txt` if they exist in `data/`. Naive is too slow here, so `sa_check` verifies
   each output instead.
3. **Checker test:** `sa_check` must reject a deliberately wrong suffix array.

The test inputs are created in a temporary folder and deleted afterwards. The algorithms tested
are set by `ALGOS` at the top of the script.

## Benchmark

```bash
python3 scripts/benchmark.py
```

By default this runs the planned scaling, alphabet-size, and text-type inputs for Naive, Prefix Doubling, DC3 and SA-IS. Naive is limited to random alphabet-4 scaling inputs up to 100,000 symbols. Use `--experiment scaling`, `--experiment alphabet`, or `--experiment text-type` to run one group. It writes `results/results.csv` (median of 5 runs per input and algorithm).

## Plot

```bash
python3 scripts/plot.py
```

Saves plots to `plots/`.

## Machine specs

The results in `results/` and `plots/` were produced on:

- CPU: Apple M3 (8 cores)
- RAM: 16 GB
- OS: macOS 26.5.1, arm64
- Compiler: Apple clang 21.0.0 (`g++` command supplied by Command Line Tools)
- C++ flags: `-O2 -std=c++17`
- Python: 3.14.7, matplotlib 3.11.2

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
