// Owner: Sakina
//
// Usage: ./build/sa_check <input> <sa_file>
// Checks that the suffix array is a permutation of 0..n-1 and is in
// lexicographic order, using the ranks of adjacent suffixes' tails.
#include "sa.h"
#include "io.h"

int main(int argc, char** argv) {
    if (argc != 3) {
        cerr << "usage: ./build/sa_check <input> <sa_file>\n";
        return 2;
    }

    const vector<int> text = read_text(argv[1]);
    const vector<int> sa = read_sa(argv[2]);
    const int n = static_cast<int>(text.size());
    if (static_cast<int>(sa.size()) != n) {
        cerr << "FAIL: expected " << n << " positions, got " << sa.size() << "\n";
        return 1;
    }

    vector<unsigned char> seen(n, 0);
    vector<int> rank(n, 0);
    for (int r = 0; r < n; ++r) {
        const int pos = sa[r];
        if (pos < 0 || pos >= n) {
            cerr << "FAIL: suffix position out of range at rank " << r << ": " << pos << "\n";
            return 1;
        }
        if (seen[pos]) {
            cerr << "FAIL: duplicate suffix position " << pos << "\n";
            return 1;
        }
        seen[pos] = 1;
        rank[pos] = r;
    }

    // If adjacent suffixes have equal first symbols, their tails must appear
    // in the same order. The empty tail sorts before every real suffix. This
    // check does not assume the candidate array is already sorted, and stays
    // linear even for repetitive texts.
    for (int r = 1; r < n; ++r) {
        const int left = sa[r - 1];
        const int right = sa[r];
        if (text[left] > text[right]) {
            cerr << "FAIL: suffixes at positions " << left << " and " << right
                 << " are out of order\n";
            return 1;
        }
        if (text[left] == text[right]) {
            const int left_tail_rank = left + 1 < n ? rank[left + 1] : -1;
            const int right_tail_rank = right + 1 < n ? rank[right + 1] : -1;
            if (left_tail_rank >= right_tail_rank) {
                cerr << "FAIL: suffixes at positions " << left << " and " << right
                     << " are out of order\n";
                return 1;
            }
        }
    }

    cout << "OK\n";
    return 0;
}
