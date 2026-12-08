// Repository: Library3372
// File: library3372/string/lcp_array.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/string/lcp_array.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_STRING_LCP_ARRAY_HPP_
#define LIBRARY3372_LIBRARY3372_STRING_LCP_ARRAY_HPP_

#include <cassert>
#include <concepts>
#include <functional>
#include <string_view>
#include <type_traits>
#include <vector>

#include "library3372/string/suffix_array.hpp"

namespace library3372 {
namespace internal_lcp_array {

template <typename Seq, typename Eq>
std::vector<int> lcp_array_impl(const Seq& s, const std::vector<int>& sa,
                                Eq eq) {
  int n = (int)s.size();
  assert(n < (1 << 30));
  assert((int)sa.size() == n);
  if (n <= 1) {
    if (n == 1) assert(sa[0] == 0);
    return {};
  }

  std::vector<int> phi(n, -1);
  for (int i = 0; i < n - 1; ++i) {
    int p = sa[i];
    assert(0 <= p && p < n);
    assert(phi[p] == -1);
    phi[p] = sa[i + 1];
  }
  {
    int p = sa[n - 1];
    assert(0 <= p && p < n);
    assert(phi[p] == -1);
    phi[p] = n;
  }

  // Phi Algorithm (PLCP)
  // https://en.wikipedia.org/wiki/LCP_array
  int h = 0;
  for (int i = 0; i < n; ++i) {
    int j = phi[i];
    if (j == n) {
      h = 0;
      continue;
    }
    int limit = n - (i > j ? i : j);
    while (h < limit && eq(s[i + h], s[j + h])) ++h;
    phi[i] = h;
    if (h > 0) --h;
  }

  std::vector<int> lcp(n - 1);
  for (int i = 0; i < n - 1; ++i) {
    lcp[i] = phi[sa[i]];
  }
  return lcp;
}

#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
template <typename Seq, typename Less>
void verify_sa_order(const Seq& s, const std::vector<int>& sa,
                     const std::vector<int>& lcp, Less less) {
  int n = (int)s.size();
  for (int i = 0; i < n - 1; ++i) {
    int h = lcp[i];
    assert(sa[i + 1] + h < n);
    if (sa[i] + h < n) {
      assert(less(s[sa[i] + h], s[sa[i + 1] + h]));
    }
  }
}

template <typename Seq>
void verify_sa_prefix_order(const Seq& s, const std::vector<int>& sa,
                            const std::vector<int>& lcp) {
  int n = (int)s.size();
  for (int i = 0; i < n - 1; ++i) {
    assert(sa[i + 1] + lcp[i] < n);
  }
}
#endif

template <typename Seq>
std::vector<int> lcp_array_default_eq(const Seq& s,
                                      const std::vector<int>& sa) {
  auto eq = [](const auto& a, const auto& b) -> bool {
    if constexpr (std::equality_comparable<typename Seq::value_type>) {
      return a == b;
    } else {
      return !(a < b) && !(b < a);
    }
  };
  return lcp_array_impl(s, sa, eq);
}

template <typename T, typename Compare>
std::vector<int> lcp_array_with_compare(const std::vector<T>& s,
                                        const std::vector<int>& sa,
                                        Compare compare) {
  constexpr bool is_default_less =
      std::same_as<std::decay_t<Compare>, std::less<>> ||
      std::same_as<std::decay_t<Compare>, std::less<T>>;
  if constexpr (is_default_less) {
    return lcp_array_default_eq(s, sa);
  } else {
    auto eq = [&](const T& a, const T& b) -> bool {
      return !compare(a, b) && !compare(b, a);
    };
    return lcp_array_impl(s, sa, eq);
  }
}

}  // namespace internal_lcp_array

inline std::vector<int> lcp_array(std::string_view s) {
  return internal_lcp_array::lcp_array_default_eq(s, suffix_array(s));
}

inline std::vector<int> lcp_array(const std::vector<int>& s, int upper) {
  return internal_lcp_array::lcp_array_default_eq(s, suffix_array(s, upper));
}

template <typename T, typename Compare = std::less<>>
  requires std::predicate<Compare&, const T&, const T&>
std::vector<int> lcp_array(const std::vector<T>& s,
                           Compare compare = Compare{}) {
  return internal_lcp_array::lcp_array_with_compare(s, suffix_array(s, compare),
                                                    compare);
}

inline std::vector<int> lcp_array_from_sa(std::string_view s,
                                          const std::vector<int>& sa) {
  std::vector<int> lcp = internal_lcp_array::lcp_array_default_eq(s, sa);
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
  internal_lcp_array::verify_sa_order(s, sa, lcp, [](char a, char b) {
    return (unsigned char)a < (unsigned char)b;
  });
#endif
  return lcp;
}

template <typename T>
  requires(std::equality_comparable<T> ||
           std::predicate<std::less<>, const T&, const T&>)
std::vector<int> lcp_array_from_sa(const std::vector<T>& s,
                                   const std::vector<int>& sa) {
  std::vector<int> lcp = internal_lcp_array::lcp_array_default_eq(s, sa);
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
  if constexpr (std::predicate<std::less<>, const T&, const T&>) {
    internal_lcp_array::verify_sa_order(s, sa, lcp, std::less<>{});
  } else {
    internal_lcp_array::verify_sa_prefix_order(s, sa, lcp);
  }
#endif
  return lcp;
}

template <typename T, typename Compare>
  requires std::predicate<Compare&, const T&, const T&>
std::vector<int> lcp_array_from_sa(const std::vector<T>& s,
                                   const std::vector<int>& sa,
                                   Compare compare) {
  std::vector<int> lcp =
      internal_lcp_array::lcp_array_with_compare(s, sa, compare);
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
  internal_lcp_array::verify_sa_order(s, sa, lcp, compare);
#endif
  return lcp;
}

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_STRING_LCP_ARRAY_HPP_
