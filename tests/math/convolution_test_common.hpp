// Repository: Library3372
// File: tests/math/convolution_test_common.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/math/convolution_test_common.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_TESTS_MATH_CONVOLUTION_TEST_COMMON_HPP_
#define LIBRARY3372_TESTS_MATH_CONVOLUTION_TEST_COMMON_HPP_

#include <algorithm>
#include <cassert>
#include <climits>
#include <concepts>
#include <random>
#include <utility>
#include <vector>

#include "library3372/internal/test/death_test.hpp"
#include "library3372/math/convolution.hpp"
#include "library3372/math/static_modint.hpp"

namespace library3372_test {

using library3372::convolution;
using library3372::StaticModint;

template <typename T>
concept CanCallConvolutionDefault = requires(
    const std::vector<T>& a, const std::vector<T>& b) { convolution(a, b); };

template <long long m, typename T>
concept CanCallConvolutionMod = requires(
    const std::vector<T>& a, const std::vector<T>& b) { convolution<m>(a, b); };

static_assert(CanCallConvolutionDefault<StaticModint<998244353>>);
static_assert(CanCallConvolutionDefault<int>);
static_assert(CanCallConvolutionDefault<long long>);
static_assert(CanCallConvolutionDefault<__int128>);
static_assert(CanCallConvolutionDefault<unsigned __int128>);
static_assert(CanCallConvolutionMod<2, bool>);
static_assert(!CanCallConvolutionDefault<double>);
static_assert(!CanCallConvolutionDefault<float>);
static_assert(!CanCallConvolutionMod<998244353, double>);

template <int m, typename T>
std::vector<T> naive_convolution_mod(const std::vector<T>& a,
                                     const std::vector<T>& b) {
  if (a.empty() || b.empty()) return {};
  int n = (int)a.size();
  int k = (int)b.size();
  std::vector<T> c(n + k - 1);
  if constexpr (std::same_as<T, StaticModint<m>>) {
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < k; ++j) {
        c[i + j] += a[i] * b[j];
      }
    }
  } else {
    std::vector<unsigned int> acc(n + k - 1, 0U);
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < k; ++j) {
        unsigned int prod =
            (unsigned int)((unsigned long long)StaticModint<m>(a[i]).val() *
                           (unsigned long long)StaticModint<m>(b[j]).val() %
                           (unsigned int)m);
        unsigned int sum = acc[i + j] + prod;
        if (sum >= (unsigned int)m) sum -= (unsigned int)m;
        acc[i + j] = sum;
      }
    }
    for (int i = 0; i < n + k - 1; ++i) {
      c[i] = (T)acc[i];
    }
  }
  return c;
}

template <int m> void test_modint_pair(std::mt19937_64& rng, int n, int k) {
  std::uniform_int_distribution<int> dist(0, m - 1);
  std::vector<StaticModint<m>> a(n), b(k);
  for (int i = 0; i < n; ++i) {
    a[i] = StaticModint<m>::raw(dist(rng));
  }
  for (int i = 0; i < k; ++i) {
    b[i] = StaticModint<m>::raw(dist(rng));
  }
  assert(convolution(a, b) == naive_convolution_mod<m>(a, b));
  if (n <= 1024) assert(convolution(a, a) == naive_convolution_mod<m>(a, a));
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
  std::vector<T> got = convolution<m>(a, b);
  std::vector<T> expected = naive_convolution_mod<m>(a, b);
  assert(got == expected);
  if (n <= 128) {
    assert(convolution<m>(a, a) == naive_convolution_mod<m>(a, a));
  }
}

inline void test_empty_and_small() {
  using Mint = StaticModint<998244353>;
  assert(convolution(std::vector<Mint>{}, std::vector<Mint>{}).empty());
  assert(convolution(std::vector<Mint>{1}, std::vector<Mint>{}).empty());
  assert(convolution(std::vector<Mint>{}, std::vector<Mint>{2}).empty());

  assert(convolution(std::vector<int>{}, std::vector<int>{}).empty());
  assert(convolution(std::vector<int>{1}, std::vector<int>{}).empty());
  assert(convolution(std::vector<int>{}, std::vector<int>{2}).empty());

  // m = 2 (maximum size 1)
  {
    std::vector<StaticModint<2>> a{1}, b{1};
    assert(convolution(a, b) == naive_convolution_mod<2>(a, b));
  }
  {
    std::vector<int> a{3}, b{-5};
    assert(convolution<2>(a, b) == naive_convolution_mod<2>(a, b));
  }
  {
    std::vector<bool> a{true}, b{true};
    assert(convolution<2>(a, b) == naive_convolution_mod<2>(a, b));
  }

  // m = 3 (maximum size 2)
  {
    std::vector<StaticModint<3>> a{2}, b{2};
    assert(convolution(a, b) == naive_convolution_mod<3>(a, b));
  }
  {
    std::vector<int> a{1, 2}, b{2};
    assert(convolution<3>(a, b) == naive_convolution_mod<3>(a, b));
  }
}

