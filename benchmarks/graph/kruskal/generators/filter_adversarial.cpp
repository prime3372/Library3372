// Repository: Library3372
// File: benchmarks/graph/kruskal/generators/filter_adversarial.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/kruskal/generators/filter_adversarial.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int m = std::atoi(argv[2]);
  int mode = std::atoi(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x9b05688c2b3e6c1fULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);

  std::cout << n << ' ' << m << '\n';
  if (mode == 0) {
    std::uniform_int_distribution<int> vdist(0, n - 1);
    for (int i = 0; i < m; ++i) {
      std::cout << vdist(rng) << ' ' << vdist(rng) << " 0\n";
    }
  } else {
    // Light edges inside a small prefix [0, k) and heavy edges spanning the
    // remaining vertices so Filter-Kruskal filters out almost no heavy edges.
    int k = std::min(2000, n / 4);
    int light_cnt = m / 2;
    std::uniform_int_distribution<int> small_dist(0, k - 1);
    std::uniform_int_distribution<int> large_dist(k, n - 1);
    std::uniform_int_distribution<long long> light_w(-100000000LL, 0LL);
    std::uniform_int_distribution<long long> heavy_w(1LL, 1000000000LL);
    for (int i = 0; i < light_cnt; ++i) {
      std::cout << small_dist(rng) << ' ' << small_dist(rng) << ' '
                << light_w(rng) << '\n';
    }
    for (int i = light_cnt; i < m; ++i) {
      int u = (i - light_cnt == 0) ? 0 : large_dist(rng);
      int v = large_dist(rng);
      std::cout << u << ' ' << v << ' ' << heavy_w(rng) << '\n';
    }
  }
  return 0;
}
