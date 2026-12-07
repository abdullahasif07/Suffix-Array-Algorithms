I added the shortcuts to the [Makefile](Makefile) and to the guide. I haven't committed them yet.

## Makefile shortcuts

| Command | What it runs | Builds first? |
|---|---|---|
| `make` | compiles `build/sa_run` and `build/sa_check` | — |
| `make inputs` | `python3 scripts/generate_inputs.py` | no |
| `make test` | `bash scripts/test_all.sh` | yes |
| `make benchmark` | `python3 scripts/benchmark.py` | yes |
| `make plots` | `python3 scripts/plot.py` | no |
| **`make experiments`** | **all 5 steps in order** | yes |
| `make clean` | deletes `build/` and `out/` | — |

The only command you actually need is **`make experiments`**, after installing matplotlib once. If the tests fail it stops right there, so wrong results can never reach the benchmark. The individual shortcuts are for redoing just one step, for example `make plots` after a change to the graphs.

I checked every shortcut with `make -n`, which prints what would run without running it. All of them call the right scripts in the right order.

## Flowchart

```
                    python3 -m pip install matplotlib      (once only)
                                    │
                                    ▼
┌────────────────────────────────────────────────────────────────────────┐
│ STEP 1  make                                                           │
│ Uses:   Makefile                                                       │
│ Reads:  src/naive.cpp, prefix_doubling.cpp, dc3.cpp, sais.cpp,         │
│         src/io.cpp, tools/run.cpp, tools/check.cpp, include/*.h        │
│ Makes:  build/sa_run    (runs one algorithm, times it, measures memory)│
│         build/sa_check  (says if a suffix array is correct)            │
│ Time:   a few seconds                                                  │
└────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌────────────────────────────────────────────────────────────────────────┐
│ STEP 2  make inputs        →  scripts/generate_inputs.py               │
│ Does:   creates 39 input texts                                         │
│         • random, alphabet sizes 2/4/26/256    (20 files)              │
│         • aaaa, abcabc, Fibonacci              (15 files)              │
│           all at sizes 10^3, 10^4, 10^5, 10^6, 10^7                    │
│         • downloads English + DNA, trims to 1MB and 10MB  (4 files)    │
│ Makes:  data/*.txt  and  data/raw/*.gz          (~135 MB)              │
│ Time:   a few minutes the first time                                   │
└────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌────────────────────────────────────────────────────────────────────────┐
│ STEP 3  make test          →  scripts/test_all.sh                      │
│ Does:   checks pd, dc3, sais give correct answers                      │
│         • 28 small inputs (n ≤ 10^4): output must equal naive's        │
│         • 6–8 large inputs (10^5, 10^6): checked by build/sa_check     │
│         • checker must reject a deliberately wrong answer              │
│ Makes:  nothing (temporary folder, deleted afterwards)                 │
│ Time:   a few seconds                                                  │
└────────────────────────────────────────────────────────────────────────┘
                         │                         │
                    ALL PASSED                   FAIL
                         │                         │
                         │                         ▼
                         │            STOP: fix the named algorithm
                         ▼
┌────────────────────────────────────────────────────────────────────────┐
│ STEP 4  make benchmark     →  scripts/benchmark.py                     │
│ Does:   times naive, pd, dc3, sais on 13 planned inputs                │
│         • each run = a fresh build/sa_run process                      │
│         • 5 runs per input/algorithm, keeps the median                 │
│         • naive only on the 3 small random inputs (≤ 10^5)             │
│         • 42 input/algorithm pairs × 5 = 210 runs                      │
│ Makes:  results/results.csv   (42 rows, OVERWRITES the old file)       │
│ Time:   a few minutes                                                  │
└────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌────────────────────────────────────────────────────────────────────────┐
│ STEP 5  make plots         →  scripts/plot.py                          │
│ Reads:  results/results.csv                                            │
│ Makes:  plots/ (10 graphs, OVERWRITES old ones)                        │
│         • runtime_scaling.png, time_per_symbol.png   → RQ1             │
│         • alphabet_size.png, text_type.png           → RQ2             │
│         • memory_<text type>.png  (6 graphs)         → RQ3             │
│ Time:   a few seconds                                                  │
└────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
              You by hand: write surprises in notes.md, update
              README "Machine specs" to your Mac, use plots in report/
```

Steps 1–5 together are exactly what `make experiments` runs.

