// Repository: Library3372
// File: library3372/math/convolution_mod_2_64.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/math/convolution_mod_2_64.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_MOD_2_64_HPP_
#define LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_MOD_2_64_HPP_

#include <concepts>
#include <vector>

#include "library3372/internal/math/convolution_exact.hpp"

namespace library3372 {

// Convolution modulo 2^64 via 5-prime NTT and Garner's CRT reconstruction
// https://en.wikipedia.org/wiki/Chinese_remainder_theorem
template <typename T>
  requires(std::same_as<T, long long> || std::same_as<T, unsigned long long>)
std::vector<T> convolution_mod_2_64(const std::vector<T>& a,
                                    const std::vector<T>& b) {
  constexpr int m0 = 2130706433;
  constexpr int m1 = 2113929217;
  constexpr int m2 = 2013265921;
  constexpr int m3 = 1811939329;
  constexpr int m4 = 1711276033;
  constexpr unsigned long long m0_u64 = (unsigned long long)m0;
  constexpr unsigned long long m01_u64 = m0_u64 * m1;
  constexpr unsigned long long m012_u64 = m01_u64 * m2;
  constexpr unsigned long long m0123_u64 = m012_u64 * m3;

  return internal::convolution_exact<unsigned long long, true, m0, m1, m2, m3,
                                     m4>(a, b, [&](const unsigned int* x) {
    return x[0] + m0_u64 * x[1] + m01_u64 * x[2] + m012_u64 * x[3] +
           m0123_u64 * x[4];
  });
}

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_MOD_2_64_HPP_
