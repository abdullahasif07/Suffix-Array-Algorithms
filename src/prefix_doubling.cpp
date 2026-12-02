// Owner: Abdullah
//
// sa_prefix_doubling: rank by first character; each round sort by pair
// (rank[i], rank[i+k]), re-rank, double k; stop when all ranks are distinct.
//
// The pairs are sorted with radix sort (two stable counting sorts), so each
// round is O(n) and there are at most log n rounds -> O(n log n) (Manber & Myers).
#include "sa.h"

// Stable counting sort: returns the positions in 'order' rearranged so that
// key[...] is non-decreasing. Positions with equal keys keep their old order.
// Every key must be in the range 0..max_key.
static vector<int> counting_sort(const vector<int>& order, const vector<int>& key, int max_key) {
    // count[c] = how many positions have key c
    vector<int> count(max_key + 1, 0);
    for (int i : order) count[key[i]]++;

    // turn counts into start positions: count[c] = first output slot for key c
    int sum = 0;
    for (int c = 0; c <= max_key; c++) {
        int how_many = count[c];
        count[c] = sum;
        sum += how_many;
    }

    // place each position into its slot, in the original order (this makes it stable)
    vector<int> result(order.size());
    for (int i : order) {
        result[count[key[i]]] = i;
        count[key[i]]++;
    }
    return result;
}

vector<int> sa_prefix_doubling(const vector<int>& text) {
    int n = text.size();
    if (n == 0) return {};

    // rank[i] = rank of suffix i by its first k characters.
    // Start with the characters themselves (values 1..256).
    vector<int> rank = text;

    // Ranks are always >= 1, so 0 can mean "past the end of the text".
    // Keys are characters (<= 256) or ranks (<= n).
    int max_key = max(256, n);

    vector<int> sa(n);
    iota(sa.begin(), sa.end(), 0);

    vector<int> second(n);    // second key of each pair: rank[i + k]
    vector<int> new_rank(n);

    for (int k = 1; ; k *= 2) {
        // Each suffix i is described by the pair (rank[i], rank[i+k]).
        for (int i = 0; i < n; i++) {
            second[i] = (i + k < n) ? rank[i + k] : 0;
        }

        // Radix sort the pairs: sort by the second key first, then stably by the first key.
        sa = counting_sort(sa, second, max_key);
        sa = counting_sort(sa, rank, max_key);

        // Give new ranks 1, 2, 3, ...: equal pairs share a rank.
        new_rank[sa[0]] = 1;
        for (int j = 1; j < n; j++) {
            int cur = sa[j], prev = sa[j - 1];
            bool same_pair = rank[cur] == rank[prev] && second[cur] == second[prev];
            new_rank[cur] = new_rank[prev] + (same_pair ? 0 : 1);
        }
        rank = new_rank;

        // If the largest rank is n, all n ranks are different: the order is final.
        if (rank[sa[n - 1]] == n) break;
    }
    return sa;
}
