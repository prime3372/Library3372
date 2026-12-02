// Repository: Library3372
// File: benchmarks/graph/kruskal/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/kruskal/generators/random.cpp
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
  long long max_w = std::atoll(argv[3]);
  assert(n >= 1);
  assert(m >= 0);
  assert(max_w >= 0);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0x3a6f9c15d824b701ULL ^ ((unsigned long long)n << 32) ^
                      ((unsigned long long)m << 16) ^
                      (unsigned long long)max_w);
  std::uniform_int_distribution<int> vdist(0, n - 1);
  std::uniform_int_distribution<long long> wdist(-max_w, max_w);

  std::cout << n << " " << m << "\n";
  for (int i = 0; i < m; ++i) {
    std::cout << vdist(rng) << " " << vdist(rng) << " " << wdist(rng) << "\n";
  }
  return 0;
}
