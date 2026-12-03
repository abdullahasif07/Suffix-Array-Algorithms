# Preliminary Results for RQ2

*Working draft based on the current three-algorithm run. Recheck if the experiments are rerun.*

RQ2 examines how alphabet size and text characteristics affect suffix-array construction. Each reported time is the median of five separate runs on the same machine. All measured suffix arrays passed the correctness checker. These results include Prefix Doubling (`pd`) and DC3; Naive was not run at this input size because it is reserved for small inputs.

## Alphabet size

For random texts of 1,000,000 symbols, DC3 was faster than Prefix Doubling at all four tested alphabet sizes. The difference was largest for alphabet sizes 2, 4, and 26, and small for alphabet size 256.

| Alphabet size | Prefix Doubling (ms) | DC3 (ms) |
|---:|---:|---:|
| 2 | 83.787 | 58.255 |
| 4 | 70.085 | 50.483 |
| 26 | 57.797 | 39.616 |
| 256 | 42.713 | 41.444 |

Times generally decreased as the alphabet grew, although DC3 was slightly slower at alphabet size 256 than at 26. Its advantage over Prefix Doubling narrowed to about 3% at alphabet size 256. This describes these implementations and inputs; it should not be treated as a general rule about the algorithms.

## Text type

At 1,000,000 symbols, DC3 was faster than Prefix Doubling on all six tested text types. The largest gaps appeared on repetitive, periodic, and Fibonacci inputs.

| Text type | Prefix Doubling (ms) | DC3 (ms) |
|---|---:|---:|
| Random, alphabet 4 | 70.085 | 50.483 |
| Repetitive (`aaaa…`) | 269.633 | 47.397 |
| Periodic (`abcabc…`) | 268.231 | 45.677 |
| Fibonacci | 278.820 | 48.863 |
| English | 113.792 | 61.911 |
| DNA | 141.677 | 65.176 |

Prefix Doubling's measured time varied substantially with text type, while DC3's times were closer together in this experiment. The strong difference on repetitive, periodic, and Fibonacci inputs is consistent with text structure affecting practical performance. Further analysis should connect this observation to the specific implementations rather than imply that every implementation will behave the same way.

## Limitations to carry into the report

- Naive is not included at 1,000,000 symbols because the benchmark limits it to small random scaling inputs.
- The CSV keeps medians only, so it does not show run-to-run variation.
- These measurements use one machine, one prepared English prefix, one prepared DNA prefix, and one generated random input per alphabet size.

The corresponding charts are `../plots/alphabet_size.png` and `../plots/text_type.png`.
