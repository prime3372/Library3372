// Repository: Library3372
// File: benchmarks/data_structure/weighted_union_find/generators/deep_tree.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/weighted_union_find/generators/deep_tree.cpp
// Author: prime3372
// License: CC0 1.0 Universal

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

  std::vector<std::pair<int, int>> build_edges;
  build_edges.reserve(n);
  for (int step = 1; step < n; step *= 2) {
    for (int i = 0; i + step < n; i += 2 * step) {
      build_edges.emplace_back(i, i + step);
    }
  }

  unsigned long long seed = 0xbb67ae8584caa73bULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<int> vdist(0, n - 1);
  std::uniform_int_distribution<long long> wdist(-1000000000LL, 1000000000LL);
  std::uniform_int_distribution<int> opdist(0, 99);

  std::cout << n << ' ' << q << '\n';
  int emitted = 0;
  for (const auto& [u, v] : build_edges) {
    if (emitted >= q) break;
    std::cout << "0 " << u << ' ' << v << ' ' << wdist(rng) << '\n';
    ++emitted;
  }

  for (int i = n - 1; i >= 0 && emitted < q; --i) {
    std::cout << "2 " << i << ' ' << 0 << '\n';
    ++emitted;
  }

  while (emitted < q) {
    int p = opdist(rng);
    if (p < 25) {
      std::cout << "1 " << vdist(rng) << ' ' << vdist(rng) << '\n';
    } else if (p < 70) {
      std::cout << "2 " << vdist(rng) << ' ' << vdist(rng) << '\n';
    } else if (p < 82) {
      std::cout << "3 " << vdist(rng) << '\n';
    } else if (p < 95) {
      std::cout << "4 " << vdist(rng) << '\n';
    } else {
      std::cout << "5\n";
    }
    ++emitted;
  }
  return 0;
}
