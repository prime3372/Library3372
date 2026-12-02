// Repository: Library3372
// File: library3372/math/convolution_ll.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/math/convolution_ll.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_LL_HPP_
#define LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_LL_HPP_

#include <vector>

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

  return internal::convolution_exact<unsigned long long, false, m0, m1>(
      a, b, [&](const unsigned int* x) {
        unsigned long long val = x[0] + (unsigned long long)m0 * x[1];
        return val > m01_half ? val - m01 : val;
      });
}

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_LL_HPP_
