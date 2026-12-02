// Repository: Library3372
// File: benchmarks/graph/dijkstra/generators/dial_worst.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/dijkstra/generators/dial_worst.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cassert>
#include <cstdlib>
#include <iostream>

int main(int argc, char* argv[]) {
  assert(argc >= 3);
  int n = std::atoi(argv[1]);
  long long w = std::atoll(argv[2]);
  assert(n >= 2 && w >= 1);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  // Pure path 0 -> 1 -> ... -> n-1 with weight w forces Dial's algorithm
  // to scan (n - 1) * w buckets.
  int m = n - 1;
  std::cout << n << ' ' << m << " 0\n";
  for (int i = 0; i + 1 < n; ++i) {
    std::cout << i << ' ' << (i + 1) << ' ' << w << '\n';
  }
  return 0;
}
