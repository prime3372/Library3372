// Repository: Library3372
// File: tests/math/convolution_mod_2_64_test_common.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/math/convolution_mod_2_64_test_common.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_TESTS_MATH_CONVOLUTION_MOD_2_64_TEST_COMMON_HPP_
#define LIBRARY3372_TESTS_MATH_CONVOLUTION_MOD_2_64_TEST_COMMON_HPP_

#include <cassert>
#include <climits>
#include <random>
#include <utility>
#include <vector>

#include "library3372/math/convolution_mod_2_64.hpp"

namespace library3372_test {

using library3372::convolution_mod_2_64;

template <typename T>
std::vector<T> naive_convolution_mod_2_64(const std::vector<T>& a,
                                          const std::vector<T>& b) {
  if (a.empty() || b.empty()) return {};
  int n = (int)a.size();
  int k = (int)b.size();
  std::vector<T> c(n + k - 1);
  for (int i = 0; i < n; ++i) {
    unsigned long long av = (unsigned long long)a[i];
    for (int j = 0; j < k; ++j) {
      unsigned long long cur = (unsigned long long)c[i + j];
      c[i + j] = (T)(cur + av * (unsigned long long)b[j]);
    }
  }
  return c;
}

template <typename T>
void test_mod_2_64_pair(std::mt19937_64& rng, int n, int k) {
  std::vector<T> a(n), b(k);
  for (int i = 0; i < n; ++i) {
    a[i] = (T)rng();
  }
  for (int i = 0; i < k; ++i) {
    b[i] = (T)rng();
  }
  assert(convolution_mod_2_64(a, b) == naive_convolution_mod_2_64(a, b));
  if (n <= 256) {
    assert(convolution_mod_2_64(a, a) == naive_convolution_mod_2_64(a, a));
  } else {
    std::vector<T> a_copy = a;
    assert(convolution_mod_2_64(a, a) == convolution_mod_2_64(a, a_copy));
  }
}

template <typename T>
concept can_call_convolution_mod_2_64 =
    requires(const std::vector<T>& a, const std::vector<T>& b) {
      convolution_mod_2_64(a, b);
    };

static_assert(can_call_convolution_mod_2_64<long long>);
static_assert(can_call_convolution_mod_2_64<unsigned long long>);
static_assert(!can_call_convolution_mod_2_64<int>);
static_assert(!can_call_convolution_mod_2_64<unsigned int>);
static_assert(!can_call_convolution_mod_2_64<short>);
static_assert(!can_call_convolution_mod_2_64<bool>);
static_assert(!can_call_convolution_mod_2_64<__int128>);
static_assert(!can_call_convolution_mod_2_64<double>);

inline void run_convolution_mod_2_64_tests() {
  assert(convolution_mod_2_64(std::vector<unsigned long long>{},
                              std::vector<unsigned long long>{})
             .empty());
  assert(convolution_mod_2_64(std::vector<unsigned long long>{1ULL},
                              std::vector<unsigned long long>{})
             .empty());
  assert(convolution_mod_2_64(std::vector<unsigned long long>{},
                              std::vector<unsigned long long>{2ULL})
             .empty());

  std::vector<unsigned long long> edge_a(200, ULLONG_MAX);
  std::vector<unsigned long long> edge_b(200, ULLONG_MAX);
  assert(convolution_mod_2_64(edge_a, edge_b) ==
         naive_convolution_mod_2_64(edge_a, edge_b));

  std::vector<long long> neg_a(100, LLONG_MIN);
  std::vector<long long> neg_b(100, -1LL);
  assert(convolution_mod_2_64(neg_a, neg_b) ==
         naive_convolution_mod_2_64(neg_a, neg_b));

  std::mt19937_64 rng(0x98765432abcdef01ULL);
  for (auto [n, k] : std::vector<std::pair<int, int>>{{1, 1},
                                                      {1, 100},
                                                      {60, 60},
                                                      {60, 128},
                                                      {61, 61},
                                                      {65, 130},
                                                      {128, 128},
                                                      {256, 257},
                                                      {300, 300},
                                                      {300, 400},
                                                      {301, 301},
                                                      {512, 513},
                                                      {8200, 61},
                                                      {8200, 300},
                                                      {8200, 301},
                                                      {16400, 61}}) {
    test_mod_2_64_pair<unsigned long long>(rng, n, k);
    test_mod_2_64_pair<long long>(rng, n, k);
  }
}

}  // namespace library3372_test

#endif  // LIBRARY3372_TESTS_MATH_CONVOLUTION_MOD_2_64_TEST_COMMON_HPP_
