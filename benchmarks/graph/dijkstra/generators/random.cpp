// Repository: Library3372
// File: benchmarks/graph/dijkstra/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/dijkstra/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <random>

int main(int argc, char* argv[]) {
  assert(argc >= 4);
  int n = std::atoi(argv[1]);
  int m = std::atoi(argv[2]);
  long long max_cost = std::atoll(argv[3]);
  assert(n >= 1 && m >= 0 && max_cost >= 0);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0x517cc1b727220a95ULL ^ ((unsigned long long)n << 32) ^
                      ((unsigned long long)m << 12) ^
                      (unsigned long long)max_cost);
  std::uniform_int_distribution<int> vdist(0, n - 1);
  std::uniform_int_distribution<long long> cdist(0, max_cost);

  std::cout << n << ' ' << m << " 0\n";
  for (int i = 0; i < m; ++i) {
    int u = vdist(rng);
    int v = vdist(rng);
    long long c = cdist(rng);
    std::cout << u << ' ' << v << ' ' << c << '\n';
  }
  return 0;
}
