// Repository: Library3372
// File: benchmarks/math/enumerate_divisors/generators/highly_composite.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/enumerate_divisors/generators/highly_composite.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int q = std::atoi(argv[1]);
  int mode = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x8e4b7d21c509f3a6ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);

  static constexpr long long hcn_32[] = {
      2095133040LL, 1396755360LL, 1470268800LL, 1745944200LL, 1837836000LL,
      1862340480LL, 1715313600LL, 1102701600LL, 1163962800LL, 1286485200LL,
  };
  static constexpr long long hcn_64[] = {
      9200527969062830400LL, 8976124847866176000LL, 6133685312708553600LL,
      6732093635899632000LL, 7667106640885692000LL, 7886166830625283200LL,
      8228114443877328000LL, 8762407589583648000LL, 7405302999489595200LL,
      8078512363079558400LL,
  };

  const long long* table = (mode == 0) ? hcn_32 : hcn_64;
  std::uniform_int_distribution<int> dist(0, 9);

  std::cout << q << '\n';
  for (int i = 0; i < q; ++i) {
    std::cout << table[dist(rng)] << (i + 1 == q ? '\n' : ' ');
  }
  return 0;
}
