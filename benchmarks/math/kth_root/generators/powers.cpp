// Repository: Library3372
// File: benchmarks/math/kth_root/generators/powers.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/kth_root/generators/powers.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"

namespace {

bool pow_le(unsigned long long base, int k, unsigned long long limit) {
  unsigned __int128 p = 1;
  unsigned __int128 b = base;
  int e = k;
  while (e > 0) {
    if ((e & 1) != 0) {
      p *= b;
      if (p > limit) return false;
    }
    e >>= 1;
    if (e > 0) {
      if (b > limit / b) return false;
      b *= b;
    }
  }
  return true;
}

long long compute_max_base(int k) {
  unsigned long long lo = 1;
  unsigned long long hi = 1ULL << ((63 + k - 1) / k);
  while (lo < hi) {
    unsigned long long mid = lo + ((hi - lo + 1) >> 1);
    if (pow_le(mid, k,
               (unsigned long long)std::numeric_limits<long long>::max())) {
      lo = mid;
    } else {
      hi = mid - 1;
    }
  }
  return (long long)lo;
}

}  // namespace

int main(int, char* argv[]) {
  int q = std::atoi(argv[1]);
  int min_k = std::atoi(argv[2]);
  int max_k = std::atoi(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0xa54ff53a5f1d36f1ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)min_k);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)max_k);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<int> k_dist(min_k, max_k);
  std::uniform_int_distribution<int> offset_dist(-1, 1);

  std::vector<long long> max_bases(max_k + 1, 1);
  for (int k = min_k; k <= max_k; ++k) {
    max_bases[k] = compute_max_base(k);
  }

  std::cout << q << '\n';
  for (int i = 0; i < q; ++i) {
    int k = k_dist(rng);
    std::uniform_int_distribution<long long> base_dist(1, max_bases[k]);
    long long m = base_dist(rng);
    unsigned __int128 p = 1;
    for (int j = 0; j < k; ++j) {
      p *= (unsigned __int128)m;
    }
    long long x = (long long)p + offset_dist(rng);
    if (x < 0) x = 0;
    std::cout << x << ' ' << k << '\n';
  }
  return 0;
}
