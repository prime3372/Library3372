// Repository: Library3372
// File: benchmarks/string/z_algorithm/generators/biased.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/z_algorithm/generators/biased.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <random>

int main(int argc, char* argv[]) {
  assert(argc >= 3);
  int n = std::atoi(argv[1]);
  int pct_zero = std::atoi(argv[2]);
  assert(n >= 1 && pct_zero >= 0 && pct_zero <= 100);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0x3c6ef372fe94f82bULL ^ ((unsigned long long)n << 16) ^
                      (unsigned long long)pct_zero);
  std::uniform_int_distribution<int> pct_dist(0, 99);

  std::cout << n << "\n";
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << (pct_dist(rng) < pct_zero ? 0 : 1);
  }
  std::cout << "\n";
  return 0;
}
