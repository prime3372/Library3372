// Repository: Library3372
// File: library3372/internal/math/convolution_garner.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/internal/math/convolution_garner.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_INTERNAL_MATH_CONVOLUTION_GARNER_HPP_
#define LIBRARY3372_LIBRARY3372_INTERNAL_MATH_CONVOLUTION_GARNER_HPP_

#include <bit>
#include <type_traits>

#include "library3372/internal/math/barrett.hpp"
#include "library3372/internal/math/montgomery.hpp"
#include "library3372/internal/math/ntt.hpp"
#include "library3372/internal/type_traits/is_integer.hpp"

namespace library3372::internal {

using U32 = unsigned int;
using U64 = unsigned long long;

template <int... Primes> struct CrtInfo {
  static constexpr int num_primes = sizeof...(Primes);
  static_assert(num_primes >= 1 && num_primes <= 5);
  static constexpr int primes[num_primes] = {Primes...};

  U32 pref[num_primes][num_primes] = {};
  U32 inv_pref_mont[num_primes] = {};
  Montgomery32 monts[num_primes];
  Barrett32 barretts[num_primes];

  constexpr CrtInfo()
      : monts{Montgomery32((U32)Primes)...},
        barretts{Barrett32((U32)Primes)...} {
    for (int j = 0; j < num_primes; ++j) {
      U32 pj = (U32)primes[j];
      pref[0][j] = 1U;
      for (int t = 1; t <= j; ++t) {
        pref[t][j] = (U32)((U64)pref[t - 1][j] * (U32)primes[t - 1] % pj);
      }
      if (j >= 1) {
        inv_pref_mont[j] =
            monts[j].pow(monts[j].to_mont(pref[j][j]), primes[j] - 2);
      }
    }
  }
};

template <int... Primes> inline constexpr CrtInfo<Primes...> crt_info{};

// Multi-prime NTT + Garner's CRT reconstruction (1 <= K <= 5 primes < 2^31)
// https://en.wikipedia.org/wiki/Chinese_remainder_theorem
template <int... Primes, typename SrcA, typename SrcB, typename ReduceFinal>
void convolution_garner(SrcA&& get_a, int n, SrcB&& get_b, int k,
                        bool same_input, ReduceFinal&& reduce_final) {
  constexpr int num_primes = sizeof...(Primes);
  const auto& meta = crt_info<Primes...>;
  int s = n + k - 1;
  int z = (int)std::bit_ceil((U32)s);

  NttAlignedBuffer ra(z);
  NttAlignedBuffer rb(same_input ? 0 : z);
  NttAlignedBuffer bufs[num_primes > 1 ? num_primes - 1 : 1];
  for (int j = 0; j < num_primes - 1; ++j) {
    bufs[j] = NttAlignedBuffer(s);
  }

  auto fill_prime = []<int prime, typename Getter>(Getter&& getter, int len,
                                                   U32* dst) {
    using ValT = std::remove_cvref_t<decltype(getter(0))>;
    for (int i = 0; i < len; ++i) {
      if constexpr (is_signed_integer_v<ValT>) {
        if constexpr (sizeof(ValT) <= sizeof(int)) {
          int r = (int)getter(i) % prime;
          if (r < 0) r += prime;
          dst[i] = (U32)r;
        } else {
          long long r = (long long)getter(i) % prime;
          if (r < 0) r += prime;
          dst[i] = (U32)r;
        }
      } else if constexpr (sizeof(ValT) <= sizeof(U32)) {
        dst[i] = (U32)getter(i) % (U32)prime;
      } else {
        dst[i] = (U32)((U64)getter(i) % (U64)prime);
      }
    }
  };

  int idx = 0;
  auto run_prime = [&]<int prime>(int p_idx) {
    fill_prime.template operator()<prime>(get_a, n, ra.data);
    ntt_forward_prepared<prime>(ra.data, n, z);
    if (!same_input) {
      fill_prime.template operator()<prime>(get_b, k, rb.data);
      ntt_forward_prepared<prime>(rb.data, k, z);
    }
    U32 factor = finish_ntt_convolution<prime>(
        ra.data, same_input ? nullptr : rb.data, z, same_input);
    U32* out = (p_idx == num_primes - 1) ? ra.data : bufs[p_idx].data;
    ntt_scale_out<prime>(ra.data, out, s, factor);
  };
  (run_prime.template operator()<Primes>(idx++), ...);

  for (int i = 0; i < s; ++i) {
    U32 x[num_primes] = {};
    x[0] = (num_primes == 1 ? ra.data[i] : bufs[0].data[i]);
    for (int j = 1; j < num_primes; ++j) {
      U32 rj = (j == num_primes - 1 ? ra.data[i] : bufs[j].data[i]);
      U64 acc = x[0];
      for (int t = 1; t < j; ++t) {
        acc += (U64)meta.pref[t][j] * x[t];
      }
      U32 cur = meta.barretts[j].reduce(acc);
      U32 pj = (U32)meta.primes[j];
      U32 diff = rj >= cur ? rj - cur : rj + pj - cur;
      x[j] = meta.monts[j].mul(diff, meta.inv_pref_mont[j]);
    }
    reduce_final(i, x);
  }
}

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_MATH_CONVOLUTION_GARNER_HPP_
