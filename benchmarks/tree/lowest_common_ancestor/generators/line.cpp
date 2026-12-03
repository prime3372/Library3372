// Repository: Library3372
// File: benchmarks/tree/lowest_common_ancestor/generators/line.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/lowest_common_ancestor/generators/line.cpp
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
  int mode = (argc >= 4) ? std::atoi(argv[3]) : 0;
  assert(n >= 1 && q >= 1 && 0 <= mode && mode <= 1);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0x94d049bb133111ebULL ^ ((unsigned long long)n << 32) ^
                      ((unsigned long long)q << 1) ^ (unsigned long long)mode);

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

  int root = perm[0];
  std::cout << n << " " << m << " " << q << " " << root << "\n";
  for (const auto& [u, v] : edges) {
    std::cout << u << " " << v << "\n";
  }

  for (int i = 0; i < q; ++i) {
    int t = (mode == 1) ? 0 : (int)(rng() % 6);
    if (t == 0 || t == 2) {
      std::cout << t << " " << (int)(rng() % n) << " " << (int)(rng() % n)
                << "\n";
    } else if (t == 1 || t == 3) {
      std::cout << t << " " << (int)(rng() % n) << " " << (int)(rng() % n)
                << " " << (int)(rng() % n) << "\n";
    } else if (t == 4) {
      std::cout << "4 " << (int)(rng() % n) << " " << (int)(rng() % (n + 1))
                << "\n";
    } else {
      std::cout << "5 " << (int)(rng() % n) << " " << (int)(rng() % n) << " "
                << (int)(rng() % (n + 1)) << "\n";
    }
  }
  return 0;
}
