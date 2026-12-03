// Repository: Library3372
// File: benchmarks/graph/dijkstra/generators/max_heap_killer.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/dijkstra/generators/max_heap_killer.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cassert>
#include <cstdlib>
#include <iostream>

int main(int argc, char* argv[]) {
  assert(argc >= 2);
  int gadgets = std::atoi(argv[1]);
  assert(gadgets >= 1 && gadgets <= 30);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  // Chain of diamond gadgets with shortcut cost 2^(gadgets - 1 - i) listed
  // before the 0-cost 2-edge bypass. Reversing vertex IDs also breaks
  // vertex-first comparators and hardcoded source 0.
  int n = 2 * gadgets + 1;
  int m = 3 * gadgets;
  auto id = [n](int v) { return n - 1 - v; };

  std::cout << n << ' ' << m << ' ' << id(0) << '\n';
  for (int i = 0; i < gadgets; ++i) {
    long long w = 1LL << (gadgets - 1 - i);
    std::cout << id(2 * i) << ' ' << id(2 * i + 2) << ' ' << w << '\n';
    std::cout << id(2 * i) << ' ' << id(2 * i + 1) << " 0\n";
    std::cout << id(2 * i + 1) << ' ' << id(2 * i + 2) << " 0\n";
  }
  return 0;
}
