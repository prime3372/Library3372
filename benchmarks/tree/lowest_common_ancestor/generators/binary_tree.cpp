// Repository: Library3372
// File: benchmarks/tree/lowest_common_ancestor/generators/binary_tree.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/lowest_common_ancestor/generators/binary_tree.cpp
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

  unsigned long long seed = 0xbf58476d1ce4e5b9ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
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

  library3372::LowestCommonAncestor lca(n);
  for (const auto& [u, v] : edges) {
    lca.add_edge(u, v);
  }
  lca.build(0);

  std::cout << n << " " << q << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }

  int leaf_l = n / 2;
  for (int i = 0; i < q; ++i) {
    int t = (mode == 1) ? 0 : (int)(rng() % 6);
    int u = perm[leaf_l + (int)(rng() % (n - leaf_l))];
    int v = perm[leaf_l + (int)(rng() % (n - leaf_l))];
    if (t == 0 || t == 2) {
      std::cout << t << " " << u << " " << v << "\n";
    } else if (t == 1) {
      int r = perm[leaf_l + (int)(rng() % (n - leaf_l))];
      std::cout << "1 " << u << " " << v << " " << r << "\n";
    } else if (t == 3) {
      int w = perm[(int)(rng() % std::min(n, 32))];
      std::cout << "3 " << w << " " << u << " " << v << "\n";
    } else if (t == 4) {
      int d = lca.depth(u);
      int k = (int)(rng() % (unsigned long long)(d + 1));
      std::cout << "4 " << u << " " << k << "\n";
    } else {
      int d = lca.dist(u, v);
      int k = (int)(rng() % (unsigned long long)(d + 1));
      std::cout << "5 " << u << " " << v << " " << k << "\n";
    }
  }
  return 0;
}
