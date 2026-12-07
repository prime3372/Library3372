// Repository: Library3372
// File: library3372/math/convolution_ll.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/math/convolution_ll.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_LL_HPP_
#define LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_LL_HPP_

#include <cassert>
#include <vector>

#include "library3372/internal/debug/debug.hpp"
#include "library3372/internal/math/convolution_exact.hpp"
#include "library3372/internal/random/xorshift.hpp"

namespace library3372 {

// 64-bit integer convolution via 2-prime NTT and Chinese Remainder Theorem
// https://en.wikipedia.org/wiki/Chinese_remainder_theorem
inline std::vector<long long> convolution_ll(const std::vector<long long>& a,
                                             const std::vector<long long>& b) {
  constexpr int m0 = 2130706433;
  constexpr int m1 = 2113929217;
  constexpr unsigned long long m01 = (unsigned long long)m0 * m1;
  constexpr unsigned long long m01_half = m01 >> 1;

  std::vector<long long> c =
      internal::convolution_exact<unsigned long long, false, m0, m1>(
          a, b, [&](const unsigned int* x) {
            unsigned long long val = x[0] + (unsigned long long)m0 * x[1];
            return val > m01_half ? val - m01 : val;
          });
#ifdef LIBRARY3372_INTERNAL_DEBUG
  // Evaluate A(r) * B(r) == C(r) mod (2^61 - 1) at a random r to detect
  // wraparound in both the 2-prime CRT path and the naive 64-bit path.
  if (!c.empty()) {
    constexpr unsigned long long p = (1ULL << 61) - 1;
    static thread_local internal::Xorshift64 rng;
    unsigned long long r = rng() % p;
    auto mul_mod = [](unsigned long long x, unsigned long long y) {
      unsigned __int128 prod = (unsigned __int128)x * y;
      unsigned long long res =
          ((unsigned long long)prod & p) + (unsigned long long)(prod >> 61);
      return res >= p ? res - p : res;
    };
    auto eval = [&](const std::vector<long long>& v) {
      unsigned long long res = 0;
      for (int i = (int)v.size() - 1; i >= 0; --i) {
        unsigned long long u =
            v[i] >= 0 ? (unsigned long long)v[i]
                      : (unsigned long long)(-(unsigned long long)v[i]);
        u %= p;
        if (v[i] < 0 && u != 0) u = p - u;
        res = mul_mod(res, r) + u;
        if (res >= p) res -= p;
      }
      return res;
    };
    assert(mul_mod(eval(a), eval(b)) == eval(c));
  }
#endif
  return c;
}

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_LL_HPP_
