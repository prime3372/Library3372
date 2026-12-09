// Repository: Library3372
// File: tests/math/convolution_arbitrary_mod_test_common.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/math/convolution_arbitrary_mod_test_common.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_TESTS_MATH_CONVOLUTION_ARBITRARY_MOD_TEST_COMMON_HPP_
#define LIBRARY3372_TESTS_MATH_CONVOLUTION_ARBITRARY_MOD_TEST_COMMON_HPP_

#include <algorithm>
#include <cassert>
#include <climits>
#include <concepts>
#include <random>
#include <utility>
#include <vector>

#include "library3372/math/convolution_arbitrary_mod.hpp"
#include "library3372/math/dynamic_modint.hpp"
#include "library3372/math/static_modint.hpp"

namespace library3372_test {

using library3372::convolution_arbitrary_mod;
using library3372::DynamicModint;
using library3372::StaticModint;

template <typename T>
concept CanCallArbitraryModRuntime =
    requires(const std::vector<T>& a, const std::vector<T>& b, long long m) {
      convolution_arbitrary_mod(a, b, m);
    };

template <long long m, typename T>
concept CanCallArbitraryModTemplate =
    requires(const std::vector<T>& a, const std::vector<T>& b) {
      convolution_arbitrary_mod<m>(a, b);
    };

static_assert(CanCallArbitraryModRuntime<int>);
static_assert(CanCallArbitraryModRuntime<long long>);
static_assert(CanCallArbitraryModRuntime<__int128>);
static_assert(CanCallArbitraryModRuntime<unsigned __int128>);
static_assert(CanCallArbitraryModTemplate<1000000007, bool>);
static_assert(!CanCallArbitraryModRuntime<double>);
static_assert(!CanCallArbitraryModRuntime<float>);
static_assert(!CanCallArbitraryModTemplate<1000000007, double>);

template <typename T> unsigned long long ref_normalize(T v, long long mod) {
  if constexpr (library3372::internal::is_signed_integer_v<T>) {
    long long r = (long long)(v % (__int128)mod);
    if (r < 0) r += mod;
    return (unsigned long long)r;
  } else if constexpr (library3372::internal::is_unsigned_integer_v<T>) {
    return (unsigned long long)(v % (unsigned __int128)mod);
  } else {
    return (unsigned long long)v.val();
  }
}

template <typename ElemT, typename AccT, typename T>
std::vector<T> naive_convolution_arbitrary_mod_impl(const std::vector<T>& a,
                                                    const std::vector<T>& b,
                                                    long long mod) {
  int n = (int)a.size();
  int k = (int)b.size();
  std::vector<ElemT> na(n), nb(k);
  ElemT* pna = na.data();
  ElemT* pnb = nb.data();
  for (int i = 0; i < n; ++i) {
    pna[i] = (ElemT)ref_normalize(a[i], mod);
  }
  for (int i = 0; i < k; ++i) {
    pnb[i] = (ElemT)ref_normalize(b[i], mod);
  }
  unsigned long long umod = (unsigned long long)mod;
  std::vector<T> c(n + k - 1);
  for (int idx = 0; idx < n + k - 1; ++idx) {
    int lo = idx >= k - 1 ? idx - k + 1 : 0;
    int hi = idx < n ? idx : n - 1;
    AccT sum = 0;
    int cnt = 0;
    for (int i = lo; i <= hi; ++i) {
      sum += (AccT)pna[i] * pnb[idx - i];
      if (++cnt == 4) {
        sum %= umod;
        cnt = 0;
      }
    }
    unsigned long long val = (unsigned long long)(cnt == 0 ? sum : sum % umod);
    if constexpr (library3372::internal::is_integer_v<T>) {
      c[idx] = (T)val;
    } else {
      c[idx] = T::raw((unsigned int)val);
    }
  }
  return c;
}

template <typename T>
std::vector<T> naive_convolution_arbitrary_mod(const std::vector<T>& a,
                                               const std::vector<T>& b,
                                               long long mod) {
  assert(mod >= 1);
  if (a.empty() || b.empty()) return {};
  if ((unsigned long long)mod <= (1ULL << 31)) {
    return naive_convolution_arbitrary_mod_impl<unsigned int,
                                                unsigned long long>(a, b, mod);
  }
  return naive_convolution_arbitrary_mod_impl<unsigned long long,
                                              unsigned __int128>(a, b, mod);
}

template <int m> void test_static_pair(std::mt19937_64& rng, int n, int k) {
  std::uniform_int_distribution<int> dist(0, m - 1);
  std::vector<StaticModint<m>> a(n), b(k);
  for (int i = 0; i < n; ++i) {
    a[i] = StaticModint<m>::raw(dist(rng));
  }
  for (int i = 0; i < k; ++i) {
    b[i] = StaticModint<m>::raw(dist(rng));
  }
  assert(convolution_arbitrary_mod(a, b) ==
         naive_convolution_arbitrary_mod(a, b, m));
  if (n == k && n <= 1024) {
    assert(convolution_arbitrary_mod(a, a) ==
           naive_convolution_arbitrary_mod(a, a, m));
  }
}

template <int id> void test_dynamic_pair(std::mt19937_64& rng, int n, int k) {
  int mod = DynamicModint<id>::mod();
  std::uniform_int_distribution<int> dist(0, mod - 1);
  std::vector<DynamicModint<id>> a(n), b(k);
  for (int i = 0; i < n; ++i) {
    a[i] = DynamicModint<id>::raw(dist(rng));
  }
  for (int i = 0; i < k; ++i) {
    b[i] = DynamicModint<id>::raw(dist(rng));
  }
  assert(convolution_arbitrary_mod(a, b) ==
         naive_convolution_arbitrary_mod(a, b, mod));
  if (n == k && n <= 1024) {
    assert(convolution_arbitrary_mod(a, a) ==
           naive_convolution_arbitrary_mod(a, a, mod));
  }
}

template <int id> void test_dynamic_mod(std::mt19937_64& rng, int mod) {
  DynamicModint<id>::set_mod(mod);
  for (int n : {1, 8, 60, 61, 130, 300}) {
    for (int k : {1, 8, 60, 61, 130, 300}) {
      test_dynamic_pair<id>(rng, n, k);
    }
  }
}

template <int m, typename T>
void test_integer_pair(std::mt19937_64& rng, int n, int k) {
  std::vector<T> a(n), b(k);
  for (int i = 0; i < n; ++i) {
    if constexpr (std::same_as<T, bool>) {
      a[i] = (rng() & 1ULL) != 0;
    } else if constexpr (library3372::internal::is_signed_integer_v<T>) {
      long long r = (long long)(rng() % (unsigned long long)(3LL * m));
      r -= (long long)m;
      a[i] = (T)r;
    } else {
      unsigned long long r = rng() % (unsigned long long)(2ULL * m + 5ULL);
      a[i] = (T)r;
    }
  }
  for (int i = 0; i < k; ++i) {
    if constexpr (std::same_as<T, bool>) {
      b[i] = (rng() & 1ULL) != 0;
    } else if constexpr (library3372::internal::is_signed_integer_v<T>) {
      long long r = (long long)(rng() % (unsigned long long)(3LL * m));
      r -= (long long)m;
      b[i] = (T)r;
    } else {
      unsigned long long r = rng() % (unsigned long long)(2ULL * m + 5ULL);
      b[i] = (T)r;
    }
  }
  std::vector<T> expected = naive_convolution_arbitrary_mod(a, b, m);
  assert(convolution_arbitrary_mod(a, b, m) == expected);
  assert(convolution_arbitrary_mod<m>(a, b) == expected);
  if (n == k && n <= 130) {
    std::vector<T> expected_self = naive_convolution_arbitrary_mod(a, a, m);
    assert(convolution_arbitrary_mod(a, a, m) == expected_self);
    assert(convolution_arbitrary_mod<m>(a, a) == expected_self);
  }
}

inline void test_empty_and_small() {
  using SMint = StaticModint<1000000007>;
  assert(convolution_arbitrary_mod(std::vector<SMint>{}, std::vector<SMint>{})
             .empty());
  assert(convolution_arbitrary_mod(std::vector<SMint>{1}, std::vector<SMint>{})
             .empty());
  assert(convolution_arbitrary_mod(std::vector<SMint>{}, std::vector<SMint>{2})
             .empty());

  using DMint = DynamicModint<0>;
  DMint::set_mod(1000000000);
  assert(convolution_arbitrary_mod(std::vector<DMint>{}, std::vector<DMint>{})
             .empty());
  assert(convolution_arbitrary_mod(std::vector<DMint>{1}, std::vector<DMint>{})
             .empty());
  assert(convolution_arbitrary_mod(std::vector<DMint>{}, std::vector<DMint>{2})
             .empty());
  {
    std::vector<DMint> a{1}, b{2};
    assert(convolution_arbitrary_mod(a, b) ==
           naive_convolution_arbitrary_mod(a, b, 1000000000));
  }

  assert(convolution_arbitrary_mod(std::vector<int>{}, std::vector<int>{}, 12)
             .empty());
  assert(convolution_arbitrary_mod(std::vector<int>{1}, std::vector<int>{}, 12)
             .empty());
  assert(convolution_arbitrary_mod(std::vector<int>{}, std::vector<int>{2}, 12)
             .empty());
  assert(convolution_arbitrary_mod<12>(std::vector<int>{}, std::vector<int>{})
             .empty());
  assert(convolution_arbitrary_mod<12>(std::vector<int>{1}, std::vector<int>{})
             .empty());
  assert(convolution_arbitrary_mod<12>(std::vector<int>{}, std::vector<int>{2})
             .empty());

  // mod = 1
  using Mint1 = StaticModint<1>;
  std::vector<Mint1> m1_a(100, 0), m1_b(120, 0);
  assert(convolution_arbitrary_mod(m1_a, m1_b) == std::vector<Mint1>(219, 0));
  assert(convolution_arbitrary_mod(m1_a, m1_a) == std::vector<Mint1>(199, 0));
  std::vector<int> i1_a(100, 123), i1_b(120, -456);
  assert(convolution_arbitrary_mod(i1_a, i1_b, 1) == std::vector<int>(219, 0));
  assert(convolution_arbitrary_mod<1>(i1_a, i1_b) == std::vector<int>(219, 0));
  assert(convolution_arbitrary_mod<1>(i1_a, i1_a) == std::vector<int>(199, 0));

  // mod = 2 for StaticModint
  using Mint2 = StaticModint<2>;
  std::vector<Mint2> m2_a(65, 1), m2_b(70, 1);
  assert(convolution_arbitrary_mod(m2_a, m2_b) ==
         naive_convolution_arbitrary_mod(m2_a, m2_b, 2));
  assert(convolution_arbitrary_mod(m2_a, m2_a) ==
         naive_convolution_arbitrary_mod(m2_a, m2_a, 2));

  // Large extreme integer values (LLONG_MIN, ULLONG_MAX, __int128)
  const __int128 i128_min = (__int128)((unsigned __int128)1 << 127);
  const unsigned __int128 u128_max = ~(unsigned __int128)0;
  std::vector<long long> lla = {LLONG_MIN, LLONG_MAX, -1LL, 0LL, 1000000006LL};
  std::vector<long long> llb = {-1LL, LLONG_MAX, LLONG_MIN, 42LL};
  assert(convolution_arbitrary_mod(lla, llb, 1000000007) ==
         naive_convolution_arbitrary_mod(lla, llb, 1000000007));

  std::vector<__int128> i128a(70, i128_min);
  std::vector<__int128> i128b(70, ~i128_min);
  assert(convolution_arbitrary_mod(i128a, i128b, 1000000007) ==
         naive_convolution_arbitrary_mod(i128a, i128b, 1000000007));
  assert(convolution_arbitrary_mod(i128a, i128a, 1000000007) ==
         naive_convolution_arbitrary_mod(i128a, i128a, 1000000007));

  std::vector<unsigned __int128> u128a(70, u128_max);
  std::vector<unsigned __int128> u128b(70, u128_max - 1);
  assert(convolution_arbitrary_mod(u128a, u128b, 1000000009) ==
         naive_convolution_arbitrary_mod(u128a, u128b, 1000000009));
  assert(convolution_arbitrary_mod(u128a, u128a, 1000000009) ==
         naive_convolution_arbitrary_mod(u128a, u128a, 1000000009));
}

inline void test_worst_case_max_value() {
  // Check worst-case max value under mod = INT_MAX around NTT threshold.
  using Mint = StaticModint<INT_MAX>;
  std::vector<Mint> a(200, Mint::raw(INT_MAX - 1));
  std::vector<Mint> b(200, Mint::raw(INT_MAX - 1));
  std::vector<Mint> expected = naive_convolution_arbitrary_mod(a, b, INT_MAX);
  assert(convolution_arbitrary_mod(a, b) == expected);
  assert(convolution_arbitrary_mod(a, a) == expected);
}

inline void run_convolution_arbitrary_mod_static_tests() {
  test_empty_and_small();
  test_worst_case_max_value();

  std::mt19937_64 rng(0x13572468abcdef01ULL);

  const int sizes[] = {1,   2,   3,   7,   8,   15,  16,  31,  32,
                       48,  49,  59,  60,  61,  63,  64,  65,  127,
                       128, 129, 180, 181, 256, 257, 513, 1024};
  for (int n : sizes) {
    for (int k : sizes) {
      if ((n > 200 && k > 200) && (n != k)) continue;
      test_static_pair<1000000007>(rng, n, k);
      test_static_pair<1000000000>(rng, n, k);
      test_static_pair<INT_MAX>(rng, n, k);
    }
  }

  // Larger randomized size sanity check (> 4096) and cache-blocked NTT
  // (z = 16384, 32768)
  test_static_pair<1000000007>(rng, 4096, 4096);
  test_static_pair<1000000007>(rng, 8200, 61);
  test_static_pair<1000000007>(rng, 16400, 61);
  {
    using Mint = StaticModint<1000000007>;
    std::uniform_int_distribution<int> dist(0, 1000000006);
    std::vector<Mint> a_large(8200);
    for (int i = 0; i < 8200; ++i) {
      a_large[i] = Mint::raw(dist(rng));
    }
    std::vector<Mint> a_copy = a_large;
    assert(convolution_arbitrary_mod(a_large, a_large) ==
           convolution_arbitrary_mod(a_large, a_copy));
  }
}

inline void run_convolution_arbitrary_mod_dynamic_and_int_tests() {
  std::mt19937_64 rng(0x24681357fedcba98ULL);

  test_dynamic_mod<1>(rng, 2);
  test_dynamic_mod<2>(rng, 12);
  test_dynamic_mod<3>(rng, 1000000007);
  test_dynamic_mod<4>(rng, 1000000000);
  test_dynamic_mod<5>(rng, INT_MAX);

  for (int n : {1, 16, 60, 61, 130}) {
    for (int k : {1, 16, 60, 61, 130}) {
      test_integer_pair<2, bool>(rng, n, k);
      test_integer_pair<12, char>(rng, n, k);
      test_integer_pair<12, signed char>(rng, n, k);
      test_integer_pair<12, unsigned char>(rng, n, k);
      test_integer_pair<10000, short>(rng, n, k);
      test_integer_pair<10000, unsigned short>(rng, n, k);
      test_integer_pair<1000000007, int>(rng, n, k);
      test_integer_pair<1000000007, unsigned int>(rng, n, k);
      test_integer_pair<1000000007, long>(rng, n, k);
      test_integer_pair<1000000007, unsigned long>(rng, n, k);
      test_integer_pair<1000000007, long long>(rng, n, k);
      test_integer_pair<1000000007, unsigned long long>(rng, n, k);
      test_integer_pair<INT_MAX, __int128>(rng, n, k);
      test_integer_pair<INT_MAX, unsigned __int128>(rng, n, k);
    }
  }

  // Larger randomized size sanity check (> 4096) and z = 16384 blocking
  DynamicModint<6>::set_mod(1000000000);
  test_dynamic_pair<6>(rng, 4096, 4097);
  test_dynamic_pair<6>(rng, 8200, 61);

  // 64-bit arbitrary mod (> INT_MAX, up to LLONG_MAX)
  constexpr long long mods64[] = {2147483648LL, (1LL << 40) + 7LL,
                                  1000000000000000000LL, LLONG_MAX};
  for (long long mod : mods64) {
    for (auto [n, k] : std::vector<std::pair<int, int>>{{1, 1},
                                                        {1, 70},
                                                        {20, 50},
                                                        {60, 60},
                                                        {61, 61},
                                                        {60, 120},
                                                        {120, 60},
                                                        {120, 120},
                                                        {121, 121},
                                                        {129, 130},
                                                        {256, 257},
                                                        {8200, 61},
                                                        {8200, 120},
                                                        {8200, 121}}) {
      std::vector<long long> a(n), b(k);
      for (int i = 0; i < n; ++i) {
        a[i] = (long long)rng();
      }
      for (int i = 0; i < k; ++i) {
        b[i] = (long long)rng();
      }
      assert(convolution_arbitrary_mod(a, b, mod) ==
             naive_convolution_arbitrary_mod(a, b, mod));
      if (n <= 1024 && n == k) {
        assert(convolution_arbitrary_mod(a, a, mod) ==
               naive_convolution_arbitrary_mod(a, a, mod));
      } else if (n > 1024 && k == 61) {
        std::vector<long long> a_copy = a;
        assert(convolution_arbitrary_mod(a, a, mod) ==
               convolution_arbitrary_mod(a, a_copy, mod));
      }
    }
  }
  {
    std::vector<long long> a(200, LLONG_MAX - 1);
    std::vector<long long> b(200, LLONG_MAX - 1);
    std::vector<long long> expected =
        naive_convolution_arbitrary_mod(a, b, LLONG_MAX);
    assert(convolution_arbitrary_mod<LLONG_MAX>(a, b) == expected);
    assert(convolution_arbitrary_mod<LLONG_MAX>(a, a) == expected);
    assert(convolution_arbitrary_mod(a, a, LLONG_MAX) == expected);
    assert(convolution_arbitrary_mod<1000000000000000007LL>(a, b) ==
           naive_convolution_arbitrary_mod(a, b, 1000000000000000007LL));
  }
  // 64-bit mod with bool, 8/16/32-bit integers, and extreme 128-bit values
  {
    constexpr long long mod64 = (1LL << 40) + 7LL;
    std::vector<bool> ba(70), bb(70);
    std::vector<signed char> sca(70), scb(70);
    std::vector<short> sa(70), sb(70);
    std::vector<int> ia32(70), ib32(70);
    for (int i = 0; i < 70; ++i) {
      ba[i] = (rng() & 1ULL) != 0;
      bb[i] = (rng() & 1ULL) != 0;
      sca[i] = (signed char)rng();
      scb[i] = (signed char)rng();
      sa[i] = (short)rng();
      sb[i] = (short)rng();
      ia32[i] = (int)rng();
      ib32[i] = (int)rng();
    }
    assert(convolution_arbitrary_mod(ba, bb, mod64) ==
           naive_convolution_arbitrary_mod(ba, bb, mod64));
    assert(convolution_arbitrary_mod(sca, scb, mod64) ==
           naive_convolution_arbitrary_mod(sca, scb, mod64));
    assert(convolution_arbitrary_mod(sa, sb, mod64) ==
           naive_convolution_arbitrary_mod(sa, sb, mod64));
    assert(convolution_arbitrary_mod(ia32, ib32, mod64) ==
           naive_convolution_arbitrary_mod(ia32, ib32, mod64));

    const __int128 i128_min = (__int128)((unsigned __int128)1 << 127);
    const unsigned __int128 u128_max = ~(unsigned __int128)0;
    std::vector<__int128> ext_ia(70, i128_min), ext_ib(70, ~i128_min);
    assert(convolution_arbitrary_mod(ext_ia, ext_ib, LLONG_MAX) ==
           naive_convolution_arbitrary_mod(ext_ia, ext_ib, LLONG_MAX));
    std::vector<unsigned __int128> ext_ua(70, u128_max),
        ext_ub(70, u128_max - 1);
    assert(convolution_arbitrary_mod(ext_ua, ext_ub, LLONG_MAX) ==
           naive_convolution_arbitrary_mod(ext_ua, ext_ub, LLONG_MAX));
  }
  // Unsigned 64-bit and 128-bit integers with 64-bit mod (> INT_MAX)
  for (auto [n, k] :
       std::vector<std::pair<int, int>>{{1, 70}, {61, 61}, {129, 130}}) {
    std::vector<unsigned long long> ua(n), ub(k);
    for (int i = 0; i < n; ++i) {
      ua[i] = rng();
    }
    for (int i = 0; i < k; ++i) {
      ub[i] = rng();
    }
    assert(convolution_arbitrary_mod(ua, ub, LLONG_MAX) ==
           naive_convolution_arbitrary_mod(ua, ub, LLONG_MAX));
    assert(convolution_arbitrary_mod<LLONG_MAX>(ua, ub) ==
           naive_convolution_arbitrary_mod(ua, ub, LLONG_MAX));

    std::vector<__int128> ia(n), ib(k);
    for (int i = 0; i < n; ++i) {
      ia[i] = (__int128)(((unsigned __int128)rng() << 64) ^ rng());
    }
    for (int i = 0; i < k; ++i) {
      ib[i] = (__int128)(((unsigned __int128)rng() << 64) ^ rng());
    }
    assert(convolution_arbitrary_mod(ia, ib, LLONG_MAX) ==
           naive_convolution_arbitrary_mod(ia, ib, LLONG_MAX));

    std::vector<unsigned __int128> uia(n), uib(k);
    for (int i = 0; i < n; ++i) {
      uia[i] = ((unsigned __int128)rng() << 64) ^ rng();
    }
    for (int i = 0; i < k; ++i) {
      uib[i] = ((unsigned __int128)rng() << 64) ^ rng();
    }
    assert(convolution_arbitrary_mod(uia, uib, LLONG_MAX) ==
           naive_convolution_arbitrary_mod(uia, uib, LLONG_MAX));
  }
}

inline void run_convolution_arbitrary_mod_large_length_32_tests() {
  using Mint = StaticModint<1000000007>;
  constexpr unsigned int mod = 1000000007U;
  {
    constexpr int n = 1 << 24;
    std::vector<Mint> a;
    a.reserve(n);
    unsigned int cur = 0;
    for (int i = 0; i < n; ++i) {
      a.push_back(Mint::raw(cur));
      cur += 31U;
      if (cur >= mod) cur -= mod;
    }
    std::vector<Mint> b = {Mint::raw(2), Mint::raw(3)};
    std::vector<Mint> c = convolution_arbitrary_mod(a, b);
    assert((int)c.size() == n + 1);
    assert(c[0].val() == 0);
    unsigned int exp = 62U;
    for (int i = 1; i < n; ++i) {
      assert((unsigned int)c[i].val() == exp);
      exp += 155U;
      if (exp >= mod) exp -= mod;
    }
    assert((unsigned int)c[n].val() == (3ULL * a[n - 1].val()) % mod);
  }

  // Exercise the s > 2^24 NTT path (25-bit 3-prime NTT) via self-convolution
  // and verify with Freivalds polynomial evaluation at multiple random points.
  {
    constexpr int n = (1 << 23) + 1;
    std::mt19937_64 rng(0x517cc1b727220a95ULL);
    std::uniform_int_distribution<unsigned int> dist(0U, mod - 1U);
    std::vector<Mint> a(n);
    for (int i = 0; i < n; ++i) {
      a[i] = Mint::raw(dist(rng));
    }
    std::vector<Mint> c = convolution_arbitrary_mod(a, a);
    assert((int)c.size() == 2 * n - 1);
    assert(c.front() == a.front() * a.front());
    assert(c.back() == a.back() * a.back());

    auto eval = [](const std::vector<Mint>& poly, unsigned int r) {
      unsigned long long acc = 0ULL;
      for (int i = (int)poly.size() - 1; i >= 0; --i) {
        acc = (acc * r + (unsigned int)poly[i].val()) % mod;
      }
      return (unsigned int)acc;
    };
    for (int t = 0; t < 5; ++t) {
      unsigned int r = 1U + (unsigned int)(rng() % (mod - 1U));
      unsigned int va = eval(a, r);
      unsigned int vc = eval(c, r);
      assert((unsigned int)((unsigned long long)va * va % mod) == vc);
    }
  }
}

inline void run_convolution_arbitrary_mod_large_length_64_tests() {
  {
    constexpr int n = (1 << 24) + 1;
    std::vector<long long> a;
    a.reserve(n);
    for (int i = 0; i < n; ++i) {
      a.push_back(LLONG_MAX - 1 - (i & 1023));
    }
    std::vector<long long> b = {2};
    std::vector<long long> c = convolution_arbitrary_mod(a, b, LLONG_MAX);
    assert((int)c.size() == n);
    for (int i = 0; i < n; ++i) {
      long long expected = LLONG_MAX - 2 - 2LL * (i & 1023);
      assert(c[i] == expected);
    }
  }

  // Exercise the s > 2^24 NTT path (25-bit 5-prime NTT) via self-convolution
  // with the largest 64-bit prime below LLONG_MAX and Freivalds verification.
  {
    constexpr long long mod = 9223372036854775783LL;
    constexpr int n = (1 << 23) + 1;
    std::mt19937_64 rng(0x9e3779b97f4a7c15ULL);
    std::uniform_int_distribution<long long> dist(0LL, mod - 1LL);
    std::vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
      a[i] = dist(rng);
    }
    std::vector<long long> c = convolution_arbitrary_mod(a, a, mod);
    assert((int)c.size() == 2 * n - 1);
    assert(c.front() ==
           (long long)((unsigned __int128)a.front() * a.front() % mod));
    assert(c.back() ==
           (long long)((unsigned __int128)a.back() * a.back() % mod));

    auto eval = [](const std::vector<long long>& poly, unsigned long long r) {
      unsigned long long acc = 0ULL;
      for (int i = (int)poly.size() - 1; i >= 0; --i) {
        acc = (unsigned long long)(((unsigned __int128)acc * r +
                                    (unsigned long long)poly[i]) %
                                   (unsigned long long)mod);
      }
      return acc;
    };
    for (int t = 0; t < 3; ++t) {
      unsigned long long r = 1ULL + (rng() % (unsigned long long)(mod - 1LL));
      unsigned long long va = eval(a, r);
      unsigned long long vc = eval(c, r);
      assert((unsigned long long)((unsigned __int128)va * va %
                                  (unsigned long long)mod) == vc);
    }
  }
}

}  // namespace library3372_test

#endif  // LIBRARY3372_TESTS_MATH_CONVOLUTION_ARBITRARY_MOD_TEST_COMMON_HPP_
