#include "io.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
using namespace std;

vector<int> read_text(string path) {
    ifstream in(path, ios::binary);
    if (!in) {
        cerr << "error: cannot open input file " << path << "\n";
        exit(1);
    }
    string data((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    vector<int> text(data.size());
    for (size_t i = 0; i < data.size(); i++) {
        text[i] = (unsigned char)data[i] + 1;
    }
    return text;
}

void write_sa(string path, const vector<int>& sa) {
    FILE* f = fopen(path.c_str(), "w");
    if (!f) {
        cerr << "error: cannot open output file " << path << "\n";
        exit(1);
    }
    for (int x : sa) fprintf(f, "%d\n", x);
    fclose(f);
}

vector<int> read_sa(string path) {
    ifstream in(path);
    if (!in) {
        cerr << "error: cannot open suffix array file " << path << "\n";
        exit(1);
    }
    vector<int> sa;
    int x;
    while (in >> x) sa.push_back(x);
    return sa;
}
