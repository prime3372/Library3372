// Repository: Library3372
// File: benchmarks/data_structure/lazy_segment_tree_binary_search/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/lazy_segment_tree_binary_search/generators/random.cpp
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

  constexpr long long max_val = 1000000000LL;
  unsigned long long seed = 0x9e3779b97f4a7c15ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);

  std::uniform_int_distribution<long long> spike_dist(0LL, max_val);
  std::uniform_int_distribution<long long> low_dist(0LL, 10000LL);
  std::uniform_int_distribution<long long> add_dist(-10000LL, 10000LL);
  std::uniform_int_distribution<long long> short_limit_dist(-200000LL,
                                                            200000LL);
  std::uniform_int_distribution<int> bound_dist(0, n);

  auto gen_init = [&]() -> long long {
    if (mode == 2) {
      return low_dist(rng);
    }
    if ((rng() & 255ULL) == 0ULL) return spike_dist(rng);
    return low_dist(rng);
  };

  auto gen_limit = [&]() -> long long {
    if (mode == 2) {
      return short_limit_dist(rng);
    }
    if (mode == 1 || mode == 3 || mode == 4) {
      int shift = (int)(rng() % 30ULL);
      long long offset = (long long)(rng() & ((1ULL << shift) - 1ULL));
      return max_val - offset;
    }
    if ((rng() & 3ULL) == 0ULL) return short_limit_dist(rng);
    int shift = (int)(rng() % 30ULL);
    long long offset = (long long)(rng() & ((1ULL << shift) - 1ULL));
    return max_val - offset;
  };

  std::cout << n << ' ' << q << '\n';
  for (int i = 0; i < n; ++i) {
    std::cout << gen_init() << (i + 1 == n ? '\n' : ' ');
  }

  for (int i = 0; i < q; ++i) {
    int type = 0;
    if (mode == 0) {
      int r = (int)(rng() % 5);
      if (r == 0) {
        type = 0;
      } else if (r < 3) {
        type = 1;
      } else {
        type = 2;
      }
    } else if (mode == 1) {
      int r = (int)(rng() % 5);
      if (r == 0) {
        type = 0;
      } else if (r < 3) {
        type = 1;
      } else {
        type = 2;
      }
    } else if (mode == 2) {
      int r = (int)(rng() % 5);
      if (r == 0) {
        type = 0;
      } else if (r < 3) {
        type = 1;
      } else {
        type = 2;
      }
    } else if (mode == 3) {
      int r = (int)(rng() % 20);
      if (r == 0) {
        type = 0;
      } else if (r <= 10) {
        type = 1;
      } else {
        type = 2;
      }
    } else {
      int r = (int)(rng() % 2);
      if (r == 0) {
        type = 0;
      } else {
        type = ((rng() & 1ULL) == 0ULL) ? 1 : 2;
      }
    }

    if (type == 0) {
      int ql = bound_dist(rng);
      int qr = bound_dist(rng);
      if (ql > qr) std::swap(ql, qr);
      std::cout << "0 " << ql << ' ' << qr << ' ' << add_dist(rng) << '\n';
    } else if (type == 1) {
      int ql = bound_dist(rng);
      if (mode == 1 && (rng() & 1ULL) == 0ULL) {
        ql = (int)(rng() % (unsigned int)std::max(1, n / 4 + 1));
      }
      std::cout << "1 " << ql << ' ' << gen_limit() << '\n';
    } else {
      int qr = bound_dist(rng);
      if (mode == 1 && (rng() & 1ULL) == 0ULL) {
        qr = n - (int)(rng() % (unsigned int)std::max(1, n / 4 + 1));
      }
      std::cout << "2 " << qr << ' ' << gen_limit() << '\n';
    }
  }
  return 0;
}
