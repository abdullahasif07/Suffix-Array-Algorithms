# Suffix Array Construction — CP600 Course Project

Authors: Muhammad Abdullah, Sakina Salim Sayed
Course: CP600 Practical Algorithm Design
Approach: implementation + experimental evaluation
Deadline: final report, code AND presentation all due **Dec 8, 2026**

## Project goal
Implement and experimentally compare 4 suffix array construction algorithms:

| Algorithm | Complexity | Owner |
|---|---|---|
| Naive (sort all suffixes) | O(n² log n) | Abdullah |
| Prefix Doubling (Manber & Myers) | O(n log n) | Abdullah |
| SA-IS (Nong, Zhang & Chan) | O(n) | Abdullah |
| DC3 / Skew (Kärkkäinen & Sanders) | O(n) | Sakina |

Research questions:
- RQ1: How does construction time scale with n, and does it match the theoretical complexity?
- RQ2: Does text type or alphabet size affect performance?
- RQ3: How do the algorithms compare in time and memory, and where are the crossover points?

## Conventions (follow these everywhere)
- C++17, `g++ -O2`. Keep syntax simple: `#include <bits/stdc++.h>`, `using namespace std;`, plain `int` and `vector<int>`.
  (On macOS/clang, use standard headers instead of bits/stdc++.h.)
- Input text files are ordinary files read exactly as-is (binary mode, every character kept).
  Each character becomes `(unsigned char)c + 1`, so values are 1–256 and 0 is free for a sentinel.
- Every algorithm has the signature `vector<int> sa_xxx(const vector<int>& text)`.
  Input has NO sentinel; each algorithm adds its own internally if needed.
  Output: suffix array of length n, 0-indexed, no sentinel entry. Example: "cacao" -> 1 3 0 2 4.
- Suffix array output files are plain text, one index per line.
- Input names: `<type>_s<alphabet>_n<size>.txt` (e.g. `random_s4_n1000000.txt`, `fib_n1000000.txt`, `english_10MB.txt`).
  Output names: `out/<input name>.<algo>.txt`.
- Results CSV columns: `algorithm,input,n,time_ms,peak_extra_mb`.
- Algorithm names on the command line: `naive`, `pd`, `dc3`, `sais`.

## Folder structure and ownership
```
include/sa.h, include/io.h        shared declarations (Abdullah)
src/io.cpp                        read_text, write_sa, read_sa (Abdullah)
src/naive.cpp                     sa_naive (Abdullah)
src/prefix_doubling.cpp           sa_prefix_doubling (Abdullah)
src/sais.cpp                      sa_sais (Abdullah)
src/dc3.cpp                       sa_dc3 (Sakina)
tools/run.cpp  -> build/sa_run    run one algorithm, time it, measure memory, print CSV line (Abdullah)
tools/check.cpp -> build/sa_check verify a suffix array: permutation + adjacent suffixes in order (Sakina)
scripts/generate_inputs.py        create all test inputs in data/ (Sakina)
scripts/test_all.sh               run all algos on small inputs, diff against naive (Sakina)
scripts/benchmark.py              5 runs per input x algo, median, write results/results.csv (Abdullah)
scripts/plot.py                   graphs from results.csv into plots/ (Sakina)
data/ out/ build/                 not committed (.gitignore)
results/ plots/ report/           committed
notes.md                          log of surprising experimental results (both)
AI_USAGE.md                       log of AI assistance for the GenAI citation policy (both)
```

## Commands
```
make                                  # build sa_run and sa_check
./build/sa_run <naive|pd|dc3|sais> <input> [output]
./build/sa_check <input> <sa_file>
python3 scripts/generate_inputs.py
bash scripts/test_all.sh
python3 scripts/benchmark.py
python3 scripts/plot.py
```

## Measurement rules
- Time only the algorithm call (`chrono::steady_clock`), not file reading/writing.
- Memory: peak RSS via `getrusage` minus RSS after loading the input. `ru_maxrss` is KB on Linux, bytes on macOS.
- Each benchmark run is a separate process; report the median of 5 runs.
- Naive only up to n = 10^5. Sizes range 10^3 to 10^7.
- Decided Dec 7: Naive is NOT run on larger inputs. The report and slides instead give estimated
  times for n = 10^6 (fib ~6 min, aaaa ~10 min, periodic ~1 h per run), extrapolated from
  measurements at 3×10^4 and 10^5 (time grows ~n²). Always label these as estimates, not
  measurements. Full reasoning and numbers: notes.md, section "Naive: why we stop at n = 100,000".

## Experiments
1. Scaling: random text, alphabet size 4, n = 10^3..10^7 (RQ1)
2. Alphabet: n = 10^6, alphabet size 2, 4, 26, 256 (RQ2)
3. Text type: n = 10^6, random, aaaa, periodic, Fibonacci, English, DNA (RQ2)
4. Memory per algorithm and n (RQ3)
5. Crossover points from experiment 1 data (RQ3)
Plots: log-log time vs n, time/n vs n, alphabet bar chart, text-type bar chart, memory vs n.

## Schedule
- Dec 2: shared setup pushed; naive, run.cpp, prefix doubling (A). Inputs, checker, test script, start DC3 (S).
- Dec 3: SA-IS, tests, benchmark script (A). Finish DC3, large inputs, plot script (S).
- Dec 4: run experiments. Dec 5: plots. Dec 6: analyse together. Dec 7: report + slides. Dec 8: submit + present.

## Rules for Claude
- Keep code simple and readable; both students must be able to explain every line in the presentation.
- Explain changes in simple English, connecting to the C++ concepts involved.
- Don't change the shared interface (sa.h, io.h, file formats, CSV columns) without saying so clearly,
  because both students' code depends on it.
- Don't touch files owned by the other student unless asked.
- After writing or changing code, run `make` and `bash scripts/test_all.sh` (once they exist) to check it.
- The course requires citing AI use: whenever you write or substantially change code, analysis or text,
  append a dated line to AI_USAGE.md saying what was AI-assisted and in which file.
