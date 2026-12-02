// Owner: Abdullah
//
// Usage: ./build/sa_run <naive|pd|dc3|sais> <input> [output]
//
// Read text, record memory after loading, time only the algorithm call with
// chrono::steady_clock, get peak memory with getrusage (ru_maxrss is KB on
// Linux, bytes on macOS), write output if given, print one CSV line:
// algorithm,input,n,time_ms,peak_extra_mb
//
// TODO: implement.
#include "sa.h"
#include "io.h"
#include <sys/resource.h>

int main(int argc, char** argv) {
    cout << "not implemented yet" << endl;
    return 0;
}
