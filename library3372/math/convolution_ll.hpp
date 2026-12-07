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
  // When |c_k| exceeds floor(m0 * m1 / 2), CRT wraps by a non-zero multiple of
  // m0 * m1. Since m0 * m1 is odd, evaluating A(r) * B(r) == C(r) (mod 2^64)
  // at an odd r detects the wraparound in O(n) without an extra NTT.
  if (!c.empty()) {
    auto eval = [](const std::vector<long long>& v) {
      constexpr unsigned long long r = 1315423911ULL;
      unsigned long long res = 0;
      for (int i = (int)v.size() - 1; i >= 0; --i) {
        res = res * r + (unsigned long long)v[i];
      }
      return res;
    };
    assert(eval(a) * eval(b) == eval(c));
  }
#endif
  return c;
}

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_LL_HPP_
