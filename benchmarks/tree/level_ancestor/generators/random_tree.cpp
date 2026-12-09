// Repository: Library3372
// File: benchmarks/tree/level_ancestor/generators/random_tree.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/level_ancestor/generators/random_tree.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/tree/lowest_common_ancestor.hpp"

int main(int argc, char* argv[]) {
  int n = std::atoi(argv[1]);
  int q = std::atoi(argv[2]);
  int mode = (argc >= 4) ? std::atoi(argv[3]) : 0;

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x9e3779b97f4a7c15ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  for (int i = 0; i < n; ++i) {
    perm[i] = i;
  }
  std::shuffle(perm.begin() + 1, perm.end(), rng);

  std::vector<std::pair<int, int>> edges;
  edges.reserve(n - 1);
  for (int i = 1; i < n; ++i) {
    int p = (int)(rng() % i);
    int u = perm[p];
    int v = perm[i];
    if ((rng() & 1ULL) != 0) std::swap(u, v);
    edges.emplace_back(u, v);
  }
  std::shuffle(edges.begin(), edges.end(), rng);

  library3372::LowestCommonAncestor lca(n);
  for (const auto& [u, v] : edges) {
    lca.add_edge(u, v);
  }
  lca.build(0);

  std::cout << n << " " << q << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }

  int k_lim = std::min(n, 40) + 1;
  for (int i = 0; i < q; ++i) {
    int t = (mode == 1) ? 0 : ((mode == 2) ? 1 : (int)(rng() & 1ULL));
    if (t == 0) {
      int v = (int)(rng() % n);
      int d = lca.depth(v);
      int lim = ((rng() & 3ULL) == 0) ? (d + 1) : std::min(d + 1, k_lim);
      int k = (int)(rng() % (unsigned long long)lim);
      std::cout << "0 " << v << " " << k << "\n";
    } else {
      int u = (int)(rng() % n);
      int v = (int)(rng() % n);
      int d = lca.dist(u, v);
      int lim = ((rng() & 3ULL) == 0) ? (d + 1) : std::min(d + 1, k_lim);
      int k = (int)(rng() % (unsigned long long)lim);
      std::cout << "1 " << u << " " << v << " " << k << "\n";
    }
  }
  return 0;
}
