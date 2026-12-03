# Experiment observations

We log surprising or unexpected benchmark results here, with the date, input and command, so they can be explained in the report.

## Initial benchmark observations

These are preliminary measurements from the current local implementation and machine. The CSV contains five-run medians for Naive, Prefix Doubling (`pd`), and DC3. The separate checker accepted every measured result.

- **Scaling, random alphabet 4:** `pd` was faster at n=1,000 (0.035 ms vs DC3 0.037 ms), 10,000 (0.322 vs 0.420 ms), and 100,000 (4.225 vs 4.599 ms). DC3 was faster at 1,000,000 (50.483 vs 70.085 ms) and 10,000,000 (1,279.738 vs 2,084.829 ms). The crossover is between the tested 100,000 and 1,000,000 sizes; the exact point was not measured.
- **Alphabet size at n=1,000,000:** DC3 was faster at all four tested alphabet sizes. Its advantage was about 30% for alphabets 2 and 26, 28% for alphabet 4, and 3% for alphabet 256.
- **Text types at n=1,000,000:** DC3 was faster than `pd` on all six measured inputs. The gap was largest on Fibonacci, periodic, and repetitive text: `pd` took about 268–279 ms, compared with about 46–49 ms for DC3. This shows a difference in these implementations on these inputs; by itself it does not establish the cause.
- **Memory:** At n=10,000,000 on random alphabet 4, measured extra peak memory was 229.031 MB for `pd` and 234.781 MB for DC3. At n=1,000,000, `pd` measured 23.062 MB across the selected inputs, while DC3 ranged from 22.391 to 27.734 MB. Memory figures are implementation- and machine-specific.

These observations describe this run only. Only five-run medians were saved, so variation between runs cannot be shown. Naive was included only in the small random scaling experiment; there are no Naive results for the 1,000,000-symbol alphabet or text-type experiments. Repeat or revise these observations if benchmark settings or implementations change.
