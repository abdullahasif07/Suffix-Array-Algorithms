# Project Guide: What We Run, In What Order, and Why

This guide explains the whole project in plain English: what each file does, which commands to run
in which order, what each command touches, how many inputs and runs are involved, and how it all
connects to our three research questions.

---

## 1. The project in one paragraph

A **suffix array** is a list of all the starting positions of a text's suffixes, sorted
alphabetically. For example, the suffixes of `cacao` are `cacao`, `acao`, `cao`, `ao`, `o`. Sorted
alphabetically they are `acao` (starts at 1), `ao` (3), `cacao` (0), `cao` (2), `o` (4), so the
suffix array is `1 3 0 2 4`. Suffix arrays are used for fast text search, DNA analysis and
compression. There are many ways to build one. We implemented **four** of them and measured how
fast they are and how much memory they use on different kinds of text.

## 2. Our research questions

| | Question | What we look at |
|---|---|---|
| **RQ1** | How does construction time grow as the text gets longer, and does it match the theory? | Time for n = 1,000 up to 10,000,000 |
| **RQ2** | Does the kind of text (random, repetitive, English, DNA) or the alphabet size change the speed? | Time at n = 1,000,000 on different texts |
| **RQ3** | How do the algorithms compare in time and memory, and at what size does one overtake another (the "crossover point")? | Time and memory side by side |

## 3. The four algorithms

All four take the same input and must give exactly the same answer. They differ in how they get
there.

| Algorithm | Command name | File | Owner | Theory (time) | The idea in one sentence |
|---|---|---|---|---|---|
| Naive | `naive` | `src/naive.cpp` | Abdullah | O(n² log n) worst case | Put all start positions in a list and sort it, comparing two suffixes letter by letter. |
| Prefix Doubling | `pd` | `src/prefix_doubling.cpp` | Abdullah | O(n log n) | Sort suffixes by their first 1 letter, then 2, then 4, 8, …, reusing the previous round's ranks each time. |
| DC3 (Skew) | `dc3` | `src/dc3.cpp` | Sakina | O(n) | Sort the suffixes at positions not divisible by 3 first (recursively), use them to sort the rest, then merge. |
| SA-IS | `sais` | `src/sais.cpp` | Abdullah | O(n) | Find a few special "LMS" suffixes, sort only those (recursively), then two quick scans place every other suffix. |

**What we expect from the theory (useful for RQ1 and RQ2):**

- **Naive** is fine on random text, because two random suffixes usually differ within a few
  letters. On repetitive text such as `aaaa…`, every comparison has to read a long way, so it gets
  very slow. This is why naive is only run up to n = 100,000.
- **Prefix Doubling** needs more rounds when the text has long repeated parts. Random text finishes
  in a few rounds; `aaaa…` needs about log₂(n) rounds (around 20 for n = 1,000,000). So we expect it
  to be noticeably slower on repetitive texts.
- **DC3 and SA-IS** are linear: in theory, doubling n doubles the time. In practice, very large
  inputs can still slow down a bit per letter because the data no longer fits in the CPU cache.

## 4. Shared rules (every file follows these)

- **Input files** are read exactly as they are, byte by byte. Each byte becomes a number from 1 to
  256 (byte value + 1). The number 0 is kept free so algorithms can use it as an end marker
  ("sentinel").
- **Every algorithm** has the same form: `vector<int> sa_xxx(const vector<int>& text)`. It gets the
  text with no end marker and returns n positions, starting from 0. If an algorithm needs an end
  marker internally (DC3 adds three 0s, SA-IS adds one 0), it adds it itself and removes it before
  returning.
- **Suffix array output files** are plain text with one number per line.
- **Results** use the columns `algorithm,input,n,time_ms,peak_extra_mb`.

---

## 5. Every file in the project

### Code that is compiled (C++)

