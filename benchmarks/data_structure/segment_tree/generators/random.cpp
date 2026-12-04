// Repository: Library3372
// File: benchmarks/data_structure/segment_tree/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/segment_tree/generators/random.cpp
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

  constexpr int max_val = 1000000000;
  unsigned long long seed = 0x517cc1b727220a95ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<int> val_dist(0, max_val);
  std::uniform_int_distribution<int> low_dist(0, 10000);
  std::uniform_int_distribution<int> pos_dist(0, n - 1);
  std::uniform_int_distribution<int> bound_dist(0, n);

  auto gen_val = [&]() {
    if (mode == 1) {
      if ((rng() & 255ULL) == 0ULL) return val_dist(rng);
      return low_dist(rng);
    }
    return val_dist(rng);
  };

  auto gen_limit = [&]() {
    if (mode == 1) {
      int shift = (int)(rng() % 30ULL);
      int offset = (int)(rng() & ((1ULL << shift) - 1ULL));
      return std::max(0, max_val - offset);
    }
    return val_dist(rng);
  };

  std::cout << n << ' ' << q << '\n';
  for (int i = 0; i < n; ++i) {
    std::cout << gen_val() << (i + 1 == n ? '\n' : ' ');
  }

  for (int i = 0; i < q; ++i) {
    int type = 0;
    if (mode == 0) {
      int r = (int)(rng() % 10);
      if (r < 3) {
        type = 0;
      } else if (r < 4) {
        type = 1;
      } else if (r < 8) {
        type = 2;
      } else {
        type = (r == 8) ? 3 : 4;
      }
    } else if (mode == 1) {
      int r = (int)(rng() % 5);
      if (r == 0) {
        type = 0;
      } else if (r < 3) {
        type = 3;
      } else {
        type = 4;
      }
    } else if (mode == 2) {
      int r = (int)(rng() % 10);
      if (r < 3) {
        type = 0;
      } else if (r < 4) {
        type = 1;
      } else {
        type = 2;
      }
    } else {
      type = (rng() & 1ULL) == 0ULL ? 0 : 2;
    }

    if (type == 0) {
      std::cout << "0 " << pos_dist(rng) << ' ' << gen_val() << '\n';
    } else if (type == 1) {
      std::cout << "1 " << pos_dist(rng) << '\n';
    } else if (type == 2) {
      int l = 0;
      int r = 0;
      if (mode == 2) {
        int len = (int)(rng() % (unsigned int)std::min(16, n)) + 1;
        l = (int)(rng() % (unsigned int)(n - len + 1));
        r = l + len;
      } else {
        l = bound_dist(rng);
        r = bound_dist(rng);
        if (l > r) std::swap(l, r);
      }
      std::cout << "2 " << l << ' ' << r << '\n';
    } else if (type == 3) {
      std::cout << "3 " << bound_dist(rng) << ' ' << gen_limit() << '\n';
    } else {
      std::cout << "4 " << bound_dist(rng) << ' ' << gen_limit() << '\n';
    }
  }
  return 0;
}
