# Sakina’s Report Sections (Draft)

**Status:** Updated for the final four-algorithm benchmark (Naive, Prefix Doubling, DC3, SA-IS), run on Dec 7, 2026 on an Apple M3, 16 GB RAM, macOS 26.5.1. Data: `results/results.csv`.

## Abstract

This project studies suffix-array construction through implementations and experiments on texts with different lengths, alphabet sizes, and structures. A suffix array lists the starting positions of all suffixes in lexicographic order. We implemented a naive sorting baseline, Prefix Doubling, DC3, and SA-IS using a shared input and output interface, then checked the generated arrays for valid permutations and correct suffix order. Experiments measured construction time and additional peak memory on texts from 1,000 to 10,000,000 symbols, using the median of five separate runs. SA-IS was the fastest algorithm from 100,000 symbols upwards and on every tested one-million-symbol text and alphabet; at 10,000,000 symbols it was 1.9× faster than DC3 and 3.1× faster than Prefix Doubling, while also using the least memory of the three. Prefix Doubling was fastest on the smallest inputs but slowed down 3.4–4.2× on repetitive texts, whereas DC3 was the most stable across text types. Naive was practical only on small or random inputs; on repetitive text its time grew quadratically. All algorithms slowed down per symbol at the largest size, an effect of the memory hierarchy that asymptotic bounds do not capture. The findings describe the tested implementations, inputs, and machine.

## Background

A text of length *n* has *n* suffixes, one beginning at each position. A suffix array stores the starting positions in the order of the corresponding suffixes. This representation supports efficient text indexing while using less space than a suffix tree in many practical settings [1]. Constructing the array is a sorting problem, but directly comparing suffixes can repeatedly inspect long shared prefixes.

The naive baseline sorts suffix starting positions by directly comparing the suffixes. It is straightforward and useful for checking small cases, but repeated comparisons make it unsuitable for the largest inputs. Prefix Doubling assigns ranks to short prefixes and repeatedly combines rank information as the compared prefix length doubles. DC3, also called the skew algorithm, sorts suffixes at positions whose indices are not divisible by three, names the resulting triples, recursively sorts those names when needed, and merges the sampled suffixes with the remaining suffixes [2]. The DC3 paper gives a linear-work construction under integer sorting assumptions. SA-IS classifies each suffix as S-type or L-type depending on whether it is smaller or larger than the next suffix, sorts only the leftmost S-type (LMS) suffixes, recursively if their names are not unique, and then places all remaining suffixes with two linear scans called induced sorting [5]. It also runs in linear time. The experiments here measure practical implementations, so observed runtime and memory can differ from asymptotic bounds and from results for other implementations [3].

The four algorithms measured here follow the shared project interface: input symbols are integer values 1–256 with no terminal sentinel, and each algorithm returns the *n* zero-based suffix positions without a sentinel entry. The input reader preserves every byte in each prepared file. The test suite compares Prefix Doubling, DC3, and SA-IS against the naive result on 28 small inputs (up to 10,000 symbols) and verifies their output with the checker on 8 larger inputs (up to 1,000,000 symbols, including the English and DNA prefixes). Separately, the checker accepted the output of all 42 algorithm/input combinations recorded in the results CSV, verifying that each output is a permutation and that adjacent suffixes are in lexicographic order.

The real-text experiments use prepared English and DNA prefixes from the Pizza&Chili corpus [4]. The DNA files retain A/C/G/T symbols and remove line breaks and other bytes before taking the requested prefix length.

## References

[1] U. Manber and G. Myers, “Suffix Arrays: A New Method for On-Line String Searches,” *SIAM Journal on Computing*, vol. 22, no. 5, pp. 935–948, 1993. doi: [10.1137/0222058](https://doi.org/10.1137/0222058). A version was presented at SODA 1990.

[2] J. Kärkkäinen and P. Sanders, “Simple Linear Work Suffix Array Construction,” in *Automata, Languages and Programming (ICALP 2003)*, Lecture Notes in Computer Science, vol. 2719, pp. 943–955, 2003. doi: [10.1007/3-540-45061-0_73](https://doi.org/10.1007/3-540-45061-0_73). [Author-hosted paper](https://www.cs.cmu.edu/~guyb/paralg/papers/KarkkainenSanders03.pdf).

[3] S. J. Puglisi, W. F. Smyth, and A. H. Turpin, “A Taxonomy of Suffix Array Construction Algorithms,” *ACM Computing Surveys*, vol. 39, no. 2, Article 4, 2007. doi: [10.1145/1242471.1242472](https://doi.org/10.1145/1242471.1242472).

[4] Pizza&Chili Corpus, “Compressed Indexes and their Testbeds,” English and DNA text collections, [corpus overview](https://pizzachili.dcc.uchile.cl/texts.html). Accessed December 2, 2026.

[5] G. Nong, S. Zhang, and W. H. Chan, “Two Efficient Algorithms for Linear Time Suffix Array Construction,” *IEEE Transactions on Computers*, vol. 60, no. 10, pp. 1471–1484, 2011. doi: [10.1109/TC.2010.188](https://doi.org/10.1109/TC.2010.188).

## RQ2, Discussion, and Conclusion drafts

The RQ2 results are in [`rq2_results_draft.md`](rq2_results_draft.md). The Discussion (covering RQ1, RQ2 and RQ3) and Conclusion are in [`discussion_conclusion_draft.md`](discussion_conclusion_draft.md). Both use the final four-algorithm run and state its limitations.
