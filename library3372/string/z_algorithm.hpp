// Repository: Library3372
// File: library3372/string/z_algorithm.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/string/z_algorithm.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_STRING_Z_ALGORITHM_HPP_
#define LIBRARY3372_LIBRARY3372_STRING_Z_ALGORITHM_HPP_

#include <cassert>
#include <concepts>
#include <functional>
#include <string_view>
#include <vector>

namespace library3372 {
namespace internal_z_algorithm {

// Z Algorithm
// https://cp-algorithms.com/string/z-function.html
template <typename Seq, typename Eq>
std::vector<int> z_algorithm_impl(const Seq& s, Eq eq) {
  assert((unsigned long long)s.size() < (1ULL << 30));
  int n = (int)s.size();
  if (n == 0) return {};

  std::vector<int> z(n);
  z[0] = n;
  int l = 0;
  int r = 0;
  for (int i = 1; i < n; ++i) {
    int k = 0;
    if (i < r) {
      k = z[i - l];
      if (k < r - i) {
        z[i] = k;
        continue;
      }
      k = r - i;
    } else if (!eq(s[0], s[i])) {
      continue;
    } else {
      k = 1;
    }
    while (i + k < n && eq(s[k], s[i + k])) {
      ++k;
    }
    z[i] = k;
    if (i + k > r) {
      l = i;
      r = i + k;
    }
  }
  return z;
}

template <typename Seq> std::vector<int> z_algorithm_default_eq(const Seq& s) {
  auto eq = [](const auto& a, const auto& b) -> bool {
    if constexpr (std::equality_comparable<typename Seq::value_type>) {
      return a == b;
    } else {
      return !(a < b) && !(b < a);
    }
  };
  return z_algorithm_impl(s, eq);
}

}  // namespace internal_z_algorithm

inline std::vector<int> z_algorithm(std::string_view s) {
  return internal_z_algorithm::z_algorithm_default_eq(s);
}

template <typename T>
  requires(std::equality_comparable<T> ||
           std::predicate<std::less<>, const T&, const T&>)
std::vector<int> z_algorithm(const std::vector<T>& s) {
  return internal_z_algorithm::z_algorithm_default_eq(s);
}

template <typename T, typename Eq>
  requires std::predicate<Eq&, const T&, const T&>
std::vector<int> z_algorithm(const std::vector<T>& s, Eq eq) {
  return internal_z_algorithm::z_algorithm_impl(s, eq);
}

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_STRING_Z_ALGORITHM_HPP_
