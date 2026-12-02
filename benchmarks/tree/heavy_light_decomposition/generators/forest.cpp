// Repository: Library3372
// File: benchmarks/tree/heavy_light_decomposition/generators/forest.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/heavy_light_decomposition/generators/forest.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

int main(int argc, char* argv[]) {
  assert(argc >= 3);
  int n = std::atoi(argv[1]);
  int q = std::atoi(argv[2]);
  assert(n >= 1 && q >= 1);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0x517cc1b727220a95ULL ^ ((unsigned long long)n << 32) ^
                      (unsigned long long)q);

  std::vector<int> perm(n);
  for (int i = 0; i < n; ++i) perm[i] = i;
  std::shuffle(perm.begin(), perm.end(), rng);

  // Partition vertices into components of various sizes
  std::vector<std::vector<int>> comps;
  int idx = 0;
  while (idx < n) {
    int rem = n - idx;
    int sz;
    if (comps.size() < 4 && rem >= 4) {
      sz = std::max(1, rem / 4);
    } else {
      sz = std::min(rem, 1 + (int)(rng() % 16));
    }
    comps.emplace_back(perm.begin() + idx, perm.begin() + idx + sz);
    idx += sz;
  }

  std::vector<std::pair<int, int>> edges;
  for (const auto& comp : comps) {
    for (int i = 1; i < (int)comp.size(); ++i) {
      int p = (int)(rng() % i);
      int u = comp[p];
      int v = comp[i];
      if ((rng() & 1ULL) != 0) std::swap(u, v);
      edges.emplace_back(u, v);
    }
  }
  std::shuffle(edges.begin(), edges.end(), rng);

  int m = (int)edges.size();
  std::cout << n << " " << m << " " << q << " -1\n";
  for (const auto& [u, v] : edges) std::cout << u << " " << v << "\n";

  for (int i = 0; i < n; ++i) {
    std::cout << (unsigned int)rng() << " " << (unsigned int)rng() << "\n";
  }
  for (int i = 0; i < m; ++i) {
    std::cout << (unsigned int)rng() << " " << (unsigned int)rng() << "\n";
  }

  int num_comps = (int)comps.size();
  for (int i = 0; i < q; ++i) {
    int t = (int)(rng() % 4);
    if (m == 0 && (t == 1 || t == 3)) t = 2;
    if (t == 0) {
      std::cout << "0 " << (int)(rng() % n) << " " << (unsigned int)rng() << " "
                << (unsigned int)rng() << "\n";
    } else if (t == 1) {
      std::cout << "1 " << (int)(rng() % m) << " " << (unsigned int)rng() << " "
                << (unsigned int)rng() << "\n";
    } else {
      const auto& comp = comps[(int)(rng() % num_comps)];
      int u = comp[(int)(rng() % comp.size())];
      int v = comp[(int)(rng() % comp.size())];
      std::cout << t << " " << u << " " << v << " " << (unsigned int)rng()
                << "\n";
    }
  }
  return 0;
}
