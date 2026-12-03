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

using I64 = long long;
using U64 = unsigned long long;

template <I64 m> struct NttInfo64 {
  using UInt = U64;
  static constexpr bool valid = (m >= 2 && is_prime(m));
  static constexpr U64 mod = (U64)(valid ? m : 3);
  static constexpr bool lazy = (mod < (1ULL << 62));
  static constexpr int rank2 = std::countr_zero(mod - 1);
  static constexpr Montgomery64 mont{mod == 2 ? 3ULL : mod};

  U64 imag = 0;
  U64 iimag = 0;
  U64 step[13][64] = {};
  U64 istep[13][64] = {};

  constexpr NttInfo64() {
    if constexpr (!valid || mod == 2) return;
    U64 root[64] = {};
    U64 iroot[64] = {};
    U64 g = (U64)primitive_root((I64)mod);
    internal_ntt::init_ntt_tables(mont, mod, g, root, iroot, imag, iimag, step,
                                  istep);
  }
};

template <I64 m> inline constexpr NttInfo64<m> ntt_info64{};

template <I64 m> void ntt_forward_prepared64(U64* dst, int n, int z) {
  internal_ntt::prepare_and_forward<ntt_info64<m>>(
      dst, n, z, [&](bool half_zero) {
        if (half_zero) {
          internal_ntt::scalar_butterfly<ntt_info64<m>, true>(dst, z);
        } else {
          internal_ntt::scalar_butterfly<ntt_info64<m>, false>(dst, z);
        }
      });
}

template <I64 m>
U64 finish_ntt_convolution64(U64* a, const U64* b, int z, bool same_input) {
  if (same_input) {
    internal_ntt::scalar_butterfly_inv<ntt_info64<m>, true>(a, nullptr, z);
  } else {
    internal_ntt::scalar_butterfly_inv<ntt_info64<m>, false>(a, b, z);
  }
  return internal_ntt::finish_ntt_factor<ntt_info64<m>>(z);
}

template <I64 m, typename Transform>
void ntt_scale_out64(const U64* src, int n, U64 factor, Transform&& transform) {
  const auto& mont = ntt_info64<m>.mont;
  for (int i = 0; i < n; ++i) {
    transform(i, mont.mul(src[i], factor));
  }
}

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_MATH_NTT64_HPP_
