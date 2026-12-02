#pragma once
// File input/output helpers shared by all programs.
#include <string>
#include <vector>
using namespace std;

// Reads a file exactly as-is (binary mode). Each byte c becomes (unsigned char)c + 1,
// so values are 1..256 and 0 is free for a sentinel.
vector<int> read_text(string path);

// Writes a suffix array as plain text, one index per line.
void write_sa(string path, const vector<int>& sa);

// Reads a suffix array written by write_sa.
vector<int> read_sa(string path);
