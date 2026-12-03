// Owner: Sakina
//
// DC3 / Skew suffix-array construction. Input symbols follow sa.h (1..256);
// the algorithm compresses their ranks, appends zero sentinels, sorts sampled
// suffixes recursively, then merges the mod-0 and sampled suffix orders.
#include "sa.h"
#include <limits>
#include <stdexcept>

namespace {

vector<int> skew(const vector<int>& s, int n, int alphabet) {
    if (n == 0) return {};
    if (n == 1) return {0};

    const int n0 = (n + 2) / 3;
    const int n1 = (n + 1) / 3;
    const int n2 = n / 3;
    const int n02 = n0 + n2;

    vector<int> sample;
    sample.reserve(n02 + 3);
    for (int i = 0; i < n + (n0 - n1); ++i)
        if (i % 3 != 0) sample.push_back(i);

    auto counting_sort = [&](const vector<int>& input, int offset) {
        vector<int> count(static_cast<size_t>(alphabet) + 1, 0);
        for (int i : input) ++count[s[i + offset]];
        int sum = 0;
        for (int& c : count) { const int old = c; c = sum; sum += old; }
        vector<int> output(input.size());
        for (int i : input) output[count[s[i + offset]]++] = i;
        return output;
    };

    sample = counting_sort(sample, 2);
    sample = counting_sort(sample, 1);
    sample = counting_sort(sample, 0);

    vector<int> name(static_cast<size_t>(n02) + 3, 0);
    int names = 0, c0 = -1, c1 = -1, c2 = -1;
    for (int p : sample) {
        if (s[p] != c0 || s[p + 1] != c1 || s[p + 2] != c2) {
            ++names; c0 = s[p]; c1 = s[p + 1]; c2 = s[p + 2];
        }
        if (p % 3 == 1) name[p / 3] = names;
        else name[p / 3 + n0] = names;
    }

    vector<int> sa12;
    if (names < n02) {
        sa12 = skew(name, n02, names);
        for (int i = 0; i < n02; ++i) name[sa12[i]] = i + 1;
    } else {
        sa12.resize(n02);
        for (int i = 0; i < n02; ++i) sa12[name[i] - 1] = i;
    }

    vector<int> sa0;
    sa0.reserve(n0);
    for (int p : sa12) if (p < n0) sa0.push_back(3 * p);
    sa0 = counting_sort(sa0, 0);

    auto leq2 = [](int a1, int a2, int b1, int b2) {
        return a1 < b1 || (a1 == b1 && a2 <= b2);
    };
    auto leq3 = [&](int a1, int a2, int a3, int b1, int b2, int b3) {
        return a1 < b1 || (a1 == b1 && leq2(a2, a3, b2, b3));
    };

    vector<int> result;
    result.reserve(n);
    int i = 0, j = n0 - n1;
    for (int k = 0; k < n; ++k) {
        if (j == n02) { result.push_back(sa0[i++]); continue; }
        if (i == n0) {
            const int p = sa12[j++];
            result.push_back(p < n0 ? 3 * p + 1 : 3 * (p - n0) + 2);
            continue;
        }
        const int p = sa12[j];
        const int pos12 = p < n0 ? 3 * p + 1 : 3 * (p - n0) + 2;
        const int pos0 = sa0[i];
        const bool take12 = p < n0
            ? leq2(s[pos12], name[p + n0], s[pos0], name[pos0 / 3])
            : leq3(s[pos12], s[pos12 + 1], name[p - n0 + 1],
                   s[pos0], s[pos0 + 1], name[pos0 / 3 + n0]);
        if (take12) { result.push_back(pos12); ++j; }
        else { result.push_back(pos0); ++i; }
    }
    return result;
}

} // namespace

vector<int> sa_dc3(const vector<int>& text) {
    if (text.size() > static_cast<size_t>(numeric_limits<int>::max() - 3))
        throw length_error("text is too large for int suffix positions");
    if (text.empty()) return {};

    // Input symbols are bytes mapped to 1..256. A small counting pass gives
    // compact positive ranks in O(n + alphabet), reserving 0 for sentinels.
    vector<int> rank(257, 0);
    for (int value : text) {
        if (value < 1 || value > 256)
            throw invalid_argument("sa_dc3 expects input symbols in the range 1..256");
        rank[value] = 1;
    }
    int alphabet = 0;
    for (int value = 1; value <= 256; ++value)
        if (rank[value]) rank[value] = ++alphabet;

    vector<int> s(text.size() + 3, 0);
    for (size_t i = 0; i < text.size(); ++i) s[i] = rank[text[i]];
    return skew(s, static_cast<int>(text.size()), alphabet);
}
