// Repository: Library3372
// File: benchmarks/tree/heavy_light_decomposition_build/generators/forest.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/heavy_light_decomposition_build/generators/forest.cpp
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
  int avg_size = std::atoi(argv[2]);
  int q = std::atoi(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x5be0cd19137e2179ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed =
      library3372::internal::hash_combine(seed, (unsigned long long)avg_size);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  for (int i = 0; i < n; ++i) perm[i] = i;
  std::shuffle(perm.begin(), perm.end(), rng);

  std::vector<std::pair<int, int>> edges;
  std::vector<int> roots;
  std::vector<std::pair<int, int>> comp_ranges;
  std::uniform_int_distribution<int> size_dist(std::max(1, avg_size / 2),
                                               std::max(1, avg_size * 3 / 2));

  int pos = 0;
  while (pos < n) {
    int sz = std::min(n - pos, size_dist(rng));
    roots.push_back(perm[pos]);
    comp_ranges.emplace_back(pos, pos + sz);
    for (int i = 1; i < sz; ++i) {
      int p = (int)(rng() % (unsigned long long)i);
      int u = perm[pos + p];
      int v = perm[pos + i];
      if ((rng() & 1ULL) != 0) std::swap(u, v);
      edges.emplace_back(u, v);
    }
    pos += sz;
  }
  std::shuffle(edges.begin(), edges.end(), rng);
  std::shuffle(roots.begin(), roots.end(), rng);

  std::cout << n << ' ' << edges.size() << ' ' << roots.size() << ' ' << q
            << '\n';
  for (const auto& [u, v] : edges) {
    std::cout << u << ' ' << v << '\n';
  }
  for (int i = 0; i < (int)roots.size(); ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << roots[i];
  }
  std::cout << '\n';
  for (int i = 0; i < q; ++i) {
    int ci = (int)(rng() % (unsigned long long)comp_ranges.size());
    auto [l, r] = comp_ranges[ci];
    int len = r - l;
    int u = perm[l + (int)(rng() % (unsigned long long)len)];
    int v = perm[l + (int)(rng() % (unsigned long long)len)];
    std::cout << u << ' ' << v << '\n';
  }
  return 0;
}
