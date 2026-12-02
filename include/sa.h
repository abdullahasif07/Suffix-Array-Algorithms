#pragma once
// Shared declarations for the suffix array construction algorithms.
// (macOS/clang has no <bits/stdc++.h>, so the standard headers are listed explicitly.)
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

// Each function takes the text as values 1..256 (no sentinel) and returns the
// suffix array: length n, 0-indexed, no sentinel entry.
// Example: "cacao" -> 1 3 0 2 4
vector<int> sa_naive(const vector<int>& text);
vector<int> sa_prefix_doubling(const vector<int>& text);
vector<int> sa_dc3(const vector<int>& text);
vector<int> sa_sais(const vector<int>& text);
