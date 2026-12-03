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

template <typename T>
unsigned int normalize_elem32(T v, const internal::Barrett32& barrett) {
  if constexpr (internal::is_signed_integer_v<T>) {
    if constexpr (sizeof(T) <= sizeof(long long)) {
      long long x = (long long)v;
      if (x >= 0) return barrett.reduce((unsigned long long)x);
      unsigned int r = barrett.reduce(0ULL - (unsigned long long)x);
      return r == 0 ? 0U : barrett.mod() - r;
    } else {
      int m = (int)barrett.mod();
      int x = (int)(v % (__int128)m);
      if (x < 0) x += m;
      return (unsigned int)x;
    }
  } else if constexpr (sizeof(T) <= sizeof(unsigned long long)) {
    return barrett.reduce((unsigned long long)v);
  } else {
    return (unsigned int)(v % (unsigned __int128)barrett.mod());
  }
}

template <typename T> unsigned long long normalize_elem64(T v, long long mod) {
  if constexpr (internal::is_signed_integer_v<T>) {
    if constexpr (sizeof(T) <= sizeof(long long)) {
      long long x = (long long)v;
      if (x >= 0 && x < mod) return (unsigned long long)x;
      x %= mod;
      if (x < 0) x += mod;
      return (unsigned long long)x;
    } else {
      long long x = (long long)(v % (__int128)mod);
      if (x < 0) x += mod;
      return (unsigned long long)x;
    }
  } else if constexpr (sizeof(T) <= sizeof(unsigned long long)) {
    unsigned long long x = (unsigned long long)v;
    return x < (unsigned long long)mod ? x : x % (unsigned long long)mod;
  } else {
    return (unsigned long long)(v % (unsigned __int128)mod);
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
  for (int idx = 0; idx < len; ++idx) {
    int lo = idx >= k - 1 ? idx - k + 1 : 0;
    int hi = idx < n ? idx : n - 1;
    unsigned long long sum = 0;
    int cnt = 0;
    for (int i = lo; i <= hi; ++i) {
      if constexpr (std::same_as<std::remove_cv_t<ElemT>, unsigned int>) {
        sum += (unsigned long long)pa[i] * pb[idx - i];
      } else {
        sum += (unsigned long long)(unsigned int)pa[i].val() *
               (unsigned int)pb[idx - i].val();
      }
      if (++cnt == 4) {
        sum = barrett.reduce(sum);
        cnt = 0;
      }
    }
    ans[idx] = to_out(cnt == 0 ? (unsigned int)sum : barrett.reduce(sum));
  }
  return ans;
}

template <typename T>
std::vector<T> convolution_naive64(const unsigned long long* pa, int n,
                                   const unsigned long long* pb, int k,
                                   unsigned long long mod) {
  if (n < k) {
    std::swap(pa, pb);
    std::swap(n, k);
  }
  int len = n + k - 1;
  std::vector<T> ans(len);
  constexpr unsigned __int128 limit = (unsigned __int128)1 << 126;
  for (int idx = 0; idx < len; ++idx) {
    int lo = idx >= k - 1 ? idx - k + 1 : 0;
    int hi = idx < n ? idx : n - 1;
    unsigned __int128 sum = 0;
    for (int i = lo; i <= hi; ++i) {
      sum += (unsigned __int128)pa[i] * pb[idx - i];
      if (sum >= limit) sum %= mod;
    }
    ans[idx] = (T)(unsigned long long)(sum % mod);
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
  long long s = (long long)n + k - 1;
  assert(s <= (1LL << MaxLog));

  auto to_out = [](unsigned int v) -> T {
    if constexpr (internal::is_integer_v<T>) {
      return (T)v;
    } else {
      return T::raw(v);
    }
  };

  if (mod == 1) return std::vector<T>((int)s, to_out(0));

  internal::Barrett32 barrett((unsigned int)mod);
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
      return (const unsigned int*)norm_a.data;
    } else {
      return a.data();
    }
  }();
  const auto* pb = same_input ? pa : [&]() {
    if constexpr (internal::is_integer_v<T>) {
      return (const unsigned int*)norm_b.data;
    } else {
      return b.data();
    }
  }();

  int naive_lim = s <= 2048 ? internal::ntt_naive_threshold * 3
                            : internal::ntt_naive_threshold;
  if (std::min(n, k) <= naive_lim) {
    return convolution_naive32<T>(pa, n, pb, k, barrett, to_out);
  }

  unsigned int m0_mod = barrett.reduce((unsigned long long)P0);
  unsigned int m01_mod = barrett.reduce((unsigned long long)P0 * P1);
  std::vector<T> res((int)s);
  auto read_elem = [](const auto* ptr, int i) -> unsigned int {
    if constexpr (internal::is_integer_v<T>) {
      return ptr[i];
    } else {
      return (unsigned int)ptr[i].val();
    }
  };
  internal::convolution_garner<P0, P1, P2>(
      [&](int i) { return read_elem(pa, i); }, n,
      [&](int i) { return read_elem(pb, i); }, k, same_input,
      [&](int i, const unsigned int* x) {
        unsigned long long acc = x[0] + (unsigned long long)m0_mod * x[1] +
                                 (unsigned long long)m01_mod * x[2];
        res[i] = to_out(barrett.reduce(acc));
      });
  return res;
}

