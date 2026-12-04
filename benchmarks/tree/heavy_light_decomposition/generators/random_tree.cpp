// Repository: Library3372
// File: benchmarks/tree/heavy_light_decomposition/generators/random_tree.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/heavy_light_decomposition/generators/random_tree.cpp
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

  unsigned long long seed = 0x9e3779b97f4a7c15ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  for (int i = 0; i < n; ++i) {
    perm[i] = i;
  }
  std::shuffle(perm.begin(), perm.end(), rng);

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

  int m = n - 1;
  int root = (int)(rng() % n);
  std::cout << n << " " << m << " " << q << " " << root << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }

  for (int i = 0; i < n; ++i) {
    std::cout << (unsigned int)rng() << " " << (unsigned int)rng() << "\n";
  }
  for (int i = 0; i < m; ++i) {
    std::cout << (unsigned int)rng() << " " << (unsigned int)rng() << "\n";
  }

  for (int i = 0; i < q; ++i) {
    int t = (int)(rng() % 6);
    if (m == 0 && (t == 1 || t == 3)) t = 2;
    if (t == 0) {
      int v = (int)(rng() % n);
      std::cout << "0 " << v << " " << (unsigned int)rng() << " "
                << (unsigned int)rng() << "\n";
    } else if (t == 1) {
      int e = (int)(rng() % m);
      std::cout << "1 " << e << " " << (unsigned int)rng() << " "
                << (unsigned int)rng() << "\n";
    } else if (t == 2 || t == 3) {
      int u = (int)(rng() % n);
      int v = (int)(rng() % n);
      std::cout << t << " " << u << " " << v << " " << (unsigned int)rng()
                << "\n";
    } else {
      int v = (int)(rng() % n);
      std::cout << t << " " << v << "\n";
    }
  }
  return 0;
}
