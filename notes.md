# Experiment observations

We log surprising or unexpected benchmark results here, with the date, input and command, so they can be explained in the report.

## Final benchmark results (Dec 7, 2026, all four algorithms)

**Setup:** `make experiments` on Abdullah's MacBook (Apple M3, 16 GB RAM, macOS 26.5.1,
Apple clang 21.0.0 with `-O2 -std=c++17`, Python 3.14.7). 13 inputs, 42 input/algorithm pairs,
each value is the median of 5 separate runs. `test_all.sh` passed before benchmarking.
Full data: `results/results.csv`. Graphs: `plots/`. This replaces an earlier three-algorithm run
on Sakina's M1 (still in git history); the trends are the same, the M3 numbers are lower.

### RQ1: scaling (random text, alphabet 4)

| n | Naive | Prefix Doubling | DC3 | SA-IS |
|---|---|---|---|---|
| 1,000 | 0.071 ms | **0.025 ms** | 0.034 ms | 0.039 ms |
| 10,000 | 0.987 ms | **0.233 ms** | 0.331 ms | 0.345 ms |
| 100,000 | 12.326 ms | 3.471 ms | 3.593 ms | **3.118 ms** |
| 1,000,000 | not run | 48.183 ms | 38.269 ms | **30.959 ms** |
| 10,000,000 | not run | 1,505.814 ms | 910.197 ms | **488.537 ms** |

Time per character (nanoseconds = time_ms × 10^6 / n):

| n | Naive | Prefix Doubling | DC3 | SA-IS |
|---|---|---|---|---|
| 10,000 | 98.7 | 23.3 | 33.1 | 34.5 |
| 100,000 | 123.3 | 34.7 | 35.9 | 31.2 |
| 1,000,000 | — | 48.2 | 38.3 | 31.0 |
| 10,000,000 | — | 150.6 | 91.0 | 48.9 |

- **SA-IS is the fastest from n = 100,000 upwards.** At 10,000,000 it is 1.9× faster than DC3
  and 3.1× faster than Prefix Doubling.
- **SA-IS behaves most like linear time:** its time per character stays at about 31 ns from
  100,000 to 1,000,000 (10× more input, 9.9× more time).
- **Prefix Doubling's time per character keeps rising** (23 → 35 → 48 ns up to 1,000,000), as
  expected for O(n log n).
- **Everything slows down per character at 10,000,000** (×31 for PD, ×24 for DC3, ×16 for SA-IS
  for 10× more input). Theory predicts ×10 for DC3/SA-IS. The likely reason is the memory
  system: the arrays (about 200–245 MB) no longer fit in the CPU caches, so many accesses wait
  for main memory. SA-IS suffers least.
- **Naive** is 3.5–4× slower than the others at 100,000. On random text its growth (×12.5 for 10×
  input) is close to n log n, because random suffixes differ after a few characters. See the
  section below for repetitive text.
- At 1,000 and 10,000 all times are under half a millisecond; differences there are tiny.

### RQ3: crossover points (from the scaling data)

- **Prefix Doubling is fastest at small sizes** (1,000 and 10,000).
- **SA-IS overtakes Prefix Doubling and DC3 between 10,000 and 100,000.**
- **DC3 overtakes Prefix Doubling between 100,000 and 1,000,000** (3.471 vs 3.593 ms at 100,000;
  38.3 vs 48.2 ms at 1,000,000).
- The exact crossover sizes were not measured; only these brackets.

### RQ2: alphabet size (random text, n = 1,000,000)

| Alphabet | Prefix Doubling | DC3 | SA-IS |
|---|---|---|---|
| 2 | 57.264 ms | 43.642 ms | **32.549 ms** |
| 4 | 48.183 ms | 38.269 ms | **30.959 ms** |
| 26 | 43.187 ms | 29.830 ms | **29.037 ms** |
| 256 | 30.207 ms | 33.089 ms | **29.433 ms** |

- **Prefix Doubling is the most sensitive:** 47% faster at alphabet 256 than at alphabet 2. With
  more different characters, suffixes become distinct after fewer doubling rounds.
- **SA-IS is almost unaffected** (29–33 ms, about 10% range).
- **DC3** gets faster up to alphabet 26, then slightly slower at 256.
- **At alphabet 256, Prefix Doubling beats DC3** (30.2 vs 33.1 ms) and nearly ties SA-IS.
- **With large alphabets the three are close:** SA-IS's lead is under 3% at alphabet 26 (over DC3)
  and at 256 (over Prefix Doubling), compared with 19–25% at alphabets 2 and 4.

### RQ2: text type (n = 1,000,000)

| Text | Prefix Doubling | DC3 | SA-IS |
|---|---|---|---|
| random, alphabet 4 | 48.183 ms | 38.269 ms | **30.959 ms** |
| `aaaa…` | 164.475 ms | 35.457 ms | **9.571 ms** |
| `abcabc…` (periodic) | 161.615 ms | 34.413 ms | **11.488 ms** |
| Fibonacci | 200.529 ms | 37.950 ms | **20.024 ms** |
| English | 80.308 ms | 48.771 ms | **25.928 ms** |
| DNA | 98.365 ms | 50.129 ms | **31.214 ms** |

