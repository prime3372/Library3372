// Repository: Library3372
// File: benchmarks/string/lcp_array/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/lcp_array/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/string/suffix_array.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int sigma = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x9e3779b97f4a7c15ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)sigma);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<int> dist(0, sigma - 1);

  std::vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    a[i] = dist(rng);
  }
  std::vector<int> sa = library3372::suffix_array(a);

  std::cout << n << "\n";
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << a[i];
  }
  std::cout << "\n";
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << sa[i];
  }
  std::cout << "\n";
  return 0;
}