template <typename T>
std::vector<T> convolution_32(const std::vector<T>& a, const std::vector<T>& b,
                              int m) {
  long long s = (long long)a.size() + (long long)b.size() - 1;
  if (s <= (1LL << 24)) {
    return convolution_32_impl<24, 167772161, 469762049, 754974721>(a, b, m);
  }
  return convolution_32_impl<25, 2113929217, 2013265921, 1811939329>(a, b, m);
}

template <typename T>
std::vector<T> convolution_64(const std::vector<T>& a, const std::vector<T>& b,
                              long long mod) {
  constexpr int P0 = 2113929217;
  constexpr int P1 = 2013265921;
  constexpr int P2 = 1811939329;
  constexpr int P3 = 1711276033;
  constexpr int P4 = 1107296257;
  assert(mod >= 1);
  if (a.empty() || b.empty()) return {};
  int n = (int)a.size();
  int k = (int)b.size();
  long long s = (long long)n + k - 1;
  assert(s <= (1LL << 25));
  if (mod == 1) return std::vector<T>((int)s, (T)0);

  unsigned long long um = (unsigned long long)mod;
  if (n == 1 || k == 1) {
    auto scale_vec = [&](const std::vector<T>& v, T scalar) {
      unsigned long long s_val = normalize_elem64(scalar, mod);
      std::vector<T> ans(v.size());
      for (int i = 0; i < (int)v.size(); ++i) {
        unsigned long long vi = normalize_elem64(v[i], mod);
        ans[i] = (T)(unsigned long long)((unsigned __int128)vi * s_val % um);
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
  const unsigned long long* pb_ptr = same_input ? norm_a.data : norm_b.data;

  int naive_lim = s <= 2048 ? internal::ntt_naive_threshold * 2
                            : internal::ntt_naive_threshold;
  if (std::min(n, k) <= naive_lim) {
    return convolution_naive64<T>(norm_a.data, n, pb_ptr, k, um);
  }

  unsigned long long m01_mod = (unsigned long long)P0 * P1 % um;
  unsigned long long m012_mod =
      (unsigned long long)((unsigned __int128)m01_mod * P2 % um);
  unsigned long long m0123_mod =
      (unsigned long long)((unsigned __int128)m012_mod * P3 % um);

  std::vector<T> res((int)s);
  internal::convolution_garner<P0, P1, P2, P3, P4>(
      [&](int i) { return norm_a.data[i]; }, n,
      [&](int i) { return pb_ptr[i]; }, k, same_input,
      [&](int i, const unsigned int* x) {
        unsigned __int128 acc = x[0];
        acc += (unsigned __int128)(unsigned int)P0 * x[1];
        acc += (unsigned __int128)m01_mod * x[2];
        acc += (unsigned __int128)m012_mod * x[3];
        acc += (unsigned __int128)m0123_mod * x[4];
        res[i] = (T)(unsigned long long)(acc % um);
      });
  return res;
}

}  // namespace internal_convolution_arbitrary_mod

template <int m>
std::vector<StaticModInt<m>> convolution_arbitrary_mod(
    const std::vector<StaticModInt<m>>& a,
    const std::vector<StaticModInt<m>>& b) {
  return internal_convolution_arbitrary_mod::convolution_32(a, b, m);
}

template <int id>
std::vector<DynamicModInt<id>> convolution_arbitrary_mod(
    const std::vector<DynamicModInt<id>>& a,
    const std::vector<DynamicModInt<id>>& b) {
  return internal_convolution_arbitrary_mod::convolution_32(
      a, b, DynamicModInt<id>::mod());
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
