# Results for RQ2

*Based on the final four-algorithm benchmark (Dec 7, 2026) on an Apple M3, 16 GB RAM,
macOS 26.5.1, Apple clang 21.0.0 with `-O2`. Data: `results/results.csv`.*

RQ2 examines how alphabet size and text characteristics affect suffix-array construction. Each
reported time is the median of five separate runs on the same machine. Before benchmarking, the
test suite confirmed that Prefix Doubling, DC3 and SA-IS match the naive result on 28 small inputs
and pass the checker on 8 large inputs. Separately, the checker accepted the output of all 42
algorithm/input combinations in the results CSV. Naive is not included at 1,000,000 symbols
(see Limitations).

## Alphabet size

Random texts of 1,000,000 symbols with alphabet sizes 2, 4, 26 and 256.

| Alphabet size | Prefix Doubling (ms) | DC3 (ms) | SA-IS (ms) |
|---:|---:|---:|---:|
| 2 | 57.264 | 43.642 | **32.549** |
| 4 | 48.183 | 38.269 | **30.959** |
| 26 | 43.187 | 29.830 | **29.037** |
| 256 | 30.207 | 33.089 | **29.433** |

SA-IS was the fastest at every alphabet size. The three algorithms reacted to the alphabet very
differently:

- **Prefix Doubling was the most sensitive.** It was 47% faster at alphabet 256 than at
  alphabet 2. This is consistent with how it works: it stops once every suffix has a distinct
  rank, and with more distinct characters, suffixes become distinguishable after fewer doubling
  rounds.
- **SA-IS was almost unaffected,** varying by about 10% across all four sizes.
- **DC3 became faster up to alphabet 26, then slightly slower at 256.**

With large alphabets the algorithms were close together. SA-IS led the next-fastest algorithm by
19–25% at alphabets 2 and 4, but by under 3% at alphabets 26 and 256. At alphabet 256,
Prefix Doubling was faster than DC3 (30.2 vs 33.1 ms), the only 1,000,000-symbol input where this
happened.

## Text type

Six texts of 1,000,000 symbols: random (alphabet 4), three synthetic repetitive texts, and real
English and DNA from the Pizza&Chili corpus.

| Text type | Prefix Doubling (ms) | DC3 (ms) | SA-IS (ms) |
|---|---:|---:|---:|
| Random, alphabet 4 | 48.183 | 38.269 | **30.959** |
| Repetitive (`aaaa…`) | 164.475 | 35.457 | **9.571** |
| Periodic (`abcabc…`) | 161.615 | 34.413 | **11.488** |
| Fibonacci | 200.529 | 37.950 | **20.024** |
| English | 80.308 | 48.771 | **25.928** |
| DNA | 98.365 | 50.129 | **31.214** |

SA-IS was the fastest on all six texts. Text structure affected each algorithm differently:

- **Prefix Doubling slowed down sharply on repetitive text:** 3.4–4.2× slower on `aaaa`,
  periodic and Fibonacci than on random text. In a repetitive text, many suffixes share long
  prefixes, so they stay tied for many rounds. Prefix Doubling then needs about log₂(n) ≈ 20
  rounds instead of the few needed for random text.
- **DC3 was the most stable,** taking 34–50 ms on every text. It was slightly faster on the
  repetitive texts and slowest on the real English and DNA.
- **SA-IS became faster on repetitive text.** It took 9.6 ms on `aaaa`, about a third of its
  random-text time, and was 17× faster than Prefix Doubling there. A highly repetitive text has
  few LMS positions, so the part of the problem SA-IS solves recursively is very small.

Real DNA and random alphabet-4 text have the same alphabet, which isolates the effect of
structure. Prefix Doubling was 2.0× slower on real DNA and DC3 1.3× slower, while SA-IS took the
same time on both (31.2 vs 31.0 ms). Real DNA contains repeated regions that random text lacks,
and only SA-IS was insensitive to them in this experiment.

## Naive on repetitive text (estimate)

Naive was not run at 1,000,000 symbols. From single runs at 30,000 and 100,000 symbols, its time
on repetitive text grew about 11× for a 3.3× longer input, i.e. like n², as its O(n² log n) worst
case predicts. Extrapolating to 1,000,000 symbols gives **estimated** times of about 6 minutes
(Fibonacci), 10 minutes (`aaaa`) and 1 hour (periodic) per run, compared with 0.16 s measured on
random text of the same length. These are estimates, not measurements; the method is described
in `notes.md`.

## Limitations to carry into the report

- Naive is only measured on random alphabet-4 text up to 100,000 symbols; larger figures are
  estimates.
- The CSV keeps medians only, so it does not show run-to-run variation.
- One machine, one prepared English prefix, one prepared DNA prefix, and one generated input per
  alphabet size and text type.
- The results describe these implementations; other implementations can rank differently.

The corresponding charts are `../plots/alphabet_size.png` and `../plots/text_type.png`.
