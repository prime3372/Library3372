// Repository: Library3372
// File: benchmarks/graph/max_flow/generators/unit_adversarial.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/max_flow/generators/unit_adversarial.cpp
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
  int m = std::atoi(argv[2]);
  int mode = std::atoi(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x5be0cd19137e2179ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);

  if (mode == 0) {
    // Deep unit-capacity layered network with long augmenting paths.
    std::vector<std::pair<int, int>> edges;
    edges.reserve(m);
    for (int i = 0; i + 1 < n && (int)edges.size() < m; ++i) {
      edges.emplace_back(i, i + 1);
    }
    std::uniform_int_distribution<int> step_dist(2, 16);
    while ((int)edges.size() < m) {
      int u = (int)(rng() % (unsigned int)(n - 1));
      int v = std::min(n - 1, u + step_dist(rng));
      edges.emplace_back(u, v);
    }
    std::cout << n << ' ' << edges.size() << " 0 " << (n - 1) << '\n';
    for (const auto& [u, v] : edges) {
      std::cout << u << ' ' << v << " 1\n";
    }
  } else {
    // Disconnected s and t on max-constraint graph (F = 0).
    int half = n / 2;
    std::uniform_int_distribution<int> s_dist(0, half - 1);
    std::uniform_int_distribution<int> t_dist(half, n - 1);
    std::uniform_int_distribution<long long> c_dist(1, 1000000000LL);
    std::cout << n << ' ' << m << " 0 " << (n - 1) << '\n';
    for (int i = 0; i < m; ++i) {
      if ((i & 1) == 0) {
        std::cout << s_dist(rng) << ' ' << s_dist(rng) << ' ' << c_dist(rng)
                  << '\n';
      } else {
        std::cout << t_dist(rng) << ' ' << t_dist(rng) << ' ' << c_dist(rng)
                  << '\n';
      }
    }
  }
  return 0;
}
