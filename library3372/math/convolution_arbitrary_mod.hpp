// Repository: Library3372
// File: library3372/math/convolution_arbitrary_mod.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/math/convolution_arbitrary_mod.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_ARBITRARY_MOD_HPP_
#define LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_ARBITRARY_MOD_HPP_

#include <algorithm>
#include <cassert>
#include <concepts>
#include <type_traits>
#include <utility>
#include <vector>

#include "library3372/internal/math/barrett.hpp"
#include "library3372/internal/math/convolution_garner.hpp"
#include "library3372/internal/math/ntt.hpp"
#include "library3372/internal/type_traits/is_integer.hpp"
#include "library3372/math/dynamic_modint.hpp"
#include "library3372/math/static_modint.hpp"

namespace library3372 {
namespace internal_convolution_arbitrary_mod {

using U32 = unsigned int;
using I64 = long long;
using U64 = unsigned long long;
using U128 = unsigned __int128;

template <typename T>
U32 normalize_elem32(T v, const internal::Barrett32& barrett) {
  if constexpr (internal::is_signed_integer_v<T>) {
    if constexpr (sizeof(T) <= sizeof(I64)) {
      I64 x = (I64)v;
      if (x >= 0) return barrett.reduce((U64)x);
      U32 r = barrett.reduce(0ULL - (U64)x);
      return r == 0 ? 0U : barrett.mod() - r;
    } else {
      int m = (int)barrett.mod();
      int x = (int)(v % (__int128)m);
      if (x < 0) x += m;
      return (U32)x;
    }
  } else if constexpr (sizeof(T) <= sizeof(U64)) {
    return barrett.reduce((U64)v);
  } else {
    return (U32)(v % (U128)barrett.mod());
  }
}

template <typename T> U64 normalize_elem64(T v, I64 mod) {
  if constexpr (internal::is_signed_integer_v<T>) {
    if constexpr (sizeof(T) <= sizeof(I64)) {
      I64 x = (I64)v;
      if (x >= 0 && x < mod) return (U64)x;
      x %= mod;
      if (x < 0) x += mod;
      return (U64)x;
    } else {
      I64 x = (I64)(v % (__int128)mod);
      if (x < 0) x += mod;
      return (U64)x;
    }
  } else if constexpr (sizeof(T) <= sizeof(U64)) {
    U64 x = (U64)v;
    return x < (U64)mod ? x : x % (U64)mod;
  } else {
    return (U64)(v % (U128)mod);
  }
}

template <typename OutT, typename ElemT, typename ToOut>
std::vector<OutT> convolution_naive32(const ElemT* pa, int n, const ElemT* pb,
                                      int k, const internal::Barrett32& barrett,
                                      ToOut to_out) {
  if (n < k) {
    std::swap(pa, pb);
    std::swap(n, k);
  }
  int len = n + k - 1;
  std::vector<OutT> ans(len);
  if (len <= 2048) {
    std::vector<U64> acc(len, 0);
    int cnt = 0;
    for (int i = 0; i < k; ++i) {
      U64 bi;
      if constexpr (std::same_as<std::remove_cv_t<ElemT>, U32>) {
        bi = pb[i];
      } else {
        bi = (U32)pb[i].val();
      }
      U64* dst = acc.data() + i;
      for (int j = 0; j < n; ++j) {
        if constexpr (std::same_as<std::remove_cv_t<ElemT>, U32>) {
          dst[j] += bi * pa[j];
        } else {
          dst[j] += bi * (U32)pa[j].val();
        }
      }
      if (++cnt == 3) {
        int end = i + n;
        for (int idx = i - 2; idx < end; ++idx) {
          acc[idx] = barrett.reduce(acc[idx]);
        }
        cnt = 0;
      }
    }
    for (int idx = 0; idx < len; ++idx) {
      ans[idx] = to_out(barrett.reduce(acc[idx]));
    }
    return ans;
  }
  for (int idx = 0; idx < len; ++idx) {
    int lo = idx >= k - 1 ? idx - k + 1 : 0;
    int hi = idx < n ? idx : n - 1;
    U64 sum = 0;
    int cnt = 0;
    for (int i = lo; i <= hi; ++i) {
      if constexpr (std::same_as<std::remove_cv_t<ElemT>, U32>) {
        sum += (U64)pa[i] * pb[idx - i];
      } else {
        sum += (U64)(U32)pa[i].val() * (U32)pb[idx - i].val();
      }
      if (++cnt == 4) {
        sum = barrett.reduce(sum);
        cnt = 0;
      }
    }
    ans[idx] = to_out(cnt == 0 ? (U32)sum : barrett.reduce(sum));
  }
  return ans;
}

template <typename T>
std::vector<T> convolution_naive64(const U64* pa, int n, const U64* pb, int k,
                                   U64 mod) {
  if (n < k) {
    std::swap(pa, pb);
    std::swap(n, k);
  }
  int len = n + k - 1;
  std::vector<T> ans(len);
  constexpr U128 limit = (U128)1 << 126;
  for (int idx = 0; idx < len; ++idx) {
    int lo = idx >= k - 1 ? idx - k + 1 : 0;
    int hi = idx < n ? idx : n - 1;
    U128 sum = 0;
    for (int i = lo; i <= hi; ++i) {
      sum += (U128)pa[i] * pb[idx - i];
      if (sum >= limit) sum %= mod;
    }
    ans[idx] = (T)(U64)(sum % mod);
  }
  return ans;
}

template <int MaxLog, int P0, int P1, int P2, typename T>
std::vector<T> convolution_32_impl(const std::vector<T>& a,
                                   const std::vector<T>& b, int mod) {
  assert(mod >= 1);
  if (a.empty() || b.empty()) return {};
  int n = (int)a.size();
  int k = (int)b.size();
  I64 s = (I64)n + k - 1;
  assert(s <= (1LL << MaxLog));

  auto to_out = [](U32 v) -> T {
    if constexpr (internal::is_integer_v<T>) {
      return (T)v;
    } else {
      return T::raw(v);
    }
  };

  if (mod == 1) return std::vector<T>((int)s, to_out(0));

  internal::Barrett32 barrett((U32)mod);
  bool same_input = (&a == &b);
  internal::NttAlignedBuffer norm_a, norm_b;
  if constexpr (internal::is_integer_v<T>) {
    auto fill_norm = [&](const std::vector<T>& v,
                         internal::NttAlignedBuffer& buf) {
      buf = internal::NttAlignedBuffer((int)v.size());
      for (int i = 0; i < (int)v.size(); ++i) {
        buf.data[i] = normalize_elem32(v[i], barrett);
      }
    };
    fill_norm(a, norm_a);
    if (!same_input) fill_norm(b, norm_b);
  }

  const auto* pa = [&]() {
    if constexpr (internal::is_integer_v<T>) {
      return (const U32*)norm_a.data;
    } else {
      return a.data();
    }
  }();
  const auto* pb = same_input ? pa : [&]() {
    if constexpr (internal::is_integer_v<T>) {
      return (const U32*)norm_b.data;
    } else {
      return b.data();
    }
  }();

  int naive_lim = s <= 2048 ? 180 : 50;
  if (std::min(n, k) <= naive_lim) {
    return convolution_naive32<T>(pa, n, pb, k, barrett, to_out);
  }

  U32 m0_mod = barrett.reduce((U64)P0);
  U32 m01_mod = barrett.reduce((U64)P0 * P1);
  std::vector<T> res((int)s);
  auto read_elem = [](const auto* ptr, int i) -> U32 {
    if constexpr (internal::is_integer_v<T>) {
      return ptr[i];
    } else {
      return (U32)ptr[i].val();
    }
  };
  internal::convolution_garner<P0, P1, P2>(
      [&](int i) { return read_elem(pa, i); }, n,
      [&](int i) { return read_elem(pb, i); }, k, same_input,
      [&](int i, const U32* x) {
        U64 acc = x[0] + (U64)m0_mod * x[1] + (U64)m01_mod * x[2];
        res[i] = to_out(barrett.reduce(acc));
      });
  return res;
}

template <typename T>
std::vector<T> convolution_32(const std::vector<T>& a, const std::vector<T>& b,
                              int m) {
  I64 s = (I64)a.size() + (I64)b.size() - 1;
  if (s <= (1LL << 24)) {
    return convolution_32_impl<24, 167772161, 469762049, 754974721>(a, b, m);
  }
  return convolution_32_impl<25, 2113929217, 2013265921, 1811939329>(a, b, m);
}

template <typename T>
std::vector<T> convolution_64(const std::vector<T>& a, const std::vector<T>& b,
                              I64 mod) {
  constexpr int P0 = 2113929217;
  constexpr int P1 = 2013265921;
  constexpr int P2 = 1811939329;
  constexpr int P3 = 1711276033;
  constexpr int P4 = 1107296257;
  assert(mod >= 1);
  if (a.empty() || b.empty()) return {};
  int n = (int)a.size();
  int k = (int)b.size();
  I64 s = (I64)n + k - 1;
  assert(s <= (1LL << 25));
  if (mod == 1) return std::vector<T>((int)s, (T)0);

  U64 um = (U64)mod;
  if (n == 1 || k == 1) {
    auto scale_vec = [&](const std::vector<T>& v, T scalar) {
      U64 s_val = normalize_elem64(scalar, mod);
      std::vector<T> ans(v.size());
      for (int i = 0; i < (int)v.size(); ++i) {
        U64 vi = normalize_elem64(v[i], mod);
        ans[i] = (T)(U64)((U128)vi * s_val % um);
      }
      return ans;
    };
    return k == 1 ? scale_vec(a, b[0]) : scale_vec(b, a[0]);
  }

  bool same_input = (&a == &b);
  auto make_norm = [&](const std::vector<T>& v) {
    internal::NttAlignedBuffer64 buf((int)v.size());
    for (int i = 0; i < (int)v.size(); ++i) {
      buf.data[i] = normalize_elem64(v[i], mod);
    }
    return buf;
  };
  internal::NttAlignedBuffer64 norm_a = make_norm(a);
  internal::NttAlignedBuffer64 norm_b =
      same_input ? internal::NttAlignedBuffer64() : make_norm(b);
  const U64* pb_ptr = same_input ? norm_a.data : norm_b.data;

  int naive_lim = s <= 2048 ? internal::ntt_naive_threshold * 2
                            : internal::ntt_naive_threshold;
  if (std::min(n, k) <= naive_lim) {
    return convolution_naive64<T>(norm_a.data, n, pb_ptr, k, um);
  }

  U64 m01_mod = (U64)P0 * P1 % um;
  U64 m012_mod = (U64)((U128)m01_mod * P2 % um);
  U64 m0123_mod = (U64)((U128)m012_mod * P3 % um);

  std::vector<T> res((int)s);
  internal::convolution_garner<P0, P1, P2, P3, P4>(
      [&](int i) { return norm_a.data[i]; }, n,
      [&](int i) { return pb_ptr[i]; }, k, same_input,
      [&](int i, const U32* x) {
        U128 acc = x[0];
        acc += (U128)(U32)P0 * x[1];
        acc += (U128)m01_mod * x[2];
        acc += (U128)m012_mod * x[3];
        acc += (U128)m0123_mod * x[4];
        res[i] = (T)(U64)(acc % um);
      });
  return res;
}

}  // namespace internal_convolution_arbitrary_mod

template <int m>
std::vector<StaticModint<m>> convolution_arbitrary_mod(
    const std::vector<StaticModint<m>>& a,
    const std::vector<StaticModint<m>>& b) {
  return internal_convolution_arbitrary_mod::convolution_32(a, b, m);
}

template <int id>
std::vector<DynamicModint<id>> convolution_arbitrary_mod(
    const std::vector<DynamicModint<id>>& a,
    const std::vector<DynamicModint<id>>& b) {
  return internal_convolution_arbitrary_mod::convolution_32(
      a, b, DynamicModint<id>::mod());
}

template <typename T>
  requires internal::is_integer_v<T>
std::vector<T> convolution_arbitrary_mod(const std::vector<T>& a,
                                         const std::vector<T>& b, long long m) {
  assert(m >= 1);
  if (m <= 2147483647LL) {
    return internal_convolution_arbitrary_mod::convolution_32(a, b, (int)m);
  }
  return internal_convolution_arbitrary_mod::convolution_64(a, b, m);
}

template <long long m, typename T>
  requires internal::is_integer_v<T>
std::vector<T> convolution_arbitrary_mod(const std::vector<T>& a,
                                         const std::vector<T>& b) {
  static_assert(m >= 1);
  if constexpr (m <= 2147483647LL) {
    return internal_convolution_arbitrary_mod::convolution_32(a, b, (int)m);
  } else {
    return internal_convolution_arbitrary_mod::convolution_64(a, b, m);
  }
}

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_MATH_CONVOLUTION_ARBITRARY_MOD_HPP_
