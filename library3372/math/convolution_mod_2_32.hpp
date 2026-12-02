// Repository: Library3372
// File: library3372/math/convolution_mod_2_32.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/math/convolution_mod_2_32.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_MOD_2_32_HPP_
#define LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_MOD_2_32_HPP_

#include <concepts>
#include <vector>

#include "library3372/internal/math/convolution_exact.hpp"

namespace library3372 {

// Convolution modulo 2^32 via 3-prime NTT and Garner's CRT reconstruction
// https://en.wikipedia.org/wiki/Chinese_remainder_theorem
template <typename T>
  requires(std::same_as<T, int> || std::same_as<T, unsigned int>)
std::vector<T> convolution_mod_2_32(const std::vector<T>& a,
                                    const std::vector<T>& b) {
  constexpr int m0 = 2130706433;
  constexpr int m1 = 2113929217;
  constexpr int m2 = 2013265921;
  constexpr unsigned int m0_u32 = (unsigned int)m0;
  constexpr unsigned int m01_u32 = (unsigned int)((unsigned long long)m0 * m1);

  return internal::convolution_exact<unsigned int, true, m0, m1, m2>(
      a, b, [&](const unsigned int* x) {
        return x[0] + m0_u32 * x[1] + m01_u32 * x[2];
      });
}

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_MOD_2_32_HPP_
