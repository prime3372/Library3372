// Repository: Library3372
// File: tests/math/enumerate_divisors_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/math/enumerate_divisors_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/math/enumerate_divisors.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

#include "library3372/internal/test/death_test.hpp"
#include "library3372/math/factorize.hpp"
#include "library3372/math/is_prime.hpp"

namespace {

using library3372::enumerate_divisors;
using library3372::factorize;
using library3372::is_prime;

constexpr std::vector<long long> naive_enumerate_divisors(long long n) {
  std::vector<long long> small;
  std::vector<long long> large;
  for (long long d = 1; d <= n / d; ++d) {
    if (n % d == 0) {
      small.push_back(d);
      if (d != n / d) large.push_back(n / d);
    }
  }
  for (int i = (int)large.size() - 1; i >= 0; --i) {
    small.push_back(large[(unsigned int)i]);
  }
  return small;
}

constexpr bool verify_divisors_constexpr(long long n) {
  auto divs = enumerate_divisors(n);
  if (divs.empty()) return false;
  if (divs.front() != 1 || divs.back() != n) return false;
  for (unsigned int i = 0; i < (unsigned int)divs.size(); ++i) {
    if (n % divs[i] != 0) return false;
    if (i > 0 && divs[i - 1] >= divs[i]) return false;
  }
  long long expected_cnt = 1;
  for (const auto& [p, e] : factorize(n)) {
    expected_cnt *= e + 1;
  }
  return (long long)divs.size() == expected_cnt;
}

constexpr bool test_constexpr_small() {
  for (long long n : {1LL, 2LL, 6LL, 12LL, 36LL, 360LL, 1369LL, 32767LL,
                      32768LL, 32771LL, 998244353LL}) {
    if (enumerate_divisors(n) != naive_enumerate_divisors(n)) return false;
  }
  return true;
}

void verify_divisors(long long n) {
  auto divs = enumerate_divisors(n);
  assert(!divs.empty());
  assert(divs.front() == 1);
  assert(divs.back() == n);

  const int m = (int)divs.size();
  for (int i = 0; i < m; ++i) {
    assert(divs[(unsigned int)i] >= 1);
    assert(n % divs[(unsigned int)i] == 0);
    if (i > 0) assert(divs[(unsigned int)(i - 1)] < divs[(unsigned int)i]);
    assert((__int128)divs[(unsigned int)i] * divs[(unsigned int)(m - 1 - i)] ==
           n);
  }

  long long expected_cnt = 1;
  for (const auto& [p, e] : factorize(n)) {
    expected_cnt *= e + 1;
  }
  assert((long long)m == expected_cnt);
}

void test_exhaustive_small() {
  static_assert(test_constexpr_small());
  static_assert(verify_divisors_constexpr(998244359987710471LL));
  static_assert(verify_divisors_constexpr(4611686014132420609LL));

  for (long long n = 1; n <= 5000; ++n) {
    assert(enumerate_divisors(n) == naive_enumerate_divisors(n));
  }
}

void test_special_cases() {
  // Powers of 2 and neighbors
  for (int k = 0; k <= 62; ++k) {
    long long n = 1LL << k;
    auto divs = enumerate_divisors(n);
    assert((int)divs.size() == k + 1);
    for (int i = 0; i <= k; ++i) {
      assert(divs[(unsigned int)i] == (1LL << i));
    }
    if (n - 1 >= 1) verify_divisors(n - 1);
    if (k < 62) verify_divisors(n + 1);
  }

  // Powers of small primes
  for (long long p : {3LL, 5LL, 7LL, 11LL, 13LL, 29LL, 37LL}) {
    long long cur = p;
    int e = 1;
    while (true) {
      auto divs = enumerate_divisors(cur);
      assert((int)divs.size() == e + 1);
      long long pw = 1;
      for (int i = 0; i <= e; ++i) {
        assert(divs[(unsigned int)i] == pw);
        if (i < e) pw *= p;
      }
      if (cur > LLONG_MAX / p) break;
      cur *= p;
      ++e;
    }
  }

  // Boundary around factorize trial-division threshold (2^15 = 32768)
  for (long long n = 32750; n <= 32790; ++n) {
    assert(enumerate_divisors(n) == naive_enumerate_divisors(n));
  }

  // Large primes
  for (long long p : {(1LL << 61) - 1, 9223372036854775783LL}) {
    assert(enumerate_divisors(p) == (std::vector<long long>{1LL, p}));
  }

  // Near LLONG_MAX
  for (long long x = LLONG_MAX - 20; x < LLONG_MAX; ++x) {
    verify_divisors(x);
  }
  verify_divisors(LLONG_MAX);

  // Primorial (product of first 15 primes)
  long long primorial = 1;
  for (long long p : {2LL, 3LL, 5LL, 7LL, 11LL, 13LL, 17LL, 19LL, 23LL, 29LL,
                      31LL, 37LL, 41LL, 43LL, 47LL}) {
    primorial *= p;
  }
  verify_divisors(primorial);

  // Highly composite number achieving maximum divisor count (161280) in
  // signed 64-bit integer range
  const long long hcn = 9200527969062830400LL;
  verify_divisors(hcn);
  assert(enumerate_divisors(hcn).size() == 161280);
}

void test_random(std::mt19937_64& rng) {
  std::uniform_int_distribution<long long> med_dist(5001LL, 100000000LL);
  for (int i = 0; i < 200; ++i) {
    long long n = med_dist(rng);
    assert(enumerate_divisors(n) == naive_enumerate_divisors(n));
  }

  std::uniform_int_distribution<long long> full_dist(1LL, LLONG_MAX);
  for (int i = 0; i < 200; ++i) {
    verify_divisors(full_dist(rng));
  }

  // Large semiprimes and prime squares
  std::uniform_int_distribution<long long> p_dist(1000000000LL, 3037000499LL);
  std::vector<long long> primes;
  primes.reserve(10);
  while ((int)primes.size() < 10) {
    long long p = p_dist(rng) | 1LL;
    while (p <= 3037000499LL && !is_prime(p)) p += 2;
    if (p <= 3037000499LL) primes.push_back(p);
  }
  for (int i = 0; i < (int)primes.size(); ++i) {
    long long p = primes[(unsigned int)i];
    assert(enumerate_divisors(p * p) ==
           (std::vector<long long>{1LL, p, p * p}));
    for (int j = i + 1; j < (int)primes.size(); ++j) {
      long long q = primes[(unsigned int)j];
      long long lo = std::min(p, q);
      long long hi = std::max(p, q);
      assert(enumerate_divisors(p * q) ==
             (std::vector<long long>{1LL, lo, hi, p * q}));
    }
  }
}

void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] { (void)enumerate_divisors(0LL); });
  expect_abort([] { (void)enumerate_divisors(-1LL); });
  expect_abort([] { (void)enumerate_divisors(LLONG_MIN); });
#endif
}

}  // namespace

int main() {
  test_invalid_inputs();
  test_exhaustive_small();
  test_special_cases();

  std::mt19937_64 rng(0x7c4b9e12a3d8f065ULL);
  test_random(rng);
  return 0;
}