| File | What it is |
|---|---|
| `include/sa.h` | Declares the four algorithm functions so other files can call them. |
| `include/io.h`, `src/io.cpp` | Reading an input file (`read_text`), writing a suffix array (`write_sa`) and reading one back (`read_sa`). |
| `src/naive.cpp`, `src/prefix_doubling.cpp`, `src/dc3.cpp`, `src/sais.cpp` | The four algorithms. |
| `tools/run.cpp` → `build/sa_run` | Runs **one** algorithm on **one** input file, times it, measures memory, prints one result line. |
| `tools/check.cpp` → `build/sa_check` | Checks whether a suffix array file is correct for an input file. Prints `OK` or `FAIL`. |
| `Makefile` | Instructions for `make`: how to compile the two programs above. |

### Scripts

| File | Owner | Job in one line |
|---|---|---|
| `scripts/generate_inputs.py` | Sakina | Creates all the input texts in `data/`. |
| `scripts/test_all.sh` | Sakina | Checks that every algorithm gives correct answers. |
| `scripts/benchmark.py` | Abdullah (runner), Sakina (input selection) | Times every algorithm on the planned inputs and saves the results table. |
| `scripts/plot.py` | Sakina | Turns the results table into graphs. |

### Folders

| Folder | Contents | In git? |
|---|---|---|
| `data/` | Input texts (made by `generate_inputs.py`) | No, each person makes their own |
| `data/raw/` | The downloaded English and DNA originals | No |
| `build/` | The compiled programs `sa_run` and `sa_check` | No |
| `out/` | Suffix array files, if you save any by hand | No |
| `results/` | `results.csv`, the table of measurements | Yes |
| `plots/` | The graphs | Yes |
| `report/` | Report drafts | Yes |
| `examples/` | `cacao.txt`, a tiny example used by the VS Code tasks | Yes |

Other files: `README.md` (short overview), `notes.md` (log of surprising results), `CLAUDE.md`
(project rules), `.vscode/tasks.json` (buttons for VS Code, see section 8).

---

## 6. The full workflow: run these in order

```bash
make                                 # Step 1: build the programs
python3 scripts/generate_inputs.py   # Step 2: create the input texts
bash scripts/test_all.sh             # Step 3: check correctness
python3 scripts/benchmark.py         # Step 4: measure time and memory
python3 scripts/plot.py              # Step 5: draw the graphs
```

**Shortcuts:** the Makefile has one short command per step, so you don't need to remember the
script names:

| Shortcut | Runs | Builds first? |
|---|---|---|
| `make` | compiles `sa_run` and `sa_check` | — |
| `make inputs` | `python3 scripts/generate_inputs.py` | no |
| `make test` | `bash scripts/test_all.sh` | yes |
| `make benchmark` | `python3 scripts/benchmark.py` | yes |
| `make plots` | `python3 scripts/plot.py` | no |
| `make experiments` | all of the above, in order | yes |

`make experiments` is the one-command version of the whole workflow. If the tests fail it stops
there, so a broken algorithm is never benchmarked.

Run them from the project folder. Each step needs the one before it. If step 3 fails, **stop and
fix the algorithm** before benchmarking: timing a wrong algorithm is meaningless.

```
make ──► generate_inputs.py ──► test_all.sh ──► benchmark.py ──► plot.py ──► report
(build/)      (data/)           (PASS/FAIL)    (results.csv)    (plots/)
```

---

### Step 1: `make` (build the programs)

| | |
|---|---|
| **Why** | C++ must be compiled before it can run. |
| **Reads** | `include/*.h`, `src/*.cpp`, `tools/*.cpp` |
| **Writes** | `build/sa_run`, `build/sa_check` |
| **How long** | A few seconds |

`make` only rebuilds what changed. If nothing changed it prints `Nothing to be done for 'all'`,
which is fine. `make clean` deletes `build/` and `out/` to start fresh.

---

### Step 2: `python3 scripts/generate_inputs.py` (create the inputs)

| | |
|---|---|
| **Why** | The experiments need many texts of different sizes and kinds. Making them with a script means both of us get exactly the same files (the random generator always uses the same seed, 600). |
| **Reads** | The internet (first run only), `data/raw/` |
| **Writes** | 39 files in `data/` and 2 downloads in `data/raw/` (about 100 MB in total) |
| **How long** | A few minutes the first time (the 10,000,000-letter files and the download take the longest) |

**What it creates (39 files):**

