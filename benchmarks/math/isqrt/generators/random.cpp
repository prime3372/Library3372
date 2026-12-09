// Repository: Library3372
// File: benchmarks/math/isqrt/generators/random.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/isqrt/generators/random.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>
#include <sstream>

#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/internal/io/int128.hpp"

int main(int, char* argv[]) {
  using library3372::internal::operator<<;
  using library3372::internal::operator>>;

  int q = std::atoi(argv[1]);
  unsigned __int128 min_val = 0;
  unsigned __int128 max_val = 0;
  {
    std::istringstream iss(argv[2]);
    iss >> min_val;
  }
  {
    std::istringstream iss(argv[3]);
    iss >> max_val;
  }

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x6a09e667f3bcc908ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)min_val);
  seed = library3372::internal::hash_combine(
      seed, (unsigned long long)(min_val >> 64));
  seed = library3372::internal::hash_combine(seed, (unsigned long long)max_val);
  seed = library3372::internal::hash_combine(
      seed, (unsigned long long)(max_val >> 64));
  std::mt19937_64 rng(seed);

  unsigned __int128 span = max_val - min_val + 1;
  std::cout << q << '\n';
  for (int i = 0; i < q; ++i) {
    unsigned __int128 r = (((unsigned __int128)rng()) << 64) | rng();
    unsigned __int128 val = span == 0 ? r : min_val + r % span;
    std::cout << val << (i + 1 == q ? '\n' : ' ');
  }
  return 0;
}
