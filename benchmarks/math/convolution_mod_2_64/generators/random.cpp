// Repository: Library3372
// File: benchmarks/math/convolution_mod_2_64/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/convolution_mod_2_64/generators/random.cpp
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

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0x91e10da5c79e7b1dULL ^ ((unsigned long long)n << 32) ^
                      (unsigned long long)m);

  std::cout << n << ' ' << m << '\n';
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << rng();
  }
  std::cout << '\n';
  for (int i = 0; i < m; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << rng();
  }
  std::cout << '\n';
  return 0;
}