- **SA-IS is the fastest on every text type.**
- **Prefix Doubling is 3.4–4.2× slower on repetitive texts than on random text.** Long repeated
  parts mean suffixes stay tied for many rounds, so it needs about log2(n) ≈ 20 rounds instead of
  a few. On `aaaa`, SA-IS is 17× faster than Prefix Doubling.
- **DC3 is the most stable:** 34–50 ms on every text. It is slightly *faster* on repetitive texts
  and slowest on real English/DNA.
- **SA-IS gets faster on repetitive text** (9.6 ms on `aaaa`, a third of its random-text time).
  `aaaa` has almost no LMS positions, so there is very little to sort recursively.
- **Real DNA vs random alphabet-4 text** (same alphabet): Prefix Doubling is 2× slower on real
  DNA and DC3 1.3× slower, but SA-IS takes the same time. Real DNA contains repeats that random
  text doesn't.

### RQ3: memory (extra peak memory)

| | Naive | Prefix Doubling | DC3 | SA-IS |
|---|---|---|---|---|
| random, n = 100,000 | **0.391 MB** | 2.344 MB | 2.281 MB | 2.391 MB |
| n = 1,000,000 (all texts) | not run | 23.062 MB (always) | 23.5–27.6 MB | **11.7–25.2 MB** |
| random, n = 10,000,000 | not run | 229.031 MB | 244.906 MB | **198.062 MB** |
| bytes per character at 10^7 | — | 24.0 | 25.7 | **20.8** |

(MB here means 1024 × 1024 bytes.)

- **Naive uses the least memory by far:** about 4 bytes per character, which is just the output
  array, because it sorts in place.
- **Prefix Doubling always uses the same amount** (23.062 MB at 1,000,000 on every text): its
  arrays (ranks, second keys, new ranks, the suffix array and a counting-sort copy) have fixed
  sizes.
- **DC3 uses the most** at 10,000,000; its recursion keeps extra arrays alive.
- **SA-IS uses the least of the fast algorithms and depends on the text:** only 11.7 MB on
  `aaaa` (small recursion), up to 25.2 MB on alphabet 256.

### Limitations

One machine, one generated input per condition, medians only (run-to-run variation not saved).
Times under 1 ms are close to measurement noise. The numbers describe these implementations;
other implementations can rank differently.

## Naive: why we stop at n = 100,000, and how long larger inputs would take (Dec 7, 2026)

**Decision:** Naive is benchmarked only on random alphabet-4 text up to n = 100,000. We do not run
it on the 1,000,000-character inputs. Instead, the report and slides give an **estimated** time,
with the reasoning below.

**How we estimated it**

1. We timed single Naive runs with `./build/sa_run naive <input>` on Abdullah's MacBook
   (Apple M3, 16 GB RAM, macOS 26.5.1, `g++ -O2`). Inputs were generated in the same style as
   `generate_inputs.py`. These are one-off measurements, not 5-run medians.
2. We measured two sizes (30,000 and 100,000) for each repetitive text to see how fast the time
   grows:

   | Input | n = 30,000 | n = 100,000 | Growth for 3.3× longer input |
   |---|---|---|---|
   | `aaaa` | 0.46 s | 5.2 s | ×11.2 |
   | `fib` | 0.29 s | 3.2 s | ×11.2 |
   | `periodic` | 2.5 s | 32.3 s | ×12.7 |

   3.3² ≈ 11, so the time grows like **n²** (a little more, from the log n of sorting). This matches
   the theory: Naive makes about n log n comparisons, and on repetitive text each comparison reads
   up to n characters before the suffixes differ, giving O(n² log n).
3. Going from 100,000 to 1,000,000 is 10× longer, so we expect about 10² = 100× slower, plus the
   extra log factor: **about 115×**.

**Estimated Naive time per run at n = 1,000,000**

| Input | Measured at 100,000 | Estimate for one run (× ~115) | 5 runs (benchmark) |
|---|---|---|---|
| `fib_n1000000` | 3.2 s | **~6 minutes** | ~30 minutes |
| `aaaa_n1000000` | 5.2 s | **~10 minutes** | ~50 minutes |
| `periodic_n1000000` | 32.3 s | **~1 hour** | ~5 hours |

By contrast, on **random** text Naive is fast even at large sizes (measured, one run each):
0.16 s at n = 1,000,000 (alphabet 4), 2.4 s at n = 10,000,000, and 0.09–0.23 s at
n = 1,000,000 for alphabets 2/26/256. Random suffixes usually differ within a few characters,
so each comparison is short. English and DNA at 1 MB were not measured (expected: seconds).

Running Naive on all 13 benchmark inputs (5 runs each) would take an estimated **6–7 hours**,
almost all of it on the three repetitive texts. `benchmark.py` also stops any run after
10 minutes, so `periodic` (and possibly `aaaa`) would be cut off without a result.

**Surprise worth explaining:** `periodic` (`abcabc…`) was about **6× slower than `aaaa`** for
Naive at n = 100,000 (32 s vs 5 s), even though `aaaa` looks like the most repetitive text.

**Points for the report / slides**

- Naive's time depends heavily on the text, not just on n: seconds on random text, but an
  estimated hour on `periodic` at the same length (RQ2).
- The ×11 growth for a 3.3× longer input is direct evidence of quadratic behaviour (RQ1).
- Say clearly that the 1,000,000-character Naive figures are **estimates extrapolated from
  measurements at 30,000 and 100,000**, not measured results.
