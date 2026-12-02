// Repository: Library3372
// File: benchmarks/graph/cycle_detection/generators/long_cycle.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/cycle_detection/generators/long_cycle.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

int main(int argc, char* argv[]) {
  assert(argc >= 3);
  int n = std::atoi(argv[1]);
  int d = std::atoi(argv[2]);
  assert(n >= 2 && (d == 0 || d == 1));

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0xa4093822299f31d0ULL ^ ((unsigned long long)n << 1) ^
                      (unsigned long long)d);
  std::vector<int> perm(n);
  std::iota(perm.begin(), perm.end(), 0);
  std::shuffle(perm.begin(), perm.end(), rng);

  std::vector<std::pair<int, int>> edges;
  edges.reserve(n);
  for (int i = 0; i + 1 < n; ++i) {
    edges.emplace_back(perm[i], perm[i + 1]);
  }
  edges.emplace_back(perm[n - 1], perm[0]);
  std::shuffle(edges.begin(), edges.end(), rng);

  std::cout << n << " " << edges.size() << " " << d << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }
  return 0;
}
