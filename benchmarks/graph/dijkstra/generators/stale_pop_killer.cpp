// Repository: Library3372
// File: benchmarks/graph/dijkstra/generators/stale_pop_killer.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/dijkstra/generators/stale_pop_killer.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cassert>
#include <cstdlib>
#include <iostream>

int main(int argc, char* argv[]) {
  assert(argc >= 4);
  int k = std::atoi(argv[1]);
  int b = std::atoi(argv[2]);
  int d = std::atoi(argv[3]);
  assert(k >= 1 && b >= 1 && d >= 1 && (long long)k * 5000LL <= 1000000000LL);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  // Backbone 0 -> 1 -> ... -> k-1 pushes each hub b times with strictly
  // decreasing distances before any hub is popped. Omitting the stale-pop
  // check forces each hub to scan all d outgoing edges k times.
  int n = k + b + d + 1;
  long long m = (long long)(k - 1) + (long long)k * b + (long long)b * d + 1;
  std::cout << n << ' ' << m << " 0\n";

  for (int i = 0; i + 1 < k; ++i) {
    std::cout << i << ' ' << (i + 1) << " 1\n";
  }
  for (int i = 0; i < k; ++i) {
    long long w = (long long)(k - i) * 5000LL;
    for (int j = 0; j < b; ++j) {
      std::cout << i << ' ' << (k + j) << ' ' << w << '\n';
    }
  }
  for (int j = 0; j < b; ++j) {
    for (int t = 0; t < d; ++t) {
      std::cout << (k + j) << ' ' << (k + b + t) << ' ' << (j + 1) << '\n';
    }
  }
  // Keep the highest RadixHeap bucket non-empty while intermediate buckets
  // prune completely to stale entries.
  std::cout << "0 " << (k + b + d) << " 1000000000\n";
  return 0;
}
