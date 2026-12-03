# Sakina’s Report Sections (Draft)

**Status:** Preliminary draft based on the current Naive, Prefix Doubling, and DC3 results. The project’s planned algorithm set and final conclusions need to be updated when the group completes its remaining integration and final benchmark run.

## Abstract

This project studies suffix-array construction through implementations and experiments on texts with different lengths, alphabet sizes, and structures. A suffix array lists the starting positions of all suffixes in lexicographic order. We implemented a naive sorting baseline, Prefix Doubling, and DC3 using a shared input and output interface, then checked the generated arrays for valid permutations and correct suffix order. Experiments measured construction time and additional peak memory, using the median of five separate runs. In the current results, Prefix Doubling was faster on the smaller random inputs, while DC3 was faster on the largest inputs and on each tested one-million-symbol text type. The measured crossover lies between 100,000 and 1,000,000 symbols. Alphabet size and text type also affected the observed runtimes, especially for Prefix Doubling on repetitive inputs. These findings are preliminary and describe the tested implementations, inputs, and machine. Use the final shared results in the submitted report.

## Background

A text of length *n* has *n* suffixes, one beginning at each position. A suffix array stores the starting positions in the order of the corresponding suffixes. This representation supports efficient text indexing while using less space than a suffix tree in many practical settings [1]. Constructing the array is a sorting problem, but directly comparing suffixes can repeatedly inspect long shared prefixes.

The naive baseline sorts suffix starting positions by directly comparing the suffixes. It is straightforward and useful for checking small cases, but repeated comparisons make it unsuitable for the largest inputs. Prefix Doubling assigns ranks to short prefixes and repeatedly combines rank information as the compared prefix length doubles. DC3, also called the skew algorithm, sorts suffixes at positions whose indices are not divisible by three, names the resulting triples, recursively sorts those names when needed, and merges the sampled suffixes with the remaining suffixes [2]. The DC3 paper gives a linear-work construction under integer sorting assumptions. The experiments here measure practical implementations, so observed runtime and memory can differ from asymptotic bounds and from results for other implementations [3].

The three algorithms measured here follow the shared project interface: input symbols are integer values 1–256 with no terminal sentinel, and each algorithm returns the *n* zero-based suffix positions without a sentinel entry. The input reader preserves every byte in each prepared file. The small-input test suite compares the algorithms against the naive result and checks each output. Separately, the checker accepted all 29 algorithm/input combinations recorded in the current results CSV, verifying that each output is a permutation and that adjacent suffixes are in lexicographic order.

The real-text experiments use prepared English and DNA prefixes from the Pizza&Chili corpus [4]. The DNA files retain A/C/G/T symbols and remove line breaks and other bytes before taking the requested prefix length.

## References

[1] U. Manber and G. Myers, “Suffix Arrays: A New Method for On-Line String Searches,” *SIAM Journal on Computing*, vol. 22, no. 5, pp. 935–948, 1993. doi: [10.1137/0222058](https://doi.org/10.1137/0222058). A version was presented at SODA 1990.

[2] J. Kärkkäinen and P. Sanders, “Simple Linear Work Suffix Array Construction,” in *Automata, Languages and Programming (ICALP 2003)*, Lecture Notes in Computer Science, vol. 2719, pp. 943–955, 2003. doi: [10.1007/3-540-45061-0_73](https://doi.org/10.1007/3-540-45061-0_73). [Author-hosted paper](https://www.cs.cmu.edu/~guyb/paralg/papers/KarkkainenSanders03.pdf).

[3] S. J. Puglisi, W. F. Smyth, and A. H. Turpin, “A Taxonomy of Suffix Array Construction Algorithms,” *ACM Computing Surveys*, vol. 39, no. 2, Article 4, 2007. doi: [10.1145/1242471.1242472](https://doi.org/10.1145/1242471.1242472).

[4] Pizza&Chili Corpus, “Compressed Indexes and their Testbeds,” English and DNA text collections, [corpus overview](https://pizzachili.dcc.uchile.cl/texts.html). Accessed December 2, 2026.

## Current RQ2, Discussion, and Conclusion drafts

The preliminary RQ2 results are in [`rq2_results_draft.md`](rq2_results_draft.md). The preliminary Discussion and Conclusion are in [`discussion_conclusion_draft.md`](discussion_conclusion_draft.md). Both use the same current experiment run and retain its limitations.
