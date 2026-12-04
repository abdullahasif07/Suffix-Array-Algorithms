// Owner: Sakina
//
// sa_dc3: pad with three 0s, radix-sort triples for positions i mod 3 != 0,
// recurse if ranks aren't unique, sort mod-0 suffixes, merge.
//
// DC3 / Skew algorithm (Karkkainen & Sanders), O(n).
// Positions are split into three groups by i % 3:
//   - "sample" positions: i % 3 == 1 or i % 3 == 2  (about 2/3 of all suffixes)
//   - "mod-0" positions:  i % 3 == 0                 (about 1/3 of all suffixes)
// We sort the sample suffixes first (recursively if needed), use their order to
// sort the mod-0 suffixes, and finally merge the two sorted lists.
#include "sa.h"

// Stable counting sort: rearranges 'positions' so that s[p + offset] is
// non-decreasing. Positions with equal keys keep their old order.
// Every key must be in the range 0..max_key.
static vector<int> counting_sort(const vector<int>& positions, const vector<int>& s,
                                 int offset, int max_key) {
    vector<int> count(max_key + 1, 0);
    for (int p : positions) count[s[p + offset]]++;

    // turn counts into start positions
    int sum = 0;
    for (int c = 0; c <= max_key; c++) {
        int how_many = count[c];
        count[c] = sum;
        sum += how_many;
    }

    vector<int> result(positions.size());
    for (int p : positions) {
        result[count[s[p + offset]]] = p;
        count[s[p + offset]]++;
    }
    return result;
}

// Is the pair (a1, a2) <= (b1, b2)? (compare first values, then second)
static bool pair_leq(int a1, int a2, int b1, int b2) {
    return a1 < b1 || (a1 == b1 && a2 <= b2);
}

// Is the triple (a1, a2, a3) <= (b1, b2, b3)?
static bool triple_leq(int a1, int a2, int a3, int b1, int b2, int b3) {
    return a1 < b1 || (a1 == b1 && pair_leq(a2, a3, b2, b3));
}

// Builds the suffix array of s[0..n-1].
// s must have length n + 3, values 1..max_key, and s[n] = s[n+1] = s[n+2] = 0.
static vector<int> dc3(const vector<int>& s, int n, int max_key) {
    if (n == 0) return {};
    if (n == 1) return {0};

    int n0 = (n + 2) / 3;   // number of positions with i % 3 == 0
    int n1 = (n + 1) / 3;   // number of positions with i % 3 == 1
    int n2 = n / 3;         // number of positions with i % 3 == 2
    int n12 = n0 + n2;      // size of the sample (see note below)

    // Step 1: collect the sample positions (i % 3 != 0).
    // Note: if n % 3 == 1 there is one more mod-0 than mod-1 position, so we add
    // a dummy mod-1 position at i = n (its triple is 0,0,0). This keeps the
    // two halves of the reduced string lined up. The dummy is skipped in the merge.
    vector<int> sample;
    for (int i = 0; i < n + (n0 - n1); i++) {
        if (i % 3 != 0) sample.push_back(i);
    }

    // Step 2: radix sort the sample positions by their triples (s[i], s[i+1], s[i+2]):
    // sort by the last character first, then stably by the middle, then the first.
    sample = counting_sort(sample, s, 2, max_key);
    sample = counting_sort(sample, s, 1, max_key);
    sample = counting_sort(sample, s, 0, max_key);

    // Step 3: give each triple a name (1, 2, 3, ...). Equal triples get equal names.
    // The reduced string s12 stores names of all mod-1 positions first, then all
    // mod-2 positions: position i % 3 == 1 goes to s12[i / 3],
    // position i % 3 == 2 goes to s12[i / 3 + n0].
    vector<int> s12(n12 + 3, 0);   // + 3 zeros of padding for the recursion
    int name = 0;
    int prev0 = -1, prev1 = -1, prev2 = -1;
    for (int p : sample) {
        if (s[p] != prev0 || s[p + 1] != prev1 || s[p + 2] != prev2) {
            name++;
            prev0 = s[p];
            prev1 = s[p + 1];
            prev2 = s[p + 2];
        }
        if (p % 3 == 1) s12[p / 3] = name;
        else s12[p / 3 + n0] = name;
    }

    // Step 4: sort the sample suffixes.
    // sa12 lists indexes into s12 in sorted order. Afterwards s12[k] is the rank
    // (1, 2, 3, ...) of the sample suffix stored at index k.
    vector<int> sa12;
    if (name < n12) {
        // Some triples are equal, so the names don't decide the order yet: recurse.
        sa12 = dc3(s12, n12, name);
        for (int k = 0; k < n12; k++) s12[sa12[k]] = k + 1;
    } else {
        // All names are different, so the names already are the ranks.
        sa12.assign(n12, 0);
        for (int k = 0; k < n12; k++) sa12[s12[k] - 1] = k;
    }

    // Step 5: sort the mod-0 suffixes.
    // Suffix 3p is (s[3p], suffix 3p+1). Taking the mod-1 indexes in sa12 order
    // gives the mod-0 positions sorted by their tail; one stable counting sort by
    // the first character finishes the job.
    vector<int> sa0;
    for (int k : sa12) {
        if (k < n0) sa0.push_back(3 * k);
    }
    sa0 = counting_sort(sa0, s, 0, max_key);

    // Step 6: merge the sorted sample suffixes and the sorted mod-0 suffixes.
    // Converts an index into s12 back to a text position.
    auto position_of = [&](int k) {
        if (k < n0) return 3 * k + 1;      // mod-1 position
        return 3 * (k - n0) + 2;           // mod-2 position
    };

    vector<int> sa;
    sa.reserve(n);
    int i = 0;           // next index in sa0
    int j = n0 - n1;     // next index in sa12 (skip the dummy, which sorts first)
    while (i < n0 && j < n12) {
        int k = sa12[j];
        int pos12 = position_of(k);
        int pos0 = sa0[i];

        // Compare the two suffixes using characters and known sample ranks:
        // mod-1 vs mod-0: compare (char, rank of next suffix)        - both next are sample
        // mod-2 vs mod-0: compare (char, char, rank of suffix +2)    - both +2 are sample
        bool sample_first;
        if (k < n0) {
            sample_first = pair_leq(s[pos12], s12[k + n0],
                                    s[pos0], s12[pos0 / 3]);
        } else {
            sample_first = triple_leq(s[pos12], s[pos12 + 1], s12[k - n0 + 1],
                                      s[pos0], s[pos0 + 1], s12[pos0 / 3 + n0]);
        }

        if (sample_first) {
            sa.push_back(pos12);
            j++;
        } else {
            sa.push_back(pos0);
            i++;
        }
    }
    // One list is used up: copy the rest of the other one.
    while (i < n0) {
        sa.push_back(sa0[i]);
        i++;
    }
    while (j < n12) {
        sa.push_back(position_of(sa12[j]));
        j++;
    }
    return sa;
}

vector<int> sa_dc3(const vector<int>& text) {
    int n = text.size();

    // Copy the text and pad with three 0s (smaller than every character 1..256).
    vector<int> s(n + 3, 0);
    for (int i = 0; i < n; i++) s[i] = text[i];

    return dc3(s, n, 256);
}
