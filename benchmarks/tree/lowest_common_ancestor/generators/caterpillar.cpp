// Repository: Library3372
// File: benchmarks/tree/lowest_common_ancestor/generators/caterpillar.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/lowest_common_ancestor/generators/caterpillar.cpp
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

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int q = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x27d4eb2f165667c5ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  for (int i = 0; i < n; ++i) {
    perm[i] = i;
  }
  std::shuffle(perm.begin() + 1, perm.end(), rng);

  int spine = std::max(1, n / 4);
  int m = n - 1;
  std::vector<std::pair<int, int>> edges;
  edges.reserve(m);
  for (int i = 1; i < spine; ++i) {
    edges.emplace_back(perm[i - 1], perm[i]);
  }
  for (int i = spine; i < n; ++i) {
    int p = (int)(rng() % spine);
    edges.emplace_back(perm[p], perm[i]);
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

  for (int i = 0; i < q; ++i) {
    int t = (int)(rng() % 6);
    if (t == 0 || t == 2) {
      std::cout << t << " " << (int)(rng() % n) << " " << (int)(rng() % n)
                << "\n";
    } else if (t == 1 || t == 3) {
      std::cout << t << " " << (int)(rng() % n) << " " << (int)(rng() % n)
                << " " << (int)(rng() % n) << "\n";
    } else if (t == 4) {
      int v = (int)(rng() % n);
      int d = lca.depth(v);
      std::cout << "4 " << v << " "
                << (int)(rng() % (unsigned long long)(d + 1)) << "\n";
    } else {
      int u = (int)(rng() % n);
      int v = (int)(rng() % n);
      int d = lca.dist(u, v);
      std::cout << "5 " << u << " " << v << " "
                << (int)(rng() % (unsigned long long)(d + 1)) << "\n";
    }
  }
  return 0;
}
