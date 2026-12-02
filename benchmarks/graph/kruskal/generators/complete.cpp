// Repository: Library3372
// File: benchmarks/graph/kruskal/generators/complete.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/kruskal/generators/complete.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <random>

int main(int argc, char* argv[]) {
  assert(argc >= 3);
  int n = std::atoi(argv[1]);
  long long max_w = std::atoll(argv[2]);
  assert(n >= 1);
  assert(max_w >= 0);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  long long m = (long long)n * (n - 1) / 2;
  std::mt19937_64 rng(0x9b4e17d28c305fa6ULL ^ ((unsigned long long)n << 32) ^
                      (unsigned long long)max_w);
  std::uniform_int_distribution<long long> wdist(-max_w, max_w);

  std::cout << n << " " << m << "\n";
  for (int u = 0; u < n; ++u) {
    for (int v = u + 1; v < n; ++v) {
      std::cout << u << " " << v << " " << wdist(rng) << "\n";
    }
  }
  return 0;
}
