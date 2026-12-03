// Repository: Library3372
// File: benchmarks/math/convolution_large/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/convolution_large/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <random>

int main(int argc, char* argv[]) {
  assert(argc >= 3);
  int n = std::atoi(argv[1]);
  int m = std::atoi(argv[2]);
  int mode = argc >= 4 ? std::atoi(argv[3]) : 0;
  assert(n >= 1 && m >= 1 && (mode == 0 || mode == 1));

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0x7c9d4e2a6b1f8035ULL ^ ((unsigned long long)n << 32) ^
                      ((unsigned long long)m << 4) ^ (unsigned long long)mode);
  std::uniform_int_distribution<int> dist(0, 998244352);

  std::cout << n << ' ' << m << '\n';
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << (mode == 1 ? 998244352 : dist(rng));
  }
  std::cout << '\n';
  for (int i = 0; i < m; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << (mode == 1 ? 998244352 : dist(rng));
  }
  std::cout << '\n';
  return 0;
}
