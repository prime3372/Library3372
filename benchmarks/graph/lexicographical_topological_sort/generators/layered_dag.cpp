// Repository: Library3372
// File: benchmarks/graph/lexicographical_topological_sort/generators/layered_dag.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/lexicographical_topological_sort/generators/layered_dag.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int m = std::atoi(argv[2]);
  int k = std::atoi(argv[3]);
  int layers = std::atoi(argv[4]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x3e9a54b2c71f8d60ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)k);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)layers);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  std::iota(perm.begin(), perm.end(), 0);
  std::shuffle(perm.begin(), perm.end(), rng);

  std::vector<int> layer_start(layers + 1, 0);
  for (int i = 0; i < layers; ++i) {
    int sz = n / layers + (i < n % layers ? 1 : 0);
    layer_start[i + 1] = layer_start[i] + sz;
  }

  std::cout << n << " " << m << " " << k << "\n";
  for (int i = 0; i < m; ++i) {
    int l = (int)(rng() % (unsigned long long)(layers - 1));
    int u_idx =
        layer_start[l] + (int)(rng() % (unsigned long long)(layer_start[l + 1] -
                                                            layer_start[l]));
    int v_idx = layer_start[l + 1] +
                (int)(rng() % (unsigned long long)(layer_start[l + 2] -
                                                   layer_start[l + 1]));
    std::cout << perm[u_idx] << " " << perm[v_idx] << "\n";
  }
  return 0;
}
