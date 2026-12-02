// Repository: Library3372
// File: library3372/internal/math/ntt64.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/internal/math/ntt64.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_INTERNAL_MATH_NTT64_HPP_
#define LIBRARY3372_LIBRARY3372_INTERNAL_MATH_NTT64_HPP_

#include <bit>

#include "library3372/internal/math/montgomery.hpp"
#include "library3372/internal/math/ntt.hpp"
#include "library3372/math/is_prime.hpp"
#include "library3372/math/primitive_root.hpp"

namespace library3372::internal {

template <long long m> struct NttInfo64 {
  using UInt = unsigned long long;
  static constexpr bool valid = (m >= 2 && is_prime(m));
  static constexpr UInt mod = (UInt)(valid ? m : 3);
  static constexpr bool lazy = (mod < (1ULL << 62));
  static constexpr int rank2 = std::countr_zero(mod - 1);
  static constexpr Montgomery64 mont{mod == 2 ? 3ULL : mod};

  UInt imag = 0;
  UInt iimag = 0;
  UInt step[13][64] = {};
  UInt istep[13][64] = {};

  constexpr NttInfo64() {
    if constexpr (!valid || mod == 2) return;
    UInt root[64] = {};
    UInt iroot[64] = {};
    UInt g = (UInt)primitive_root((long long)mod);
    internal_ntt::init_ntt_tables(mont, mod, g, root, iroot, imag, iimag, step,
                                  istep);
  }
};

template <long long m> inline constexpr NttInfo64<m> ntt_info64{};

template <long long m>
void ntt_forward_prepared64(unsigned long long* dst, int n, int z) {
  internal_ntt::prepare_and_forward<ntt_info64<m>>(
      dst, n, z, [&](bool half_zero) {
        if (half_zero) {
          internal_ntt::scalar_butterfly<ntt_info64<m>, true>(dst, z);
        } else {
          internal_ntt::scalar_butterfly<ntt_info64<m>, false>(dst, z);
        }
      });
}

template <long long m>
unsigned long long finish_ntt_convolution64(unsigned long long* a,
                                            const unsigned long long* b, int z,
                                            bool same_input) {
  if (same_input) {
    internal_ntt::scalar_butterfly_inv<ntt_info64<m>, true>(a, nullptr, z);
  } else {
    internal_ntt::scalar_butterfly_inv<ntt_info64<m>, false>(a, b, z);
  }
  return internal_ntt::finish_ntt_factor<ntt_info64<m>>(z);
}

template <long long m, typename Transform>
void ntt_scale_out64(const unsigned long long* src, int n,
                     unsigned long long factor, Transform&& transform) {
  const auto& mont = ntt_info64<m>.mont;
  for (int i = 0; i < n; ++i) {
    transform(i, mont.mul(src[i], factor));
  }
}

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_MATH_NTT64_HPP_
