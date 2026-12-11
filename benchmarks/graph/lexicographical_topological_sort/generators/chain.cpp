// Repository: Library3372
// File: benchmarks/graph/lexicographical_topological_sort/generators/chain.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/lexicographical_topological_sort/generators/chain.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int k = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x8d4c17a5e2f903b1ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)k);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  std::iota(perm.begin(), perm.end(), 0);
  std::shuffle(perm.begin(), perm.end(), rng);

  int m = n > 0 ? n - 1 : 0;
  std::cout << n << " " << m << " " << k << "\n";
  for (int i = 0; i < m; ++i) {
    std::cout << perm[i] << " " << perm[i + 1] << "\n";
  }
  return 0;
}
