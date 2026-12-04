// Repository: Library3372
// File: benchmarks/data_structure/dual_fenwick_tree/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/dual_fenwick_tree/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <utility>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int q = std::atoi(argv[2]);
  int mode = std::atoi(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x9b05688c2b3e6c1fULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<long long> val_dist(-1000000000, 1000000000);
  std::uniform_int_distribution<int> pos_dist(0, n - 1);
  std::uniform_int_distribution<int> bound_dist(0, n);

  std::cout << n << ' ' << q << '\n';
  for (int i = 0; i < n; ++i) {
    std::cout << val_dist(rng) << (i + 1 == n ? '\n' : ' ');
  }

  for (int i = 0; i < q; ++i) {
    int r = (int)(rng() % 10);
    if (mode == 2) {
      if ((rng() & 1ULL) == 0ULL) {
        int ql = bound_dist(rng);
        int qr = bound_dist(rng);
        if (ql > qr) std::swap(ql, qr);
        std::cout << "0 " << ql << ' ' << qr << ' ' << val_dist(rng) << '\n';
      } else {
        std::cout << "2 " << pos_dist(rng) << '\n';
      }
    } else if (mode == 3) {
      if (r < 4) {
        int span = std::min(32, n);
        int ql = (int)(rng() % (unsigned int)span);
        int qr = n - 1 - (int)(rng() % (unsigned int)std::min(32, n - ql));
        if (ql > qr) std::swap(ql, qr);
        std::cout << "0 " << ql << ' ' << qr << ' ' << val_dist(rng) << '\n';
      } else if (r < 5) {
        std::cout << "1 " << pos_dist(rng) << ' ' << val_dist(rng) << '\n';
      } else {
        int p = (n >= 2 && (rng() & 1ULL) == 0ULL) ? n - 2 : pos_dist(rng);
        std::cout << "2 " << p << '\n';
      }
    } else if (r < 4) {
      int ql = 0;
      int qr = 0;
      if (mode == 0) {
        ql = bound_dist(rng);
        qr = bound_dist(rng);
        if (ql > qr) std::swap(ql, qr);
      } else {
        int len = (int)(rng() % (unsigned int)std::min(16, n)) + 1;
        ql = (int)(rng() % (unsigned int)(n - len + 1));
        qr = ql + len;
      }
      std::cout << "0 " << ql << ' ' << qr << ' ' << val_dist(rng) << '\n';
    } else if (r < 5) {
      std::cout << "1 " << pos_dist(rng) << ' ' << val_dist(rng) << '\n';
    } else {
      std::cout << "2 " << pos_dist(rng) << '\n';
    }
  }
  return 0;
}
