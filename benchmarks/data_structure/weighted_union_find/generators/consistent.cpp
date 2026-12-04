// Repository: Library3372
// File: benchmarks/data_structure/weighted_union_find/generators/consistent.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/weighted_union_find/generators/consistent.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>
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
  std::uniform_int_distribution<int> vdist(0, n - 1);
  std::uniform_int_distribution<int> opdist(0, 99);

  std::vector<unsigned long long> pot(n);
  for (int i = 0; i < n; ++i) {
    pot[i] = rng();
  }

  std::cout << n << ' ' << q << '\n';
  for (int i = 0; i < q; ++i) {
    int p = opdist(rng);
    if (p < 55) {
      int u = vdist(rng);
      int v = vdist(rng);
      unsigned long long w = pot[v] - pot[u];
      if ((rng() & 15ULL) == 0ULL) w += (rng() | 1ULL);
      std::cout << "0 " << u << ' ' << v << ' ' << (long long)w << '\n';
    } else if (p < 68) {
      std::cout << "1 " << vdist(rng) << ' ' << vdist(rng) << '\n';
    } else if (p < 88) {
      std::cout << "2 " << vdist(rng) << ' ' << vdist(rng) << '\n';
    } else if (p < 93) {
      std::cout << "3 " << vdist(rng) << '\n';
    } else if (p < 98) {
      std::cout << "4 " << vdist(rng) << '\n';
    } else {
      std::cout << "5\n";
    }
  }
  return 0;
}
