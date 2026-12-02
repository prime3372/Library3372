// Repository: Library3372
// File: benchmarks/graph/cycle_detection/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/cycle_detection/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <random>

int main(int argc, char* argv[]) {
  assert(argc >= 4);
  int n = std::atoi(argv[1]);
  int m = std::atoi(argv[2]);
  int d = std::atoi(argv[3]);
  assert(n >= 1 && m >= 0 && (d == 0 || d == 1));

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0x243f6a8885a308d3ULL ^ ((unsigned long long)n << 32) ^
                      ((unsigned long long)m << 1) ^ (unsigned long long)d);
  std::uniform_int_distribution<int> vdist(0, n - 1);

  std::cout << n << " " << m << " " << d << "\n";
  for (int i = 0; i < m; ++i) {
    int u = vdist(rng);
    int v = vdist(rng);
    if (n > 1) {
      while (u == v) v = vdist(rng);
    }
    std::cout << u << " " << v << "\n";
  }
  return 0;
}
