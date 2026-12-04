// Repository: Library3372
// File: benchmarks/math/primitive_root/generators/adversarial.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/primitive_root/generators/adversarial.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/math/is_prime.hpp"

int main(int, char* argv[]) {
  int q = std::atoi(argv[1]);
  int mode = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x7c9d4e2a6b1f8035ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)q);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)mode);
  std::mt19937_64 rng(seed);

  std::vector<long long> pool;
  if (mode == 0) {
    // Primes p = 2 * q * r + 1 where q, r are ~30-bit primes (worst case for
    // factorize(p - 1)).
    std::uniform_int_distribution<long long> p_dist(1000000000LL, 1500000000LL);
    std::vector<long long> qs;
    while ((int)qs.size() < 256) {
      long long x = p_dist(rng) | 1LL;
      while (!library3372::is_prime(x)) x += 2;
      qs.push_back(x);
    }
    for (int i = 0; (int)pool.size() < 1024 && i < 256; ++i) {
      for (int j = i + 1; (int)pool.size() < 1024 && j < 256; ++j) {
        unsigned __int128 p = (unsigned __int128)2 * qs[i] * qs[j] + 1;
        if (p <= 9223372036854775807ULL &&
            library3372::is_prime((long long)p)) {
          pool.push_back((long long)p);
        }
      }
    }
  } else {
    // Primes with many distinct prime factors of (p - 1) and large smallest
    // primitive root g.
    long long primorial =
        2LL * 3 * 5 * 7 * 11 * 13 * 17 * 19 * 23 * 29 * 31 * 37 * 41;
    // Also include primes p = 2 * k * primorial + 1 and primes where small
    // primes are quadratic residues.
    for (long long k = 1; (int)pool.size() < 256; ++k) {
      unsigned __int128 cand = (unsigned __int128)k * primorial + 1;
      if (cand > 9223372036854775807ULL) break;
      if (library3372::is_prime((long long)cand)) {
        pool.push_back((long long)cand);
      }
    }
    // Primes congruent to 1 mod 8*3*5*7*11*13*17*19*23*29 = 51713339960 (forcing
    // small primes to be quadratic residues or divide p-1).
    constexpr long long step = 51713339960LL;
    for (long long k = 1000000; (int)pool.size() < 512; ++k) {
      unsigned __int128 cand = (unsigned __int128)k * step + 1;
      if (cand > 9223372036854775807ULL) break;
      if (library3372::is_prime((long long)cand)) {
        pool.push_back((long long)cand);
      }
    }
  }

  std::uniform_int_distribution<int> idx_dist(0, (int)pool.size() - 1);
  std::cout << q << '\n';
  for (int i = 0; i < q; ++i) {
    std::cout << pool[idx_dist(rng)] << (i + 1 == q ? '\n' : ' ');
  }
  return 0;
}
