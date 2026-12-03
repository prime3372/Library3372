// Repository: Library3372
// File: benchmarks/tree/lowest_common_ancestor/generators/forest.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/lowest_common_ancestor/generators/forest.cpp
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
  for (int i = 0; i < n; ++i) {
    perm[i] = i;
  }
  std::shuffle(perm.begin(), perm.end(), rng);

  std::vector<std::vector<int>> comps;
  int idx = 0;
  while (idx < n) {
    int rem = n - idx;
    int sz = comps.empty() ? std::max(1, rem / 2)
                           : std::min(rem, 1 + (int)(rng() % 16));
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

  const auto& c0 = comps[0];
  int c0_sz = (int)c0.size();
  int m = (int)edges.size();
  int root = c0[0];
  std::cout << n << " " << m << " " << q << " " << root << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }

  for (int i = 0; i < q; ++i) {
    int t = (int)(rng() % 6);
    int u = c0[(int)(rng() % c0_sz)];
    int v = c0[(int)(rng() % c0_sz)];
    if (t == 0 || t == 2) {
      std::cout << t << " " << u << " " << v << "\n";
    } else if (t == 1 || t == 3) {
      int w = c0[(int)(rng() % c0_sz)];
      std::cout << t << " " << u << " " << v << " " << w << "\n";
    } else if (t == 4) {
      std::cout << "4 " << u << " " << (int)(rng() % (c0_sz + 1)) << "\n";
    } else {
      std::cout << "5 " << u << " " << v << " " << (int)(rng() % (c0_sz + 1))
                << "\n";
    }
  }
  return 0;
}
