// Repository: Library3372
// File: benchmarks/data_structure/lazy_segment_tree/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/lazy_segment_tree/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <utility>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int argc, char* argv[]) {
  int n = std::atoi(argv[1]);
  int q = std::atoi(argv[2]);
  int mode = argc >= 4 ? std::atoi(argv[3]) : 0;

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  constexpr int mod = 998244353;
  unsigned long long seed = 0x3c6ef372fe94f82bULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<int> val_dist(0, mod - 1);
  std::uniform_int_distribution<int> pos_dist(0, n - 1);
  std::uniform_int_distribution<int> bound_dist(0, n);

  std::cout << n << ' ' << q << '\n';
  for (int i = 0; i < n; ++i) {
    std::cout << val_dist(rng) << (i + 1 == n ? '\n' : ' ');
  }

  auto gen_range = [&](int& ql, int& qr) {
    if (mode == 2) {
      int len = (int)(rng() % (unsigned int)std::min(16, n)) + 1;
      ql = (int)(rng() % (unsigned int)(n - len + 1));
      qr = ql + len;
    } else if (mode == 3 && n >= 4) {
      ql = bound_dist(rng) | 1;
      qr = bound_dist(rng) | 1;
      if (ql > n) ql = n - ((n & 1) ? 0 : 1);
      if (qr > n) qr = n - ((n & 1) ? 0 : 1);
      if (ql > qr) std::swap(ql, qr);
    } else {
      ql = bound_dist(rng);
      qr = bound_dist(rng);
      if (ql > qr) std::swap(ql, qr);
    }
  };

  for (int i = 0; i < q; ++i) {
    int type = 0;
    if (mode == 1) {
      type = (rng() & 1ULL) == 0ULL ? 0 : 3;
    } else if (mode == 4) {
      int r = (int)(rng() % 10);
      if (r < 1) {
        type = 0;
      } else if (r < 3) {
        type = 2;
      } else {
        type = 3;
      }
    } else {
      int r = (int)(rng() % 10);
      if (r < 4) {
        type = 0;
      } else if (r < 5) {
        type = 1;
      } else if (r < 6) {
        type = 2;
      } else {
        type = 3;
      }
    }

    if (type == 0) {
      int ql = 0;
      int qr = 0;
      gen_range(ql, qr);
      std::cout << "0 " << ql << ' ' << qr << ' ' << val_dist(rng) << ' '
                << val_dist(rng) << '\n';
    } else if (type == 1) {
      std::cout << "1 " << pos_dist(rng) << ' ' << val_dist(rng) << '\n';
    } else if (type == 2) {
      std::cout << "2 " << pos_dist(rng) << '\n';
    } else {
      int ql = 0;
      int qr = 0;
      gen_range(ql, qr);
      std::cout << "3 " << ql << ' ' << qr << '\n';
    }
  }
  return 0;
}
