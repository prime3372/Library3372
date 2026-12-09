// Repository: Library3372
// File: library3372/math/enumerate_primes_range.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/math/enumerate_primes_range.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_MATH_ENUMERATE_PRIMES_RANGE_HPP_
#define LIBRARY3372_LIBRARY3372_MATH_ENUMERATE_PRIMES_RANGE_HPP_

#include <bit>
#include <cassert>
#include <vector>

#include "library3372/internal/math/prime_sieve.hpp"
#include "library3372/math/is_prime.hpp"
#include "library3372/math/isqrt.hpp"

namespace library3372 {

constexpr std::vector<long long> enumerate_primes_range(long long l,
                                                        long long r) {
  assert(0 <= l && l <= r);
  if (r <= 2 || l == r) return {};
  using U64 = unsigned long long;
  std::vector<long long> res;
  res.reserve(internal::estimate_prime_count((U64)(r - l), (U64)(r - 1)) + 3U);
  if (l <= 2 && 2 < r) res.push_back(2);
  if (l <= 3 && 3 < r) res.push_back(3);
  if (l <= 5 && 5 < r) res.push_back(5);

  const U64 ul = (U64)l < 7ULL ? 7ULL : (U64)l;
  const U64 ur = (U64)r;
  if (ul < ur) {
    const unsigned int limit = (unsigned int)isqrt(ur - 1ULL);
    const bool use_is_prime =
        limit > 1000U && (U64)limit > (ur - ul) * (U64)std::bit_width(ur);
    if (use_is_prime) {
      internal::sieve_primes_wheel30(ul, ur, 1000U, [&](U64 p) {
        if (is_prime((long long)p)) res.push_back((long long)p);
      });
    } else {
      internal::sieve_primes_wheel30(
          ul, ur, limit, [&](U64 p) { res.push_back((long long)p); });
    }
  }
  return res;
}

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_MATH_ENUMERATE_PRIMES_RANGE_HPP_
