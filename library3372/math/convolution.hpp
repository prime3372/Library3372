// Repository: Library3372
// File: library3372/math/convolution.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/math/convolution.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_HPP_
#define LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_HPP_

#include <algorithm>
#include <bit>
#include <cassert>
#include <concepts>
#include <type_traits>
#include <utility>
#include <vector>

#include "library3372/internal/math/ntt.hpp"
#include "library3372/internal/math/ntt64.hpp"
#include "library3372/internal/type_traits/is_integer.hpp"
#include "library3372/math/static_modint.hpp"

namespace library3372 {
namespace internal_convolution {

template <long long m, typename T> unsigned long long normalize_elem64(T v) {
  if constexpr (internal::is_signed_integer_v<T>) {
    if constexpr (sizeof(T) <= sizeof(long long)) {
      long long x = (long long)v % m;
      if (x < 0) x += m;
      return (unsigned long long)x;
    } else {
      long long x = (long long)(v % (__int128)m);
      if (x < 0) x += m;
      return (unsigned long long)x;
    }
  } else if constexpr (sizeof(T) <= sizeof(unsigned long long)) {
    return (unsigned long long)v % (unsigned long long)m;
  } else {
    return (unsigned long long)(v % (unsigned __int128)m);
  }
}

template <long long m, typename OutT, typename UInt> OutT to_out(UInt v) {
  if constexpr (internal::is_integer_v<OutT>) {
    return (OutT)v;
  } else {
    return OutT::raw((unsigned int)v);
  }
}

template <long long m, typename OutT, typename UInt>
std::vector<OutT> convolution_naive(const UInt* a, int n, const UInt* b,
                                    int k) {
  if (n < k) {
    std::swap(a, b);
    std::swap(n, k);
  }
  int len = n + k - 1;
  std::vector<OutT> ans(len);
  UInt mod = (UInt)m;
  constexpr unsigned __int128 limit = (unsigned __int128)1 << 126;
  for (int idx = 0; idx < len; ++idx) {
    int lo = idx >= k - 1 ? idx - k + 1 : 0;
    int hi = idx < n ? idx : n - 1;
    unsigned __int128 sum = 0;
    for (int i = lo; i <= hi; ++i) {
      if constexpr (m <= 2000000000LL) {
        sum += (unsigned long long)a[i] * b[idx - i];
      } else {
        sum += (unsigned __int128)a[i] * b[idx - i];
        if (sum >= limit) sum %= mod;
      }
    }
    ans[idx] = to_out<m, OutT>((UInt)(sum % mod));
  }
  return ans;
}

template <long long m, typename OutT, typename InT>
std::vector<OutT> convolution_impl(const std::vector<InT>& a,
                                   const std::vector<InT>& b) {
  constexpr bool is_32 = (m <= 2000000000LL);
  constexpr int m32 = is_32 ? (int)m : 1;
  using UInt = std::conditional_t<is_32, unsigned int, unsigned long long>;

  if constexpr (is_32) {
    assert(internal::NttInfo<m32>::valid);
  } else {
    assert(internal::NttInfo64<m>::valid);
  }
  if (a.empty() || b.empty()) return {};
  int n = (int)a.size();
  int k = (int)b.size();
  long long s = (long long)n + k - 1;
  constexpr int max_rank2 =
      is_32 ? internal::NttInfo<m32>::rank2 : internal::NttInfo64<m>::rank2;
  assert(s <= (1LL << max_rank2));

  auto fill_vec = [](const std::vector<InT>& v, UInt* dst) {
    int len = (int)v.size();
    for (int i = 0; i < len; ++i) {
      if constexpr (!internal::is_integer_v<InT>) {
        dst[i] = (unsigned int)v[i].val();
      } else if constexpr (is_32) {
        dst[i] = (unsigned int)StaticModInt<m32>(v[i]).val();
      } else {
        dst[i] = normalize_elem64<m>(v[i]);
      }
    }
  };

  bool same_input = (&a == &b);
  if (std::min(n, k) <= internal::ntt_naive_threshold) {
    internal::NttAlignedBufferBase<UInt> raw_a(n);
    internal::NttAlignedBufferBase<UInt> raw_b(same_input ? 0 : k);
    fill_vec(a, raw_a.data);
    if (!same_input) fill_vec(b, raw_b.data);
    return convolution_naive<m, OutT>(raw_a.data, n,
                                      same_input ? raw_a.data : raw_b.data, k);
  }

  int z = (int)std::bit_ceil((unsigned int)s);
  internal::NttAlignedBufferBase<UInt> raw_a(z);
  internal::NttAlignedBufferBase<UInt> raw_b(same_input ? 0 : z);
  auto forward = [&](const std::vector<InT>& v, UInt* dst) {
    fill_vec(v, dst);
    if constexpr (is_32) {
      internal::ntt_forward_prepared<m32>(dst, (int)v.size(), z);
    } else {
      internal::ntt_forward_prepared64<m>(dst, (int)v.size(), z);
    }
  };
  forward(a, raw_a.data);
  if (!same_input) forward(b, raw_b.data);

  std::vector<OutT> res((int)s);
  UInt* pb = same_input ? nullptr : raw_b.data;
  if constexpr (is_32) {
    UInt factor =
        internal::finish_ntt_convolution<m32>(raw_a.data, pb, z, same_input);
    if constexpr (std::same_as<OutT, unsigned int>) {
      internal::ntt_scale_out<m32>(raw_a.data, res.data(), (int)s, factor);
    } else if constexpr (std::same_as<OutT, bool>) {
      internal::ntt_scale_out<m32>(raw_a.data, res.begin(), (int)s, factor,
                                   to_out<m, OutT, UInt>);
    } else {
      internal::ntt_scale_out<m32>(raw_a.data, res.data(), (int)s, factor,
                                   to_out<m, OutT, UInt>);
    }
  } else {
    UInt factor =
        internal::finish_ntt_convolution64<m>(raw_a.data, pb, z, same_input);
    internal::ntt_scale_out64<m>(raw_a.data, (int)s, factor,
                                 [&](int i, UInt v) { res[i] = (OutT)v; });
  }
  return res;
}

}  // namespace internal_convolution

// Discrete convolution modulo m via Number Theoretic Transform (NTT)
// https://en.wikipedia.org/wiki/Number-theoretic_transform
template <int m>
std::vector<StaticModInt<m>> convolution(
    const std::vector<StaticModInt<m>>& a,
    const std::vector<StaticModInt<m>>& b) {
  assert(m <= 2000000000);
  return internal_convolution::convolution_impl<m, StaticModInt<m>>(a, b);
}

template <long long m = 998244353, typename T>
  requires internal::is_integer_v<T>
std::vector<T> convolution(const std::vector<T>& a, const std::vector<T>& b) {
  return internal_convolution::convolution_impl<m, T>(a, b);
}

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_HPP_
