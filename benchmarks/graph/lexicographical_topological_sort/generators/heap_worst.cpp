// Repository: Library3372
// File: benchmarks/graph/lexicographical_topological_sort/generators/heap_worst.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/lexicographical_topological_sort/generators/heap_worst.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <utility>
#include <vector>

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int k = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  // Two-layer adversarial graph for heap-based topological sort:
  // Half of vertices start in the heap; each popped vertex unlocks a vertex
  // that sifts all the way to the root of the heap.
  int half = n / 2;
  std::vector<std::pair<int, int>> edges;
  edges.reserve(half);
  if (k == 0) {
    for (int i = 0; i < half; ++i) {
      edges.emplace_back(half + i, half - 1 - i);
    }
  } else {
    for (int i = 0; i < half; ++i) {
      edges.emplace_back(half - 1 - i, half + i);
    }
  }

  std::cout << n << " " << (int)edges.size() << " " << k << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }
  return 0;
}
