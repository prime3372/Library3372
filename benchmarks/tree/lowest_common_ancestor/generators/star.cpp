// Repository: Library3372
// File: benchmarks/tree/lowest_common_ancestor/generators/star.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/lowest_common_ancestor/generators/star.cpp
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

  unsigned long long seed = 0x5be0cd19137e2179ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  std::mt19937_64 rng(seed);
  std::vector<int> perm(n);
  for (int i = 0; i < n; ++i) {
    perm[i] = i;
  }
  std::shuffle(perm.begin(), perm.end(), rng);

  int m = n - 1;
  std::vector<std::pair<int, int>> edges;
  edges.reserve(m);
  for (int i = 1; i < n; ++i) {
    edges.emplace_back(perm[0], perm[i]);
  }
  std::shuffle(edges.begin(), edges.end(), rng);

  int root = perm[0];
  std::cout << n << " " << m << " " << q << " " << root << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }

  std::uniform_int_distribution<int> vdist(0, n - 1);
  for (int i = 0; i < q; ++i) {
    int t = (int)(rng() % 6);
    if (t == 0 || t == 2) {
      std::cout << t << " " << vdist(rng) << " " << vdist(rng) << "\n";
    } else if (t == 1 || t == 3) {
      std::cout << t << " " << vdist(rng) << " " << vdist(rng) << " "
                << vdist(rng) << "\n";
    } else if (t == 4) {
      std::cout << "4 " << vdist(rng) << " " << (int)(rng() % 3ULL) << "\n";
    } else {
      std::cout << "5 " << vdist(rng) << " " << vdist(rng) << " "
                << (int)(rng() % 4ULL) << "\n";
    }
  }
  return 0;
}
