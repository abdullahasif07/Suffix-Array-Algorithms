// Owner: Abdullah
//
// Usage: ./build/sa_run <naive|pd|dc3|sais> <input> [output]
//
// Read text, record memory after loading, time only the algorithm call with
// chrono::steady_clock, get peak memory with getrusage (ru_maxrss is KB on
// Linux, bytes on macOS), write output if given, print one CSV line:
// algorithm,input,n,time_ms,peak_extra_mb
//
// The input column is the file name only (no folders), e.g. random_s4_n1000.txt
#include "sa.h"
#include "io.h"
#include <sys/resource.h>

// Peak memory (resident set size) used by this process so far, in MB.
static double peak_memory_mb() {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
#ifdef __APPLE__
    return usage.ru_maxrss / (1024.0 * 1024.0);   // macOS: bytes
#else
    return usage.ru_maxrss / 1024.0;              // Linux: kilobytes
#endif
}

static void print_usage() {
    cerr << "usage: ./build/sa_run <naive|pd|dc3|sais> <input> [output]\n";
}

int main(int argc, char** argv) {
    if (argc != 3 && argc != 4) {
        print_usage();
        return 1;
    }
    string algo = argv[1];
    string input_path = argv[2];

    // Pick the algorithm before doing any work, so a typo fails fast.
    vector<int> (*algorithm)(const vector<int>&);
    if (algo == "naive") algorithm = sa_naive;
    else if (algo == "pd") algorithm = sa_prefix_doubling;
    else if (algo == "dc3") algorithm = sa_dc3;
    else if (algo == "sais") algorithm = sa_sais;
    else {
        cerr << "error: unknown algorithm '" << algo << "'\n";
        print_usage();
        return 1;
    }

    vector<int> text = read_text(input_path);
    int n = text.size();

    // Memory baseline: everything used up to now (program + loaded text).
    double memory_before = peak_memory_mb();

    // Time only the algorithm call.
    auto start = chrono::steady_clock::now();
    vector<int> sa = algorithm(text);
    auto end = chrono::steady_clock::now();

    double time_ms = chrono::duration<double, milli>(end - start).count();
    double peak_extra_mb = peak_memory_mb() - memory_before;

    if (argc == 4) write_sa(argv[3], sa);

    // File name only: strip everything up to the last '/'.
    string input_name = input_path.substr(input_path.find_last_of('/') + 1);

    printf("%s,%s,%d,%.3f,%.3f\n", algo.c_str(), input_name.c_str(), n, time_ms, peak_extra_mb);
    return 0;
}
