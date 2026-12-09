// Repository: Library3372
// File: tests/math/convolution_ll_test_common.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/math/convolution_ll_test_common.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_TESTS_MATH_CONVOLUTION_LL_TEST_COMMON_HPP_
#define LIBRARY3372_TESTS_MATH_CONVOLUTION_LL_TEST_COMMON_HPP_

#include <cassert>
#include <climits>
#include <random>
#include <utility>
#include <vector>

#include "library3372/internal/test/death_test.hpp"
#include "library3372/math/convolution_ll.hpp"

namespace library3372_test {

using library3372::convolution_ll;

inline std::vector<long long> naive_convolution_ll(
    const std::vector<long long>& a, const std::vector<long long>& b) {
  if (a.empty() || b.empty()) return {};
  int n = (int)a.size();
  int k = (int)b.size();
  std::vector<long long> c(n + k - 1, 0);
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < k; ++j) {
      c[i + j] =
          (long long)((unsigned long long)c[i + j] +
                      (unsigned long long)a[i] * (unsigned long long)b[j]);
    }
  }
  return c;
}

inline void test_convolution_ll_empty_and_small() {
  assert(convolution_ll(std::vector<long long>{}, std::vector<long long>{})
             .empty());
  assert(convolution_ll(std::vector<long long>{1}, std::vector<long long>{})
             .empty());
  assert(convolution_ll(std::vector<long long>{}, std::vector<long long>{2})
             .empty());
  std::vector<long long> a{3, -4}, b{5, 6};
  assert(convolution_ll(a, b) == naive_convolution_ll(a, b));
}

inline void test_convolution_ll_random_and_boundary(std::mt19937_64& rng) {
  const std::pair<int, int> sizes[] = {
      {1, 1},     {1, 80},     {60, 60},    {60, 150},   {61, 61},   {64, 65},
      {120, 120}, {120, 200},  {121, 121},  {128, 129},  {256, 257}, {400, 450},
      {8200, 61}, {16400, 61}, {8200, 120}, {8200, 121}, {180, 180}, {181, 181},
  };
  // Keep elements within [-10^7, 10^7] so that even self-convolution of length
  // 16400 satisfies |c_k| <= 16400 * 10^14 = 1.64 * 10^18 <= CRT limit.
  std::uniform_int_distribution<long long> dist(-10000000LL, 10000000LL);
  for (auto [n, k] : sizes) {
    std::vector<long long> a(n), b(k);
    for (int i = 0; i < n; ++i) {
      a[i] = dist(rng);
    }
    for (int i = 0; i < k; ++i) {
      b[i] = dist(rng);
    }
    assert(convolution_ll(a, b) == naive_convolution_ll(a, b));
    if (n <= 1024) {
      assert(convolution_ll(a, a) == naive_convolution_ll(a, a));
    } else {
      std::vector<long long> a_copy = a;
      assert(convolution_ll(a, a) == convolution_ll(a, a_copy));
    }
  }

  // Extreme values within 2-prime CRT range on both naive (len <= 120) and NTT
  // (len >= 121) paths.
  {
    constexpr long long limit = 2252081290784276480LL;
    std::vector<long long> s1{limit, -limit, 0, 1, -1};
    std::vector<long long> s2{1};
    assert(convolution_ll(s1, s2) == naive_convolution_ll(s1, s2));

    for (int len : {64, 121, 128}) {
      std::vector<long long> a(len, 0), b(len, 0);
      a[0] = limit;
      b[0] = 1;
      a[len - 1] = -limit;
      b[len - 1] = 1;
      a[len / 2 - 1] = -1;
      b[len / 2] = 1;
      assert(convolution_ll(a, b) == naive_convolution_ll(a, b));

      std::vector<long long> neg_a(len, 0), neg_b(len, 0);
      neg_a[0] = -limit;
      neg_b[0] = 1;
      assert(convolution_ll(neg_a, neg_b) ==
             naive_convolution_ll(neg_a, neg_b));
    }
  }
  {
    std::vector<long long> a(125, 100000000LL), b(125, -100000000LL);
    assert(convolution_ll(a, b) == naive_convolution_ll(a, b));
  }
  // Cancellation from huge intermediate terms into CRT range on both naive and
  // NTT paths.
  for (int len : {64, 128}) {
    std::vector<long long> a(len, 1000000000000LL), b(len, 0);
    b[0] = 1000000LL;
    b[1] = -1000000LL;
    assert(convolution_ll(a, b) == naive_convolution_ll(a, b));
  }
}

inline void test_invalid_inputs() {
#ifndef NDEBUG
#ifdef LIBRARY3372_DEBUG
  using library3372::internal::expect_abort;
  expect_abort([] {
    constexpr long long over = 2252081290784276481LL;
    std::vector<long long> a(192, 0), b(192, 0);
    a[0] = over;
    b[0] = 1;
    (void)convolution_ll(a, b);
  });
  expect_abort([] {
    std::vector<long long> a(192, 1000000000LL);
    std::vector<long long> b(192, 1000000000LL);
    (void)convolution_ll(a, b);
  });
  expect_abort([] {
    std::vector<long long> a{LLONG_MAX}, b{2};
    (void)convolution_ll(a, b);
  });
  expect_abort([] {
    std::vector<long long> a{LLONG_MIN}, b{-1};
    (void)convolution_ll(a, b);
  });
  expect_abort([] {
    std::vector<long long> a{10000000000LL, 10000000000LL};
    std::vector<long long> b{1000000000LL, 1000000000LL};
    (void)convolution_ll(a, b);
  });
#endif
#endif
}

inline void run_all_convolution_ll_tests() {
  test_invalid_inputs();
  std::mt19937_64 rng(0x9e3779b97f4a7c15ULL);
  test_convolution_ll_empty_and_small();
  test_convolution_ll_random_and_boundary(rng);
}

}  // namespace library3372_test

#endif  // LIBRARY3372_TESTS_MATH_CONVOLUTION_LL_TEST_COMMON_HPP_
