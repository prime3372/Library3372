// Repository: Library3372
// File: benchmarks/tree/heavy_light_decomposition/generators/caterpillar.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/heavy_light_decomposition/generators/caterpillar.cpp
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

  unsigned long long seed = 0x243f6a8885a308d3ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  for (int i = 0; i < n; ++i) {
    perm[i] = i;
  }
  std::shuffle(perm.begin(), perm.end(), rng);

  int spine = std::max(1, n / 4);
  int m = n - 1;
  std::vector<std::pair<int, int>> edges;
  edges.reserve(m);
  for (int i = 0; i + 1 < spine; ++i) {
    edges.emplace_back(perm[i], perm[i + 1]);
  }
  for (int i = spine; i < n; ++i) {
    int p = (int)(rng() % (unsigned int)spine);
    edges.emplace_back(perm[p], perm[i]);
  }
  std::shuffle(edges.begin(), edges.end(), rng);

  int root = perm[0];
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
    if (t == 0) {
      std::cout << "0 " << (int)(rng() % n) << " " << (unsigned int)rng() << " "
                << (unsigned int)rng() << "\n";
    } else if (t == 1) {
      std::cout << "1 " << (int)(rng() % m) << " " << (unsigned int)rng() << " "
                << (unsigned int)rng() << "\n";
    } else if (t == 2 || t == 3) {
      std::cout << t << " " << (int)(rng() % n) << " " << (int)(rng() % n)
                << " " << (unsigned int)rng() << "\n";
    } else {
      std::cout << t << " " << (int)(rng() % n) << "\n";
    }
  }
  return 0;
}
