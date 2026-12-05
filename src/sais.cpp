// Owner: Abdullah
//
// sa_sais: append sentinel 0, classify L/S types, find LMS positions, induced
// sort, recurse if LMS names aren't unique, remove sentinel before returning.
//
// SA-IS (Nong, Zhang & Chan), O(n).
// Words used below:
//   - S-type position i: suffix i is Smaller than suffix i+1.
//   - L-type position i: suffix i is Larger than suffix i+1.
//   - LMS position i ("leftmost S"): i is S-type and i-1 is L-type.
//   - Bucket: the block of the suffix array holding all suffixes that start with
//     the same character. Buckets are in character order.
// Idea: if we know the correct order of the LMS suffixes, two simple scans
// ("induced sorting") put every other suffix in its correct place.
#include "sa.h"

// First slot of each character's bucket in the suffix array.
static vector<int> bucket_starts(const vector<int>& count) {
    vector<int> start(count.size());
    int sum = 0;
    for (int c = 0; c < (int)count.size(); c++) {
        start[c] = sum;
        sum += count[c];
    }
    return start;
}

// Last slot of each character's bucket in the suffix array.
static vector<int> bucket_ends(const vector<int>& count) {
    vector<int> end(count.size());
    int sum = 0;
    for (int c = 0; c < (int)count.size(); c++) {
        sum += count[c];
        end[c] = sum - 1;
    }
    return end;
}

// Builds the suffix array of s, including the sentinel.
// s must end with a single 0 (the sentinel, smaller than everything else),
// and all values must be in the range 0..alphabet-1.
static vector<int> sais(const vector<int>& s, int alphabet) {
    int n = s.size();
    if (n == 1) return {0};   // only the sentinel

    // Step 1: classify every position as S-type or L-type, scanning right to left.
    // The sentinel is S-type. Equal neighbours copy the type of the next position.
    vector<bool> is_s(n);
    is_s[n - 1] = true;
    for (int i = n - 2; i >= 0; i--) {
        if (s[i] < s[i + 1]) is_s[i] = true;
        else if (s[i] > s[i + 1]) is_s[i] = false;
        else is_s[i] = is_s[i + 1];
    }

    auto is_lms = [&](int i) {
        return i > 0 && is_s[i] && !is_s[i - 1];
    };

    // Step 2: find the LMS positions, in text order.
    vector<int> lms;
    for (int i = 1; i < n; i++) {
        if (is_lms(i)) lms.push_back(i);
    }

    // How many times each character appears (gives the bucket sizes).
    vector<int> count(alphabet, 0);
    for (int c : s) count[c]++;

    vector<int> sa(n);

    // Induced sorting: given the LMS positions in some order, fill in all of sa.
    //   1. put the LMS positions at the ends of their buckets (keeping their order)
    //   2. scan left to right: for each filled slot sa[i], if the position just
    //      before it (sa[i] - 1) is L-type, put it at the front of its bucket
    //   3. scan right to left: if the position sa[i] - 1 is S-type, put it at
    //      the end of its bucket
    auto induced_sort = [&](const vector<int>& lms_order) {
        fill(sa.begin(), sa.end(), -1);

        vector<int> end = bucket_ends(count);
        for (int k = (int)lms_order.size() - 1; k >= 0; k--) {
            int p = lms_order[k];
            sa[end[s[p]]] = p;
            end[s[p]]--;
        }

        vector<int> start = bucket_starts(count);
        for (int i = 0; i < n; i++) {
            int j = sa[i] - 1;
            if (sa[i] > 0 && !is_s[j]) {
                sa[start[s[j]]] = j;
                start[s[j]]++;
            }
        }

        end = bucket_ends(count);
        for (int i = n - 1; i >= 0; i--) {
            int j = sa[i] - 1;
            if (sa[i] > 0 && is_s[j]) {
                sa[end[s[j]]] = j;
                end[s[j]]--;
            }
        }
    };

    // Step 3: induced sort using the LMS positions in text order.
    // This sorts the LMS *substrings* (from one LMS position to the next one)
    // correctly, but not yet the full LMS suffixes.
    induced_sort(lms);

    // Step 4: give each LMS substring a name (0, 1, 2, ...) in sorted order.
    // Equal LMS substrings get equal names.
    // Two LMS substrings are equal if they have the same characters and types
    // all the way up to and including the next LMS position.
    auto lms_substrings_equal = [&](int a, int b) {
        for (int d = 0; ; d++) {
            if (s[a + d] != s[b + d] || is_s[a + d] != is_s[b + d]) return false;
            if (d > 0 && (is_lms(a + d) || is_lms(b + d))) {
                return is_lms(a + d) && is_lms(b + d);   // both substrings end here
            }
        }
    };

    vector<int> name_of(n, -1);
    int name = 0;
    int prev = -1;
    for (int i = 0; i < n; i++) {
        int p = sa[i];
        if (!is_lms(p)) continue;
        if (prev != -1 && !lms_substrings_equal(prev, p)) name++;
        name_of[p] = name;
        prev = p;
    }
    int names = name + 1;

    // Step 5: build the reduced string: the LMS names in text order.
    // It ends with the sentinel's name 0, so it has the same form as s.
    vector<int> reduced;
    for (int p : lms) reduced.push_back(name_of[p]);

    // Step 6: find the correct order of the LMS suffixes.
    vector<int> reduced_sa;
    if (names < (int)reduced.size()) {
        // Some LMS substrings are equal, so the names don't decide the order: recurse.
        reduced_sa = sais(reduced, names);
    } else {
        // All names are different, so each name is already the suffix's rank.
        reduced_sa.assign(reduced.size(), 0);
        for (int k = 0; k < (int)reduced.size(); k++) reduced_sa[reduced[k]] = k;
    }

    // Step 7: induced sort again, this time with the LMS suffixes in their
    // correct order. Now every suffix lands in its correct place.
    vector<int> sorted_lms;
    for (int k : reduced_sa) sorted_lms.push_back(lms[k]);
    induced_sort(sorted_lms);

    return sa;
}

vector<int> sa_sais(const vector<int>& text) {
    int n = text.size();
    if (n == 0) return {};

    // Copy the text and append the sentinel 0 (smaller than every character 1..256).
    vector<int> s(text);
    s.push_back(0);

    // Alphabet is 0..256, so 257 possible values.
    vector<int> sa = sais(s, 257);

    // The sentinel suffix is always first: remove it.
    return vector<int>(sa.begin() + 1, sa.end());
}
