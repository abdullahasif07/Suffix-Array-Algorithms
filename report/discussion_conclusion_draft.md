# Preliminary Discussion and Conclusion

*Working draft based on the current three-algorithm experiment. Update if the final experiments are rerun.*

## Discussion

The results show that practical running time depends on both input size and text structure for these implementations. Prefix Doubling was faster than DC3 on the smallest random inputs tested. DC3 became faster at 1,000,000 symbols and remained faster at 10,000,000 symbols. The measured crossover is only bracketed between 100,000 and 1,000,000 symbols; this experiment did not identify a more precise threshold.

Text structure had a large effect on Prefix Doubling's measured time. At 1,000,000 symbols, it took about 268–279 ms on repetitive, periodic, and Fibonacci inputs, compared with about 46–49 ms for DC3. This is consistent with the algorithms responding differently to these input patterns. The measurements alone cannot establish the internal cause, so the explanation should be tied to the exact implementation and its ranking steps.

The alphabet-size experiment showed DC3 faster at all four sizes, with the smallest difference at alphabet size 256. Both algorithms' times generally decreased as the alphabet grew in this run. Because each condition used one generated input and only medians were retained, these observations should be treated as trends in this sample, not universal behavior.

Peak additional memory was similar at 10,000,000 symbols: about 229 MB for Prefix Doubling and 235 MB for DC3. The measurements suggest comparable memory use at this size, with DC3 using somewhat more in this run. The figures are specific to these implementations and the recorded machine; they do not establish a general space-complexity ranking.

## Conclusion

In the current measurements, DC3 was faster than Prefix Doubling on the largest random input and on every tested 1,000,000-symbol text type. Prefix Doubling was faster on the smaller random inputs, so the results show a practical crossover rather than one algorithm winning at every size. DC3 also had a small measured memory disadvantage at the largest input.

These results compare Naive, Prefix Doubling, and DC3; Naive was measured only on small random scaling inputs. This is a preliminary conclusion from one machine and one input per experiment condition. Revisit it if the group changes implementations or reruns the experiment set.