inline void test_default_mod_and_types(std::mt19937_64& rng) {
  std::vector<int> ai = {-1, 0, 1, 998244353, 1000000000};
  std::vector<int> bi = {2, -3, 998244352};
  assert(convolution(ai, bi) == naive_convolution_mod<998244353>(ai, bi));

  for (int n : {1, 2, 15, 60, 61, 130}) {
    int k = n == 130 ? 70 : n + 3;
    test_integer_pair<257, int>(rng, n, k);
    test_integer_pair<257, unsigned int>(rng, n, k);
    test_integer_pair<257, long>(rng, n, k);
    test_integer_pair<257, unsigned long>(rng, n, k);
    test_integer_pair<257, long long>(rng, n, k);
    test_integer_pair<257, unsigned long long>(rng, n, k);
    test_integer_pair<257, __int128>(rng, n, k);
    test_integer_pair<257, unsigned __int128>(rng, n, k);
    test_integer_pair<257, short>(rng, n, k);
    test_integer_pair<257, unsigned short>(rng, n, k);
  }

  for (int n : {1, 8}) {
    test_integer_pair<17, signed char>(rng, n, n);
    test_integer_pair<17, unsigned char>(rng, n, n);
    test_integer_pair<17, char>(rng, n, n);
  }
  test_integer_pair<17, signed char>(rng, 1, 16);
  test_integer_pair<17, unsigned char>(rng, 1, 16);
  test_integer_pair<17, char>(rng, 1, 16);

  // Narrow signed type with modulus exceeding type max (regression check).
  {
    std::vector<signed char> a{100, 100};
    assert(convolution<257>(a, a) == naive_convolution_mod<257>(a, a));
    test_integer_pair<257, signed char>(rng, 20, 20);
    test_integer_pair<257, signed char>(rng, 21, 21);
  }

  // bool with m = 2 (naive) and m = 998244353 (NTT path)
  {
    std::vector<bool> a{false}, b{true};
    assert(convolution<2>(a, b) == naive_convolution_mod<2>(a, b));
  }
  test_integer_pair<998244353, bool>(rng, 61, 61);
  test_integer_pair<998244353, bool>(rng, 65, 130);
}

inline void test_various_primes_and_sizes(std::mt19937_64& rng) {
  const std::pair<int, int> sizes[] = {
      {1, 1},     {1, 100},   {20, 20},   {20, 40},    {21, 21},
      {60, 60},   {60, 128},  {61, 61},   {64, 64},    {65, 65},
      {70, 200},  {200, 70},  {128, 128}, {129, 129},  {256, 256},
      {257, 257}, {500, 520}, {8200, 61}, {16400, 61},
  };
  for (auto [n, k] : sizes) {
    test_modint_pair<998244353>(rng, n, k);
    test_modint_pair<167772161>(rng, n, k);
    test_modint_pair<469762049>(rng, n, k);
    test_modint_pair<754974721>(rng, n, k);
    // Strict mode (m >= 2^30, up to 2^31 - 1)
    test_modint_pair<1711276033>(rng, n, k);
    test_modint_pair<1811939329>(rng, n, k);
    test_modint_pair<2130706433>(rng, n, k);
  }

  // Exact m = 2147483647 (INT_MAX, rank2 = 1) and m = 2147483137 (rank2 = 9)
  test_modint_pair<2147483647>(rng, 1, 1);
  test_modint_pair<2147483647>(rng, 1, 2);
  test_integer_pair<2147483647, long long>(rng, 1, 2);
  test_modint_pair<2147483137>(rng, 60, 60);
  test_modint_pair<2147483137>(rng, 61, 61);
  test_modint_pair<2147483137>(rng, 256, 257);
  test_integer_pair<2147483137, int>(rng, 256, 257);

  // Exact power-of-2 boundary for m = 257 (rank2 = 8, max len = 256)
  test_modint_pair<257>(rng, 128, 129);
  test_modint_pair<257>(rng, 61, 196);
  test_modint_pair<17>(rng, 8, 9);

  // Exact m = 998244353 boundary values (all elements = m - 1)
  {
    using Mint = StaticModint<998244353>;
    std::vector<Mint> a(128, 998244352);
    std::vector<Mint> b(128, 998244352);
    assert(convolution(a, b) == naive_convolution_mod<998244353>(a, b));
  }
  // Exact m = 2147483137 boundary values (all elements = m - 1)
  {
    using Mint = StaticModint<2147483137>;
    std::vector<Mint> a(256, 2147483136);
    std::vector<Mint> b(256, 2147483136);
    assert(convolution(a, b) == naive_convolution_mod<2147483137>(a, b));
  }
  {
    std::vector<long long> a(60, 2147483136);
    std::vector<long long> b(60, 2147483136);
    assert(convolution<2147483137LL>(a, b) ==
           naive_convolution_mod<2147483137>(a, b));
  }
  {
    std::vector<long long> a(1, 2147483646);
    std::vector<long long> b(2, 2147483646);
    assert(convolution<2147483647LL>(a, b) ==
           naive_convolution_mod<2147483647>(a, b));
  }
}

