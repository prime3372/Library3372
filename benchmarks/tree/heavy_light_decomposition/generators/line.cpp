// Repository: Library3372
// File: benchmarks/tree/heavy_light_decomposition/generators/line.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/heavy_light_decomposition/generators/line.cpp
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
  int mid_root = argc >= 4 ? std::atoi(argv[3]) : 0;

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x94d049bb133111ebULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed =
      library3372::internal::hash_combine(seed, (unsigned long long)mid_root);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  for (int i = 0; i < n; ++i) {
    perm[i] = i;
  }
  std::shuffle(perm.begin() + 1, perm.end(), rng);
  if (mid_root != 0 && n > 1) std::swap(perm[0], perm[n / 2]);

  int m = n - 1;
  std::vector<std::pair<int, int>> edges;
  edges.reserve(m);
  for (int i = 0; i < m; ++i) {
    edges.emplace_back(perm[i], perm[i + 1]);
  }
  std::shuffle(edges.begin(), edges.end(), rng);

  constexpr unsigned long long mod = 998244353ULL;
  auto rand_mod = [&]() { return (unsigned int)(rng() % mod); };

  std::cout << n << " " << q << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }

  for (int i = 0; i < n; ++i) {
    std::cout << rand_mod() << " " << rand_mod() << "\n";
  }
  for (int i = 0; i < m; ++i) {
    std::cout << rand_mod() << " " << rand_mod() << "\n";
  }

  for (int i = 0; i < q; ++i) {
    int t = (int)(rng() % 4);
    if (m == 0 && (t == 1 || t == 3)) t = 2;
    if (t == 0) {
      std::cout << "0 " << (int)(rng() % n) << " " << rand_mod() << " "
                << rand_mod() << "\n";
    } else if (t == 1) {
      std::cout << "1 " << (int)(rng() % m) << " " << rand_mod() << " "
                << rand_mod() << "\n";
    } else {
      std::cout << t << " " << (int)(rng() % n) << " " << (int)(rng() % n)
                << " " << rand_mod() << "\n";
    }
  }
  return 0;
}
