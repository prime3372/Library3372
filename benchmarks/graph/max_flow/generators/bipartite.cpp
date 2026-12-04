// Repository: Library3372
// File: benchmarks/graph/max_flow/generators/bipartite.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/max_flow/generators/bipartite.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int l = std::atoi(argv[1]);
  int r = std::atoi(argv[2]);
  int m = std::atoi(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = l + r + 2;
  int s = 0;
  int t = n - 1;
  int total_m = l + r + m;

  unsigned long long seed = 0x13198a2e03707344ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)l);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)r);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<int> ldist(1, l);
  std::uniform_int_distribution<int> rdist(l + 1, l + r);

  std::cout << n << ' ' << total_m << ' ' << s << ' ' << t << '\n';
  for (int i = 1; i <= l; ++i) {
    std::cout << s << ' ' << i << " 1\n";
  }
  for (int i = l + 1; i <= l + r; ++i) {
    std::cout << i << ' ' << t << " 1\n";
  }
  for (int i = 0; i < m; ++i) {
    std::cout << ldist(rng) << ' ' << rdist(rng) << " 1\n";
  }
  return 0;
}