template <long long m, typename T>
std::vector<T> naive_convolution_mod64(const std::vector<T>& a,
                                       const std::vector<T>& b) {
  if (a.empty() || b.empty()) return {};
  int n = (int)a.size();
  int k = (int)b.size();
  auto norm = [](T v) -> unsigned long long {
    if constexpr (library3372::internal::is_signed_integer_v<T>) {
      long long r = (long long)(v % (__int128)m);
      if (r < 0) r += m;
      return (unsigned long long)r;
    } else {
      return (unsigned long long)(v % (unsigned __int128)m);
    }
  };
  std::vector<unsigned long long> acc(n + k - 1, 0ULL);
  for (int i = 0; i < n; ++i) {
    unsigned long long av = norm(a[i]);
    for (int j = 0; j < k; ++j) {
      unsigned long long bv = norm(b[j]);
      unsigned long long prod =
          (unsigned long long)((unsigned __int128)av * bv %
                               (unsigned long long)m);
      unsigned __int128 sum = (unsigned __int128)acc[i + j] + prod;
      acc[i + j] = (unsigned long long)(sum % (unsigned long long)m);
    }
  }
  std::vector<T> c(n + k - 1);
  for (int i = 0; i < n + k - 1; ++i) {
    c[i] = (T)acc[i];
  }
  return c;
}

template <long long m, typename T>
void test_64bit_prime_pair(std::mt19937_64& rng, int n, int k) {
  std::vector<T> a(n), b(k);
  for (int i = 0; i < n; ++i) {
    if constexpr (library3372::internal::is_signed_integer_v<T>) {
      unsigned __int128 r = ((unsigned __int128)rng() << 64) ^ rng();
      a[i] = (T)(long long)((__int128)(r % ((unsigned __int128)m * 2)) - m);
    } else {
      a[i] = (T)rng();
    }
  }
  for (int i = 0; i < k; ++i) {
    if constexpr (library3372::internal::is_signed_integer_v<T>) {
      unsigned __int128 r = ((unsigned __int128)rng() << 64) ^ rng();
      b[i] = (T)(long long)((__int128)(r % ((unsigned __int128)m * 2)) - m);
    } else {
      b[i] = (T)rng();
    }
  }
  assert(convolution<m>(a, b) == naive_convolution_mod64<m>(a, b));
  if (n <= 256) {
    assert(convolution<m>(a, a) == naive_convolution_mod64<m>(a, a));
  }
}

