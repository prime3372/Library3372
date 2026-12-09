// Repository: Library3372
// File: tests/math/isqrt_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/math/isqrt_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/math/isqrt.hpp"

#include <cassert>
#include <climits>
#include <limits>
#include <random>

#include "library3372/internal/test/death_test.hpp"

namespace {

using library3372::isqrt;

template <typename T>
concept CanIsqrt = requires(T x) { isqrt(x); };

static_assert(CanIsqrt<bool>);
static_assert(CanIsqrt<char>);
static_assert(CanIsqrt<wchar_t>);
static_assert(CanIsqrt<char8_t>);
static_assert(CanIsqrt<char16_t>);
static_assert(CanIsqrt<char32_t>);
static_assert(CanIsqrt<__int128>);
static_assert(CanIsqrt<unsigned __int128>);
static_assert(!CanIsqrt<float>);
static_assert(!CanIsqrt<double>);
static_assert(!CanIsqrt<long double>);
static_assert(!CanIsqrt<__float128>);
static_assert(!CanIsqrt<int*>);

template <typename T> constexpr bool verify_isqrt(T n) {
  T s = isqrt(n);
  unsigned __int128 un = (unsigned __int128)n;
  unsigned __int128 us = (unsigned __int128)s;
  if (us * us > un) return false;
  if (us < std::numeric_limits<unsigned long long>::max()) {
    if ((us + 1) * (us + 1) <= un) return false;
  }
  return true;
}

template <typename T> constexpr void check_isqrt(T n) {
  assert(verify_isqrt(n));
}

constexpr bool test_constexpr() {
  if (!verify_isqrt(false) || !verify_isqrt(true)) return false;
  if (!verify_isqrt((char)0) || !verify_isqrt((char)15) ||
      !verify_isqrt((char)127)) {
    return false;
  }
  if (!verify_isqrt((signed char)0) || !verify_isqrt((signed char)100)) {
    return false;
  }
  if (!verify_isqrt((unsigned char)255)) return false;
  if (!verify_isqrt((short)32767)) return false;
  if (!verify_isqrt((unsigned short)65535)) return false;
  if (!verify_isqrt(u8'\x7f')) return false;
  if (!verify_isqrt(u'\uFFFF')) return false;
  if (!verify_isqrt(U'\x10000')) return false;
  if (!verify_isqrt(L'\x100')) return false;
  if (!verify_isqrt(0) || !verify_isqrt(1) || !verify_isqrt(8) ||
      !verify_isqrt(9)) {
    return false;
  }
  if (!verify_isqrt(INT_MAX)) return false;
  if (!verify_isqrt(UINT_MAX)) return false;
  if (!verify_isqrt(LLONG_MAX)) return false;
  if (!verify_isqrt(ULLONG_MAX)) return false;

  constexpr unsigned __int128 u128_max = ~(unsigned __int128)0;
  constexpr __int128 i128_max = (__int128)(u128_max >> 1);
  if (!verify_isqrt(i128_max)) return false;
  if (!verify_isqrt(u128_max)) return false;
  if (!verify_isqrt((unsigned __int128)1 << 64)) return false;
  if (!verify_isqrt(((unsigned __int128)1 << 64) - 1)) return false;
  return true;
}

template <typename T> void test_small_type() {
  using Lim = std::numeric_limits<T>;
  for (int v = 0; v <= (int)Lim::max(); ++v) {
    check_isqrt((T)v);
  }
}

void test_all_types_and_boundaries() {
  static_assert(test_constexpr());

  assert(isqrt(false) == false);
  assert(isqrt(true) == true);

  test_small_type<char>();
  test_small_type<signed char>();
  test_small_type<unsigned char>();
  test_small_type<short>();
  test_small_type<unsigned short>();
  check_isqrt(u8'\x7f');
  check_isqrt(u'\uFFFF');
  check_isqrt(U'\x123456');
  check_isqrt(L'\x123456');

  for (int v = 0; v <= 10000; ++v) {
    check_isqrt(v);
  }
  for (unsigned int v = 0; v <= 10000; ++v) {
    check_isqrt(v);
  }

  // Around 16-bit, 32-bit, 53-bit, 64-bit, 128-bit boundaries
  for (long long k : {46340LL, 46341LL, 65535LL, 65536LL, 3037000499LL}) {
    unsigned long long base = (unsigned long long)k * (unsigned long long)k;
    for (long long d = -3; d <= 3; ++d) {
      unsigned long long u = base + (unsigned long long)d;
      if (d < 0 && base < (unsigned long long)(-d)) continue;
      check_isqrt(u);
      if (u <= (unsigned long long)LLONG_MAX) check_isqrt((long long)u);
      if (u <= (unsigned long long)INT_MAX) check_isqrt((int)u);
      if (u <= (unsigned long long)UINT_MAX) check_isqrt((unsigned int)u);
    }
  }

  for (int e = 0; e <= 63; ++e) {
    unsigned long long p = 1ULL << e;
    for (long long d = -3; d <= 3; ++d) {
      if (d < 0 && p < (unsigned long long)(-d)) continue;
      unsigned long long u = p + (unsigned long long)d;
      check_isqrt(u);
      if (u <= (unsigned long long)LLONG_MAX) check_isqrt((long long)u);
      check_isqrt((unsigned __int128)u);
      check_isqrt((__int128)u);
    }
  }

  check_isqrt((long)0);
  check_isqrt(LONG_MAX);
  check_isqrt(ULONG_MAX);
  check_isqrt(LLONG_MAX);
  check_isqrt(ULLONG_MAX);
  for (unsigned long long u = ULLONG_MAX - 20; u < ULLONG_MAX; ++u) {
    check_isqrt(u);
  }
  for (long long v = LLONG_MAX - 20; v < LLONG_MAX; ++v) {
    check_isqrt(v);
  }

  // 128-bit boundaries
  const unsigned __int128 u128_max = ~(unsigned __int128)0;
  const __int128 i128_max = (__int128)(u128_max >> 1);
  check_isqrt(u128_max);
  check_isqrt(i128_max);
  for (unsigned __int128 d = 0; d <= 20; ++d) {
    check_isqrt(u128_max - d);
    check_isqrt(i128_max - (__int128)d);
  }
  for (int e = 64; e <= 127; ++e) {
    unsigned __int128 p = (unsigned __int128)1 << e;
    for (int d = -3; d <= 3; ++d) {
      unsigned __int128 u = p + (unsigned __int128)(__int128)d;
      check_isqrt(u);
      if (u <= (unsigned __int128)i128_max) check_isqrt((__int128)u);
    }
  }
  for (unsigned __int128 k :
       {(unsigned __int128)1 << 32, ((unsigned __int128)1 << 63) - 1,
        (unsigned __int128)1 << 63, ((unsigned __int128)1 << 64) - 1}) {
    unsigned __int128 base = k * k;
    for (int d = -3; d <= 3; ++d) {
      if (d > 0 && u128_max - base < (unsigned __int128)d) continue;
      unsigned __int128 u = base + (unsigned __int128)(__int128)d;
      check_isqrt(u);
      if (u <= (unsigned __int128)i128_max) check_isqrt((__int128)u);
    }
  }
}

void test_random(std::mt19937_64& rng) {
  std::uniform_int_distribution<unsigned int> d32(0U, UINT_MAX);
  for (int i = 0; i < 10000; ++i) {
    unsigned int u = d32(rng);
    check_isqrt(u);
    check_isqrt((int)(u & (unsigned int)INT_MAX));
  }

  std::uniform_int_distribution<unsigned long long> d64(0ULL, ULLONG_MAX);
  for (int i = 0; i < 10000; ++i) {
    unsigned long long u = d64(rng);
    check_isqrt(u);
    check_isqrt((long long)(u & (unsigned long long)LLONG_MAX));
  }

  for (int i = 0; i < 5000; ++i) {
    unsigned __int128 u = ((unsigned __int128)d64(rng) << 64) | d64(rng);
    check_isqrt(u);
    check_isqrt((__int128)(u >> 1));
  }
}

void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] { (void)isqrt(-1); });
  expect_abort([] { (void)isqrt(-1LL); });
  expect_abort([] { (void)isqrt((__int128)-1); });
#endif
}

}  // namespace

int main() {
  test_invalid_inputs();
  test_all_types_and_boundaries();

  std::mt19937_64 rng(0x3c6ef372fe94f82aULL);
  test_random(rng);
  return 0;
}
