// Repository: Library3372
// File: benchmarks/tree/heavy_light_decomposition/generators/forest.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/heavy_light_decomposition/generators/forest.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int argc, char* argv[]) {
  int n = std::atoi(argv[1]);
  int q = std::atoi(argv[2]);
  int single_root = (argc >= 4) ? std::atoi(argv[3]) : 0;

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x517cc1b727220a95ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed,
                                             (unsigned long long)single_root);
  std::mt19937_64 rng(seed);

  std::vector<int> perm(n);
  for (int i = 0; i < n; ++i) {
    perm[i] = i;
  }
  std::shuffle(perm.begin(), perm.end(), rng);

  // Partition vertices into components of various sizes
  std::vector<std::vector<int>> comps;
  std::vector<int> comp_id(n);
  int idx = 0;
  while (idx < n) {
    int rem = n - idx;
    int sz;
    if (single_root == 1 && comps.empty()) {
      sz = std::max(1, rem / 2);
    } else if (comps.size() < 4 && rem >= 4) {
      sz = std::max(1, rem / 4);
    } else {
      sz = std::min(rem, 1 + (int)(rng() % 16));
    }
    int cid = (int)comps.size();
    for (int k = 0; k < sz; ++k) {
      comp_id[perm[idx + k]] = cid;
    }
    comps.emplace_back(perm.begin() + idx, perm.begin() + idx + sz);
    idx += sz;
  }

  struct RawEdge {
    int u;
    int v;
    int cid;
  };
  std::vector<RawEdge> edges;
  for (int cid = 0; cid < (int)comps.size(); ++cid) {
    const auto& comp = comps[cid];
    for (int i = 1; i < (int)comp.size(); ++i) {
      int p = (int)(rng() % i);
      int u = comp[p];
      int v = comp[i];
      if ((rng() & 1ULL) != 0) std::swap(u, v);
      edges.push_back({u, v, cid});
    }
  }
  std::shuffle(edges.begin(), edges.end(), rng);

  int m = (int)edges.size();
  int root = (single_root == 1) ? comps[0][0] : -1;
  std::cout << n << " " << m << " " << q << " " << root << "\n";
  std::vector<int> root_edges;
  for (int i = 0; i < m; ++i) {
    std::cout << edges[i].u << " " << edges[i].v << "\n";
    if (edges[i].cid == 0) root_edges.push_back(i);
  }

  for (int i = 0; i < n; ++i) {
    std::cout << (unsigned int)rng() << " " << (unsigned int)rng() << "\n";
  }
  for (int i = 0; i < m; ++i) {
    std::cout << (unsigned int)rng() << " " << (unsigned int)rng() << "\n";
  }

  if (single_root == 1) {
    const auto& c0 = comps[0];
    int c0_sz = (int)c0.size();
    int e0_sz = (int)root_edges.size();
    for (int i = 0; i < q; ++i) {
      int t = (int)(rng() % 6);
      if (e0_sz == 0 && (t == 1 || t == 3)) t = 2;
      if (t == 0) {
        std::cout << "0 " << c0[(int)(rng() % c0_sz)] << " "
                  << (unsigned int)rng() << " " << (unsigned int)rng() << "\n";
      } else if (t == 1) {
        std::cout << "1 " << root_edges[(int)(rng() % e0_sz)] << " "
                  << (unsigned int)rng() << " " << (unsigned int)rng() << "\n";
      } else if (t == 2 || t == 3) {
        int u = c0[(int)(rng() % c0_sz)];
        int v = c0[(int)(rng() % c0_sz)];
        std::cout << t << " " << u << " " << v << " " << (unsigned int)rng()
                  << "\n";
      } else {
        std::cout << t << " " << c0[(int)(rng() % c0_sz)] << "\n";
      }
    }
    return 0;
  }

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
      int u = (int)(rng() % n);
      const auto& comp = comps[comp_id[u]];
      int v = comp[(int)(rng() % comp.size())];
      std::cout << t << " " << u << " " << v << " " << (unsigned int)rng()
                << "\n";
    }
  }
  return 0;
}
