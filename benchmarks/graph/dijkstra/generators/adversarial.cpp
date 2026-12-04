// Repository: Library3372
// File: benchmarks/graph/dijkstra/generators/adversarial.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/dijkstra/generators/adversarial.cpp
// Author: prime3372
// License: CC0 1.0 Universal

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

  unsigned long long seed = 0x3c6ef372fe94f82bULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);

  std::cout << n << ' ' << m << " 0\n";
  if (mode == 0) {
    // Source 0 reaches only a tiny component; remaining vertices hold a dense
    // high-weight graph so RadixHeap allocation pays overhead with 0 relaxations.
    std::uniform_int_distribution<int> vdist(10, n - 1);
    std::uniform_int_distribution<long long> cdist(1, 1000000000LL);
    for (int i = 0; i < 9; ++i) {
      std::cout << i << ' ' << (i + 1) << ' ' << cdist(rng) << '\n';
    }
    for (int i = 9; i < m; ++i) {
      std::cout << vdist(rng) << ' ' << vdist(rng) << ' ' << cdist(rng) << '\n';
    }
  } else {
    // Long max-weight chain plus dense edges with max_cost=256 to trigger Dial
    // near its threshold while forcing a full (n - 1) * 256 bucket scan.
    for (int i = 0; i + 1 < n; ++i) {
      std::cout << i << ' ' << (i + 1) << " 256\n";
    }
    std::uniform_int_distribution<int> vdist(1, n - 1);
    std::uniform_int_distribution<int> cdist(128, 256);
    for (int i = n - 1; i < m; ++i) {
      int u = vdist(rng);
      int v = vdist(rng);
      if (u > v) std::swap(u, v);
      std::cout << u << ' ' << v << ' ' << cdist(rng) << '\n';
    }
  }
  return 0;
}
