// Repository: Library3372
// File: benchmarks/graph/lexicographical_topological_sort/generators/random_dag.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/lexicographical_topological_sort/generators/random_dag.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int m = std::atoi(argv[2]);
  int k = std::atoi(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x6b2f91c4e8a03d57ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)k);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  std::iota(perm.begin(), perm.end(), 0);
  std::shuffle(perm.begin(), perm.end(), rng);

  std::cout << n << " " << m << " " << k << "\n";
  for (int i = 0; i < m; ++i) {
    int a = (int)(rng() % (unsigned long long)n);
    int b = (int)(rng() % (unsigned long long)(n - 1));
    if (b >= a) ++b;
    if (a > b) std::swap(a, b);
    std::cout << perm[a] << " " << perm[b] << "\n";
  }
  return 0;
}