| Kind | Files | Sizes | Count | Why we want it |
|---|---|---|---|---|
| Random, alphabet 2 | `random_s2_n<size>.txt` | 10³, 10⁴, 10⁵, 10⁶, 10⁷ | 5 | Small alphabet (RQ2) |
| Random, alphabet 4 | `random_s4_n<size>.txt` | same 5 sizes | 5 | Main scaling series, like DNA (RQ1) |
| Random, alphabet 26 | `random_s26_n<size>.txt` | same 5 sizes | 5 | Like English letters (RQ2) |
| Random, alphabet 256 | `random_s256_n<size>.txt` | same 5 sizes | 5 | Every possible byte (RQ2) |
| Repetitive | `aaaa_n<size>.txt` | same 5 sizes | 5 | Worst case: one letter repeated (RQ2) |
| Periodic | `periodic_n<size>.txt` | same 5 sizes | 5 | `abcabc…`, a short pattern repeated (RQ2) |
| Fibonacci | `fib_n<size>.txt` | same 5 sizes | 5 | A famous highly structured text (RQ2) |
| English | `english_1MB.txt`, `english_10MB.txt` | 1,000,000 and 10,000,000 bytes | 2 | Real natural language (RQ2) |
| DNA | `dna_1MB.txt`, `dna_10MB.txt` | 1,000,000 and 10,000,000 letters | 2 | Real DNA, only A/C/G/T kept (RQ2) |

The English and DNA files come from the Pizza&Chili corpus, a standard collection used in
suffix array research. The script downloads the 50 MB versions **only if they are not already in
`data/raw/`**, then keeps the first 1 MB and 10 MB. If the download fails, it still makes the
other 35 files and tells you to put the `.gz` files in `data/raw/` by hand (links in the README).

Options: `--sizes 1000 10000` to make only some sizes, `--skip-real` to skip English/DNA,
`--seed` to change the random seed.

---

### Step 3: `bash scripts/test_all.sh` (check correctness)

| | |
|---|---|
| **Why** | Before we time anything we must be sure every algorithm gives the right answer. |
| **Algorithms tested** | `pd`, `dc3`, `sais` (set by `ALGOS` at the top). `naive` is the reference answer. |
| **Reads** | `build/sa_run`, `build/sa_check`, and `data/english_1MB.txt` + `data/dna_1MB.txt` if they exist |
| **Writes** | Nothing permanent. It makes its own test texts in a temporary folder and deletes it at the end. It does **not** touch `data/`, `results/` or `plots/`. |
| **How long** | A few seconds |

It does three groups of checks and stops at the first failure:

**Group 1: small inputs, compared with naive (28 inputs, n ≤ 10,000)**

- 6 edge cases: empty text, one letter, `cacao`, `banana`, `mississippi`, all 256 byte values
- 16 random texts: alphabet sizes 2, 4, 26 and 256, each at lengths 10, 100, 1,000 and 10,000
- 6 structured texts: `aaaa…`, `abcabc…` and Fibonacci at lengths 1,000 and 10,000

For each input: naive runs once, `sa_check` confirms naive's answer, then `pd`, `dc3` and `sais`
each run once and their output must be **identical** to naive's. That is 112 algorithm runs.

**Group 2: large inputs, checked by `sa_check` (6 to 8 inputs, n = 100,000 and 1,000,000)**

- random (alphabet 4), `aaaa…` and Fibonacci at 100,000 and 1,000,000 letters (6 inputs)
- plus `english_1MB.txt` and `dna_1MB.txt` if `generate_inputs.py` has made them

Naive would take too long here, so there is nothing to compare against. Instead `pd`, `dc3` and
`sais` each run once on every input and `sa_check` checks each answer directly.

**Group 3: the checker itself**

`sa_check` is given a deliberately wrong answer for `aaab` and must reject it. This makes sure a
broken checker can't let wrong answers through.

**What you see:** one `PASS` line per group, then `ALL TESTS PASSED`. If something is wrong you see
`FAIL: <algorithm> differs from naive on <input>` (or similar) and the script stops.

**How the checker (`sa_check`) decides an answer is correct:**

1. Every position 0 … n−1 must appear exactly once (nothing missing, nothing repeated).
2. Each pair of neighbouring suffixes must be in alphabetical order. It checks this quickly: if two
   neighbours start with different letters, the letters must be in order. If they start with the
   same letter, the rest of the first suffix must come earlier in the list than the rest of the
   second suffix. This works even for `aaaa…`, where comparing letter by letter would be very slow.