inline void test_64bit_primes(std::mt19937_64& rng) {
  // 2281701377 = 17 * 2^27 + 1 (rank2 = 27, just above 2^31 - 1)
  // 4179340454199820289 = 29 * 2^57 + 1 (rank2 = 57)
  // 1945555039024054273 = 27 * 2^56 + 1 (rank2 = 56)
  // 9223372036737335297 = 549755813881 * 2^24 + 1 (rank2 = 24, near LLONG_MAX)
  for (auto [n, k] : std::vector<std::pair<int, int>>{{1, 1},
                                                      {1, 70},
                                                      {20, 20},
                                                      {21, 21},
                                                      {60, 60},
                                                      {61, 61},
                                                      {65, 130},
                                                      {256, 257},
                                                      {8200, 61},
                                                      {16400, 61}}) {
    test_64bit_prime_pair<2281701377LL, long long>(rng, n, k);
    test_64bit_prime_pair<4179340454199820289LL, long long>(rng, n, k);
    test_64bit_prime_pair<1945555039024054273LL, unsigned long long>(rng, n, k);
    test_64bit_prime_pair<9223372036737335297LL, long long>(rng, n, k);
    test_64bit_prime_pair<4179340454199820289LL, __int128>(rng, n, k);
    test_64bit_prime_pair<9223372036737335297LL, unsigned __int128>(rng, n, k);
  }
  // Large-length self-convolution (z = 16384, exercises same_input + blocking)
  {
    constexpr long long m64 = 4179340454199820289LL;
    std::vector<long long> a_large(8200);
    for (int i = 0; i < 8200; ++i) {
      a_large[i] = (long long)(rng() % (unsigned long long)m64);
    }
    std::vector<long long> a_copy = a_large;
    assert(convolution<m64>(a_large, a_large) ==
           convolution<m64>(a_large, a_copy));
  }
  // Extreme signed and unsigned integer bounds for 64-bit prime
  {
    constexpr long long m64 = 9223372036737335297LL;
    std::vector<long long> lla(70, LLONG_MIN), llb(70, LLONG_MAX);
    assert(convolution<m64>(lla, llb) ==
           naive_convolution_mod64<m64>(lla, llb));

    std::vector<unsigned long long> ulla(70, ULLONG_MAX), ullb(70, ULLONG_MAX);
    assert(convolution<m64>(ulla, ullb) ==
           naive_convolution_mod64<m64>(ulla, ullb));

    const __int128 i128_min = (__int128)((unsigned __int128)1 << 127);
    const unsigned __int128 u128_max = ~(unsigned __int128)0;
    std::vector<__int128> ia(70, i128_min), ib(70, ~i128_min);
    assert(convolution<m64>(ia, ib) == naive_convolution_mod64<m64>(ia, ib));

    std::vector<unsigned __int128> uia(70, u128_max), uib(70, u128_max - 1);
    assert(convolution<m64>(uia, uib) ==
           naive_convolution_mod64<m64>(uia, uib));
  }
  // Trigger sum >= 2^126 reduction inside 64-bit naive convolution.
  {
    constexpr long long m64 = 9223372036737335297LL;
    std::vector<long long> a_naive(20, m64 - 1);
    std::vector<long long> b_naive(20, m64 - 1);
    assert(convolution<m64>(a_naive, b_naive) ==
           naive_convolution_mod64<m64>(a_naive, b_naive));
  }
  std::vector<long long> a(128, 9223372036737335296LL);
  std::vector<long long> b(128, 9223372036737335296LL);
  assert(convolution<9223372036737335297LL>(a, b) ==
         naive_convolution_mod64<9223372036737335297LL>(a, b));
}

inline void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] {
    std::vector<int> a{1, 2};
    std::vector<int> b{3, 4};
    (void)convolution<3>(a, b);
  });
  expect_abort([] {
    std::vector<StaticModint<1000000007>> a{1, 2};
    std::vector<StaticModint<1000000007>> b{3, 4};
    (void)convolution(a, b);
  });
  expect_abort([] {
    std::vector<long long> a{1, 2};
    std::vector<long long> b{3, 4};
    (void)convolution<1000000000000000003LL>(a, b);
  });
  // Non-prime moduli (32-bit and 64-bit).
  expect_abort([] {
    std::vector<int> a{1};
    std::vector<int> b{1};
    (void)convolution<9>(a, b);
  });
  expect_abort([] {
    std::vector<StaticModint<15>> a{1};
    std::vector<StaticModint<15>> b{1};
    (void)convolution(a, b);
  });
  expect_abort([] {
    std::vector<long long> a{1};
    std::vector<long long> b{1};
    (void)convolution<4294967297LL>(a, b);
  });
#endif
}

inline void run_all_convolution_tests() {
  test_invalid_inputs();
  std::mt19937_64 rng(0x9e3779b97f4a7c15ULL);
  test_empty_and_small();
  test_default_mod_and_types(rng);
  test_various_primes_and_sizes(rng);
  test_64bit_primes(rng);
}

}  // namespace library3372_test

#endif  // LIBRARY3372_TESTS_MATH_CONVOLUTION_TEST_COMMON_HPP_
