// Repository: Library3372
// File: tests/math/sqrt_mod_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/math/sqrt_mod_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/math/sqrt_mod.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <optional>
#include <random>
#include <vector>

#include "library3372/internal/test/death_test.hpp"
#include "library3372/math/is_prime.hpp"

namespace {

using library3372::is_prime;
using library3372::sqrt_mod;

constexpr long long norm_mod(long long a, long long p) {
  long long r = a % p;
  return r < 0 ? r + p : r;
}

constexpr long long pow_mod_128(long long a, long long e, long long p) {
  unsigned __int128 res = 1;
  unsigned __int128 base = (unsigned long long)norm_mod(a, p);
  unsigned long long exp = (unsigned long long)e;
  unsigned long long mod = (unsigned long long)p;
  while (exp > 0) {
    if (exp & 1ULL) res = (res * base) % mod;
    base = (base * base) % mod;
    exp >>= 1;
  }
  return (long long)res;
}

constexpr bool verify_sqrt_constexpr(long long a, long long p) {
  auto got = sqrt_mod(a, p);
  long long rem = norm_mod(a, p);
  if (rem == 0) return got.has_value() && *got == 0;
  if (p == 2) return got.has_value() && *got == 1;
  long long leg = pow_mod_128(rem, (p - 1) >> 1, p);
  if (leg == 1) {
    if (!got.has_value() || *got < 0 || *got > p / 2) return false;
    unsigned __int128 sq =
        (unsigned __int128)(*got) * (unsigned __int128)(*got);
    return (long long)(sq % (unsigned long long)p) == rem;
  }
  return leg == p - 1 && !got.has_value();
}

constexpr bool test_constexpr() {
  for (long long a : {0LL, 1LL, -1LL, LLONG_MIN, LLONG_MAX}) {
    if (!verify_sqrt_constexpr(a, 2)) return false;
  }
  for (long long a : {0LL, 1LL, 2LL, -2LL}) {
    if (!verify_sqrt_constexpr(a, 3)) return false;
  }
  for (long long a : {0LL, 1LL, 2LL, 3LL, 4LL}) {
    if (!verify_sqrt_constexpr(a, 5)) return false;
  }
  if (!verify_sqrt_constexpr(5, 11) || !verify_sqrt_constexpr(2, 11)) {
    return false;
  }
  if (!verify_sqrt_constexpr(2, 17) || !verify_sqrt_constexpr(3, 17)) {
    return false;
  }

  // 32-bit primes: s = 23 and s = 1
  if (!verify_sqrt_constexpr(7, 998244353LL)) return false;
  if (!verify_sqrt_constexpr(3, 998244353LL)) return false;
  if (!verify_sqrt_constexpr(-1, 1000000007LL)) return false;
  if (!verify_sqrt_constexpr(4, 1000000007LL)) return false;

  // 64-bit primes
  constexpr long long p61 = (1LL << 61) - 1;
  if (!verify_sqrt_constexpr(1000000000000000000LL, p61)) return false;
  if (!verify_sqrt_constexpr(-1, p61)) return false;

  constexpr long long p64 = 9223372036854775783LL;
  if (!verify_sqrt_constexpr(-1, p64)) return false;
  if (!verify_sqrt_constexpr(9, p64)) return false;

  // 64-bit prime with large 2-adic valuation: p = 29 * 2^57 + 1
  constexpr long long p_proth = (29LL << 57) + 1;
  if (!is_prime(p_proth)) return false;
  if (!verify_sqrt_constexpr(4, p_proth)) return false;
  if (!verify_sqrt_constexpr(16, p_proth)) return false;
  if (!verify_sqrt_constexpr(3, p_proth)) return false;

  // s >= 3 with t == 1 (10 = 16^2 mod 41, 10^5 == 1 mod 41)
  if (!verify_sqrt_constexpr(10, 41)) return false;
  return true;
}

void verify_with_euler(long long a, long long p) {
  auto res = sqrt_mod(a, p);
  long long rem = norm_mod(a, p);
  if (rem == 0) {
    assert(res.has_value() && *res == 0);
    return;
  }
  if (p == 2) {
    assert(res.has_value() && *res == 1);
    return;
  }
  long long leg = pow_mod_128(rem, (p - 1) >> 1, p);
  if (leg == 1) {
    assert(res.has_value());
    assert(0 <= *res && *res <= p / 2);
    unsigned __int128 sq =
        (unsigned __int128)(*res) * (unsigned __int128)(*res);
    assert((long long)(sq % (unsigned long long)p) == rem);
  } else {
    assert(leg == p - 1);
    assert(!res.has_value());
  }
}

void test_exhaustive_small() {
  static_assert(test_constexpr());

  for (long long p = 2; p <= 200; ++p) {
    if (!is_prime(p)) continue;
    std::vector<std::optional<long long>> expected((int)p);
    for (int x = 0; x < p; ++x) {
      int sq = (x * x) % (int)p;
      if (!expected[sq].has_value()) expected[sq] = x;
    }
    for (long long a = -2 * p; a <= 2 * p; ++a) {
      int rem = (int)norm_mod(a, p);
      assert(sqrt_mod(a, p) == expected[rem]);
    }
  }
}

void test_special_primes(std::mt19937_64& rng) {
  // Include primes with various s = v2(p - 1) and large least QNR
  const long long primes[] = {
      2LL,
      3LL,
      5LL,
      7LL,
      13LL,
      17LL,
      41LL,
      73LL,
      97LL,
      193LL,
      257LL,
      433LL,
      1321LL,
      4729LL,
      65537LL,
      998244353LL,
      1000000007LL,
      (1LL << 31) - 1,
      (1LL << 61) - 1,
      (29LL << 57) + 1,
      (27LL << 56) + 1,
      9223372036854775783LL,
  };

  for (long long p : primes) {
    assert(is_prime(p));
    const long long special_a[] = {
        LLONG_MIN,
        LLONG_MIN + 1,
        -p - 1,
        -p,
        -p + 1,
        -2,
        -1,
        0,
        1,
        2,
        3,
        p - 1,
        p,
        p + 1,
        LLONG_MAX - 1,
        LLONG_MAX,
    };
    for (long long a : special_a) {
      verify_with_euler(a, p);
    }

    std::uniform_int_distribution<long long> dist_x(0, p - 1);
    std::uniform_int_distribution<long long> dist_all(LLONG_MIN, LLONG_MAX);
    for (int i = 0; i < 100; ++i) {
      long long x = dist_x(rng);
      unsigned __int128 sq = (unsigned __int128)x * (unsigned __int128)x;
      long long a = (long long)(sq % (unsigned long long)p);
      long long expected = std::min(x, p - x);
      assert(sqrt_mod(a, p) == expected);
      if (a > 0) assert(sqrt_mod(a - p, p) == expected);
      if (a <= LLONG_MAX - p) assert(sqrt_mod(a + p, p) == expected);

      verify_with_euler(dist_all(rng), p);
    }
  }
}

void test_random_primes(std::mt19937_64& rng) {
  auto next_prime = [](long long x) {
    x |= 1LL;
    while (!is_prime(x)) x += 2;
    return x;
  };

  std::uniform_int_distribution<long long> p32_dist(100000000LL, 2000000000LL);
  std::uniform_int_distribution<long long> p64_dist(1000000000000000000LL,
                                                    9223372036854775000LL);
  for (int t = 0; t < 40; ++t) {
    long long p = next_prime(t < 20 ? p32_dist(rng) : p64_dist(rng));
    std::uniform_int_distribution<long long> dist_x(0, p - 1);
    for (int i = 0; i < 50; ++i) {
      long long x = dist_x(rng);
      unsigned __int128 sq = (unsigned __int128)x * (unsigned __int128)x;
      long long a = (long long)(sq % (unsigned long long)p);
      assert(sqrt_mod(a, p) == std::min(x, p - x));
      verify_with_euler(dist_x(rng), p);
    }
  }
}

void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] { (void)sqrt_mod(1, -3); });
  expect_abort([] { (void)sqrt_mod(1, 0); });
  expect_abort([] { (void)sqrt_mod(1, 1); });
  expect_abort([] { (void)sqrt_mod(1, 4); });
  expect_abort([] { (void)sqrt_mod(1, 100); });
#ifdef LIBRARY3372_DEBUG
  expect_abort([] { (void)sqrt_mod(1, 9); });
  expect_abort([] { (void)sqrt_mod(2, 15); });
  expect_abort([] { (void)sqrt_mod(3, 561); });
  expect_abort([] { (void)sqrt_mod(5, 1000000009LL * 1000000007LL); });
#endif
#endif
}

}  // namespace

int main() {
  test_invalid_inputs();
  test_exhaustive_small();

  std::mt19937_64 rng(0x243f6a8885a308d3ULL);
  test_special_primes(rng);
  test_random_primes(rng);
  return 0;
}
