// Owner: Abdullah
//
// sa_naive: fill an array with 0..n-1, sort it with a comparator that
// compares suffixes character by character.
//
// Time: O(n log n) comparisons, each up to O(n) characters -> O(n^2 log n) worst case.
#include "sa.h"

vector<int> sa_naive(const vector<int>& text) {
    int n = text.size();

    // sa = 0, 1, 2, ..., n-1 (every suffix start position)
    vector<int> sa(n);
    iota(sa.begin(), sa.end(), 0);

    // Returns true if the suffix starting at a is smaller than the one starting at b.
    auto suffix_less = [&](int a, int b) {
        while (a < n && b < n) {
            if (text[a] != text[b]) return text[a] < text[b];
            a++;
            b++;
        }
        // One suffix ran out: the shorter one (the one that reached n) is smaller.
        return a == n && b < n;
    };

    sort(sa.begin(), sa.end(), suffix_less);
    return sa;
}
