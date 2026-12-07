// Repository: Library3372
// File: benchmarks/tree/heavy_light_decomposition/generators/binary_tree.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/heavy_light_decomposition/generators/binary_tree.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int q = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0xbf58476d1ce4e5b9ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  for (int i = 0; i < n; ++i) {
    perm[i] = i;
  }
  std::shuffle(perm.begin() + 1, perm.end(), rng);

  int m = n - 1;
  std::vector<std::pair<int, int>> edges;
  edges.reserve(m);
  for (int i = 1; i < n; ++i) {
    int p = (i - 1) >> 1;
    edges.emplace_back(perm[p], perm[i]);
  }
  std::shuffle(edges.begin(), edges.end(), rng);

  constexpr unsigned long long mod = 998244353ULL;
  auto rand_mod = [&]() { return (unsigned int)(rng() % mod); };

  std::cout << n << " " << q << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }

  for (int i = 0; i < n; ++i) {
    std::cout << rand_mod() << " " << rand_mod() << "\n";
  }
  for (int i = 0; i < m; ++i) {
    std::cout << rand_mod() << " " << rand_mod() << "\n";
  }

  int leaf_l = n / 2;
  for (int i = 0; i < q; ++i) {
    int r = (int)(rng() % 8);
    if (r == 0) {
      std::cout << "0 " << (int)(rng() % n) << " " << rand_mod() << " "
                << rand_mod() << "\n";
    } else if (r == 1 && m > 0) {
      std::cout << "1 " << (int)(rng() % m) << " " << rand_mod() << " "
                << rand_mod() << "\n";
    } else {
      int u = perm[leaf_l + (int)(rng() % (n - leaf_l))];
      int v = perm[leaf_l + (int)(rng() % (n - leaf_l))];
      int t = (m > 0 && (r & 1) != 0) ? 3 : 2;
      std::cout << t << " " << u << " " << v << " " << rand_mod() << "\n";
    }
  }
  return 0;
}
