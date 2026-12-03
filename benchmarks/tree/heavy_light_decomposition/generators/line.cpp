// Repository: Library3372
// File: benchmarks/tree/heavy_light_decomposition/generators/line.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/heavy_light_decomposition/generators/line.cpp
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
  int mid_root = argc >= 4 ? std::atoi(argv[3]) : 0;
  assert(n >= 1 && q >= 1 && (mid_root == 0 || mid_root == 1));

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0x94d049bb133111ebULL ^ ((unsigned long long)n << 32) ^
                      ((unsigned long long)q << 4) ^
                      (unsigned long long)mid_root);

  std::vector<int> perm(n);
  for (int i = 0; i < n; ++i) {
    perm[i] = i;
  }
  std::shuffle(perm.begin(), perm.end(), rng);

  int m = n - 1;
  std::vector<std::pair<int, int>> edges;
  edges.reserve(m);
  for (int i = 0; i < m; ++i) {
    edges.emplace_back(perm[i], perm[i + 1]);
  }
  std::shuffle(edges.begin(), edges.end(), rng);

  int root = mid_root ? perm[n / 2] : perm[0];
  std::cout << n << " " << m << " " << q << " " << root << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }

  for (int i = 0; i < n; ++i) {
    std::cout << (unsigned int)rng() << " " << (unsigned int)rng() << "\n";
  }
  for (int i = 0; i < m; ++i) {
    std::cout << (unsigned int)rng() << " " << (unsigned int)rng() << "\n";
  }

  for (int i = 0; i < q; ++i) {
    int t = (int)(rng() % 6);
    if (m == 0 && (t == 1 || t == 3)) t = 2;
    if (t == 0) {
      std::cout << "0 " << (int)(rng() % n) << " " << (unsigned int)rng() << " "
                << (unsigned int)rng() << "\n";
    } else if (t == 1) {
      std::cout << "1 " << (int)(rng() % m) << " " << (unsigned int)rng() << " "
                << (unsigned int)rng() << "\n";
    } else if (t == 2 || t == 3) {
      std::cout << t << " " << (int)(rng() % n) << " " << (int)(rng() % n)
                << " " << (unsigned int)rng() << "\n";
    } else {
      std::cout << t << " " << (int)(rng() % n) << "\n";
    }
  }
  return 0;
}
