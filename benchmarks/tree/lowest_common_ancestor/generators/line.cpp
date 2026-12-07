// Repository: Library3372
// File: benchmarks/tree/lowest_common_ancestor/generators/line.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/lowest_common_ancestor/generators/line.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int argc, char* argv[]) {
  int n = std::atoi(argv[1]);
  int q = std::atoi(argv[2]);
  int mode = (argc >= 4) ? std::atoi(argv[3]) : 0;

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x94d049bb133111ebULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  for (int i = 0; i < n; ++i) {
    perm[i] = i;
  }
  std::shuffle(perm.begin() + 1, perm.end(), rng);

  std::vector<int> depth(n);
  for (int i = 0; i < n; ++i) {
    depth[perm[i]] = i;
  }

  int m = n - 1;
  std::vector<std::pair<int, int>> edges;
  edges.reserve(m);
  for (int i = 0; i < m; ++i) {
    edges.emplace_back(perm[i], perm[i + 1]);
  }
  std::shuffle(edges.begin(), edges.end(), rng);

  std::cout << n << " " << q << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }

  for (int i = 0; i < q; ++i) {
    int t = (mode == 1) ? 0 : (int)(rng() % 6);
    if (t == 0 || t == 2) {
      std::cout << t << " " << (int)(rng() % n) << " " << (int)(rng() % n)
                << "\n";
    } else if (t == 1 || t == 3) {
      std::cout << t << " " << (int)(rng() % n) << " " << (int)(rng() % n)
                << " " << (int)(rng() % n) << "\n";
    } else if (t == 4) {
      int v = (int)(rng() % n);
      int d = depth[v];
      std::cout << "4 " << v << " "
                << (int)(rng() % (unsigned long long)(d + 1)) << "\n";
    } else {
      int u = (int)(rng() % n);
      int v = (int)(rng() % n);
      int d = std::abs(depth[u] - depth[v]);
      std::cout << "5 " << u << " " << v << " "
                << (int)(rng() % (unsigned long long)(d + 1)) << "\n";
    }
  }
  return 0;
}