It exits with 0 for `OK` and 1 for `FAIL`.

---

### Step 4: `python3 scripts/benchmark.py` (measure time and memory)

| | |
|---|---|
| **Why** | This produces the numbers that answer RQ1, RQ2 and RQ3. |
| **Algorithms** | `naive`, `pd`, `dc3`, `sais` (set by `ALGOS` at the top) |
| **Reads** | 13 files from `data/`, and runs `build/sa_run` |
| **Writes** | `results/results.csv`. **It overwrites the old file completely.** |
| **How long** | Roughly a few minutes. The 10,000,000-letter runs take the longest. |

**Which inputs (13 files), grouped by experiment:**

| Experiment | Research question | Inputs |
|---|---|---|
| Scaling | RQ1, RQ3 | `random_s4_n` 1,000 / 10,000 / 100,000 / 1,000,000 / 10,000,000 (5 files) |
| Alphabet size | RQ2 | `random_s2`, `random_s4`, `random_s26`, `random_s256`, all at n = 1,000,000 (4 files) |
| Text type | RQ2 | `random_s4_n1000000`, `aaaa`, `periodic`, `fib` at n = 1,000,000, plus `english_1MB`, `dna_1MB` (6 files) |

`random_s4_n1000000.txt` belongs to all three groups but is only measured once, so there are 13
different files. If any of them is missing, the script stops and asks you to run
`generate_inputs.py` first. The other generated files (other sizes, the 10 MB English/DNA files)
are not used by the benchmark.

**How many times each algorithm runs:**

- `pd`, `dc3` and `sais` run on all 13 inputs.
- `naive` runs only on the three small scaling inputs (1,000, 10,000 and 100,000 letters), because
  it is far too slow on bigger or repetitive texts.
- That makes 13 + 13 + 13 + 3 = **42 input/algorithm pairs**.
- Each pair runs **5 times**, so 42 × 5 = **210 runs** in total
  (naive 15, pd 65, dc3 65, sais 65).
- `results.csv` gets **42 rows**, one per pair.

**What happens in each run:**

Every run starts `build/sa_run` as a brand-new program (a separate process). `sa_run` then:

1. reads the input file,
2. notes how much memory the program is using at that point (the baseline),
3. starts a stopwatch (`chrono::steady_clock`), runs the algorithm, stops the stopwatch, so only
   the algorithm is timed, not reading or writing files,
4. checks the program's peak memory (`getrusage`) and subtracts the baseline, which gives the
   extra memory the algorithm needed,
5. prints one line, for example `dc3,random_s4_n1000000.txt,1000000,50.483,27.047`.

`benchmark.py` collects the 5 lines for each pair, keeps the **median** (middle value) of the 5
times and of the 5 memory figures, and writes one row to `results.csv`.

**Why 5 runs and the median?** A single run can be slowed down by something else happening on the
computer. The middle of 5 ignores one or two unlucky runs.

**Why a new process every time?** The operating system only reports the *highest* memory a program
has ever used. If we ran several algorithms in one program, the later ones would inherit the
earlier ones' peak and the memory numbers would be wrong. A fresh process also means a fair, clean
start for the timing.

**Safety features:** each row is saved as soon as it is finished, so if the script crashes the
earlier rows are kept. A single run that takes over 10 minutes is stopped and that pair is skipped
with a message.

**Options:**

- `--experiment scaling`, `--experiment alphabet` or `--experiment text-type` runs only one group
  (the default is `all`). Note: each run **overwrites** `results.csv`, so running the groups one
  by one leaves only the last group, unless you also use `--output`.
- `--output results/other.csv` writes to a different file.

---

### Step 5: `python3 scripts/plot.py` (draw the graphs)

| | |
|---|---|
| **Why** | Graphs make the patterns in `results.csv` easy to see and go straight into the report. |
| **Reads** | `results/results.csv` |
| **Writes** | 10 PNG files in `plots/` (overwrites old ones) |
| **Needs** | `matplotlib` (install with `python3 -m pip install matplotlib`) |
| **How long** | A few seconds |

