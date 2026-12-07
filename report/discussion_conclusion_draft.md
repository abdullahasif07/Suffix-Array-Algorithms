# Discussion and Conclusion

*Based on the final four-algorithm benchmark (Dec 7, 2026) on an Apple M3, 16 GB RAM,
macOS 26.5.1. Data: `results/results.csv`; full notes: `notes.md`.*

## Discussion

### RQ1: Scaling and theoretical complexity

On random alphabet-4 text from 1,000 to 10,000,000 symbols, the measured growth broadly matched
the theory, with one clear practical effect at the largest size.

| n | Naive | Prefix Doubling | DC3 | SA-IS |
|---|---:|---:|---:|---:|
| 1,000 | 0.071 ms | **0.025 ms** | 0.034 ms | 0.039 ms |
| 10,000 | 0.987 ms | **0.233 ms** | 0.331 ms | 0.345 ms |
| 100,000 | 12.326 ms | 3.471 ms | 3.593 ms | **3.118 ms** |
| 1,000,000 | — | 48.183 ms | 38.269 ms | **30.959 ms** |
| 10,000,000 | — | 1,505.814 ms | 910.197 ms | **488.537 ms** |

SA-IS behaved most like a linear-time algorithm. Its time per symbol stayed at about 31 ns from
100,000 to 1,000,000 symbols: ten times more input took 9.9 times longer. Prefix Doubling's time
per symbol kept rising (23, 35 and 48 ns at 10,000, 100,000 and 1,000,000), as expected for
O(n log n). DC3 was in between, rising slowly from 33 to 38 ns.

At 10,000,000 symbols all three slowed down per symbol: ten times more input took 31× longer for
Prefix Doubling, 24× for DC3 and 16× for SA-IS. The O(n) bounds of DC3 and SA-IS predict about
10×. The most likely reason is the memory hierarchy: at this size the algorithms' arrays occupy
about 200–245 MB, far more than the CPU caches, so many memory accesses must wait for main
memory. Asymptotic analysis counts operations but not memory latency, so this effect is
invisible in the theory. SA-IS was affected least.

Naive was 3.5–4× slower than the other algorithms at 100,000 symbols. On random text its growth
(12.5× for ten times more input) was close to n log n, because random suffixes usually differ
within a few characters, so each comparison is short. On repetitive text its growth was close to
n² (see RQ2).

### RQ2: Alphabet size and text type

Text structure mattered far more than alphabet size. Prefix Doubling was the most affected: it was
47% faster at alphabet 256 than at alphabet 2, and 3.4–4.2× slower on repetitive texts than on
random text. Both effects follow from the number of doubling rounds it needs, which depends on how
long suffixes stay tied. DC3 was the most stable algorithm across text types (34–50 ms at
1,000,000 symbols). SA-IS was the fastest on every input, and on highly repetitive text it became
faster still (9.6 ms on `aaaa`), because such texts have few LMS positions and the recursive step
is small. On real DNA, Prefix Doubling and DC3 were slower than on random text with the same
alphabet, but SA-IS was not.

Naive showed the strongest dependence on the text. On repetitive text its time grew about 11× when
the input grew 3.3× (from 30,000 to 100,000 symbols), matching its O(n² log n) worst case.
Extrapolating, a single run at 1,000,000 symbols would take an **estimated** 6 minutes
(Fibonacci), 10 minutes (`aaaa`) and 1 hour (periodic), against 0.16 s measured on random text of
the same length. Surprisingly, the periodic text `abcabc…` was about 6× slower for Naive than
`aaaa` at 100,000 symbols.

### RQ3: Time, memory and crossover points

There is no single winner at every size. Prefix Doubling was fastest at 1,000 and 10,000
symbols, although all times there are below half a millisecond and the differences are tiny. SA-IS overtook both Prefix Doubling and DC3 between 10,000 and 100,000 symbols, and
DC3 overtook Prefix Doubling between 100,000 and 1,000,000. These crossovers are bracketed by the
tested sizes; the exact points were not measured.

| Extra peak memory | Naive | Prefix Doubling | DC3 | SA-IS |
|---|---:|---:|---:|---:|
| Random, n = 100,000 | **0.391 MB** | 2.344 MB | 2.281 MB | 2.391 MB |
| n = 1,000,000 (all six texts) | — | 23.062 MB | 23.5–27.6 MB | **11.7–25.2 MB** |
| Random, n = 10,000,000 | — | 229.031 MB | 244.906 MB | **198.062 MB** |

Naive used by far the least memory, about 4 bytes per symbol, which is just the output array,
because it sorts in place; it pays for this in time. Among the fast algorithms, SA-IS used the
least memory (about 21 bytes per symbol at 10,000,000) and DC3 the most (about 26). Prefix
Doubling used exactly the same memory on every 1,000,000-symbol text, because its arrays have
fixed sizes. SA-IS's memory depended on the text, from 11.7 MB on `aaaa` to 25.2 MB at alphabet
256, because the size of its recursive subproblem depends on the number of LMS positions.

At large sizes, SA-IS was both the fastest and the most memory-efficient of the fast algorithms,
so there is no time/memory trade-off between it and DC3 or Prefix Doubling in these measurements.
The only real trade-off is with Naive, which saves memory at a large cost in time.

## Conclusion

SA-IS was the best overall choice in our experiments: the fastest algorithm from 100,000 symbols
upwards, the fastest on every 1,000,000-symbol text and alphabet, the closest to linear scaling,
and the most memory-efficient of the three fast algorithms. At 10,000,000 symbols it was 1.9×
faster than DC3 and 3.1× faster than Prefix Doubling. DC3 was the most predictable, with similar
times on every kind of text. Prefix Doubling was competitive on small inputs and large alphabets
but slowed down markedly on repetitive text. Naive is useful only as a simple, memory-light
reference for small or random inputs; on repetitive text its quadratic behaviour makes it
impractical beyond about 100,000 symbols.

The results also show where theory and practice differ: all algorithms slowed down per symbol at
10,000,000 symbols, an effect of the memory hierarchy that asymptotic bounds do not capture.

These conclusions come from one machine, one generated input per condition, and medians of five
runs, and they describe these particular implementations. Other implementations, compilers or
hardware could change the exact numbers and crossover points.