| Graph | What it shows | Research question |
|---|---|---|
| `runtime_scaling.png` | Time vs n for random alphabet-4 text, both axes logarithmic. A straight line means a power law; a steeper line grows faster. | RQ1 |
| `time_per_symbol.png` | Time divided by n vs n. A flat line means linear time (expected for DC3 and SA-IS); a slowly rising line means something like n log n (expected for prefix doubling). | RQ1 |
| `alphabet_size.png` | Bar chart: time for each algorithm at alphabet sizes 2, 4, 26, 256 (n = 1,000,000). | RQ2 |
| `text_type.png` | Bar chart: time for each algorithm on each kind of text (n = 1,000,000). | RQ2 |
| `memory_random.png`, `memory_repetitive.png`, `memory_periodic.png`, `memory_fibonacci.png`, `memory_english.png`, `memory_dna.png` | Extra memory vs n, one graph per kind of text. | RQ3 |

Crossover points (RQ3) are read from `runtime_scaling.png`: the place where two algorithms' lines
cross is where the faster one changes. Options: `--csv` for a different results file,
`--out-dir` for a different plots folder.

---

## 7. Running one algorithm by hand

Useful for trying something quickly or debugging:

```bash
./build/sa_run sais data/cacao.txt out/cacao.txt.sais.txt   # run SA-IS and save the answer
./build/sa_check data/cacao.txt out/cacao.txt.sais.txt      # is it correct? prints OK or FAIL
cat out/cacao.txt.sais.txt                                  # shows 1 3 0 2 4, one per line
```

- The first word picks the algorithm: `naive`, `pd`, `dc3` or `sais`.
- The output file is optional. Without it, `sa_run` just prints the result line (which is what the
  benchmark does, so writing the file doesn't slow it down).
- Output files go in `out/` and are named `<input name>.<algorithm>.txt`.

## 8. Running from VS Code

Instead of typing commands: **Terminal → Run Task…**, then pick one of these:

| Task | Same as |
|---|---|
| Build project | `make` |
| Run DC3 on cacao | `./build/sa_run dc3 examples/cacao.txt build/cacao.dc3.sa` |
| Check DC3 result | runs the task above, then `sa_check` on its output |
| Run correctness checks | `bash scripts/test_all.sh` |
| Run planned benchmarks (4 algorithms) | `python3 scripts/benchmark.py --experiment all` |
| Make plots from results | `python3 scripts/plot.py` |

There is no task for generating inputs; run `python3 scripts/generate_inputs.py` in the terminal.

## 9. Where results are written down

| What | Where | Written by |
|---|---|---|
| Time and memory numbers | `results/results.csv` | `benchmark.py`, automatically |
| Graphs | `plots/*.png` | `plot.py`, automatically |
| Surprising things we notice | `notes.md` | Us, by hand, straight away |
| Machine the numbers came from | `README.md` → Machine specs | Us, by hand |
| Final write-up | `report/` | Us |

All final numbers should come from **one machine**, and the machine specs in the README must
describe that machine.

## 10. Current status (Dec 5)

- All four algorithms, both programs and all four scripts are written.
- **SA-IS has not been compiled or tested yet.** The first thing to do is
  `make && bash scripts/test_all.sh`.
- `results/results.csv` and `plots/` are from an earlier run with only naive, prefix doubling and
  DC3 (on Sakina's M1). They need to be regenerated with steps 2 to 5 so SA-IS is included.
- The drafts in `report/` and the notes in `notes.md` describe that earlier three-algorithm run
  and need updating after the new benchmark.

## 11. If something goes wrong

| Problem | What to do |
|---|---|
| `build/sa_run not found` | Run `make`. |
| `missing planned input files` | Run `python3 scripts/generate_inputs.py`. |
| `test_all.sh` prints `FAIL` | The named algorithm gave a wrong answer on the named input. Fix it before benchmarking. |
| Download of English/DNA fails | Download the two `.gz` files (links in the README) into `data/raw/` and rerun `generate_inputs.py`. |
| `Install matplotlib` | `python3 -m pip install matplotlib` |
| `make` says `Nothing to be done` | Everything is already built; this is fine. |
