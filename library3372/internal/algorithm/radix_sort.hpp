// Repository: Library3372
// File: library3372/internal/algorithm/radix_sort.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/internal/algorithm/radix_sort.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_INTERNAL_ALGORITHM_RADIX_SORT_HPP_
#define LIBRARY3372_LIBRARY3372_INTERNAL_ALGORITHM_RADIX_SORT_HPP_

#include <algorithm>
#include <bit>
#include <concepts>
#include <type_traits>
#include <utility>
#include <vector>

#include "library3372/internal/type_traits/is_floating_point.hpp"
#include "library3372/internal/type_traits/is_integer.hpp"
#include "library3372/internal/type_traits/to_unsigned.hpp"

namespace library3372::internal {
namespace internal_radix_sort {

template <typename Key>
concept RadixKey =
    ((is_integer_v<Key> || is_floating_point_v<Key>) &&
     !std::same_as<std::remove_cv_t<Key>, bool> &&
     !std::same_as<std::remove_cv_t<Key>, long double> && sizeof(Key) <= 8);

template <RadixKey Key> inline auto to_unsigned_key(Key x, bool reverse) {
  using K = std::remove_cv_t<Key>;
  if constexpr (is_integer_v<K>) {
    using U = to_unsigned_t<K>;
    U u = (U)x;
    if constexpr (is_signed_integer_v<K>) {
      u ^= (U)1 << (sizeof(U) * 8 - 1);
    }
    if (reverse) u = (U)(~u);
    return u;
  } else {
    using U =
        std::conditional_t<sizeof(K) == 4, unsigned int, unsigned long long>;
    U bits = std::bit_cast<U>(x);
    constexpr int b = (int)(sizeof(U) * 8);
    U sign = bits >> (b - 1);
    U mask = (U)((U)0 - sign) | ((U)1 << (b - 1));
    U u = (U)(bits ^ mask);
    if (reverse) u = (U)(~u);
    return u;
  }
}

}  // namespace internal_radix_sort

// LSD radix sort for <= 64-bit integer and IEEE 754 floating-point keys
// https://en.wikipedia.org/wiki/Radix_sort
template <typename T, typename KeyFn>
  requires internal_radix_sort::RadixKey<
      std::remove_cvref_t<std::invoke_result_t<KeyFn&, const T&>>>
inline void radix_sort(T* first, T* last, KeyFn key_fn, bool reverse = false) {
  using Key = std::remove_cvref_t<std::invoke_result_t<KeyFn&, const T&>>;
  using U = decltype(internal_radix_sort::to_unsigned_key(std::declval<Key>(),
                                                          reverse));

  long long n = last - first;
  if (n <= 1) return;
  if (n < 128) {
    if (reverse) {
      std::sort(first, last,
                [&](const T& a, const T& b) { return key_fn(a) > key_fn(b); });
    } else {
      std::sort(first, last,
                [&](const T& a, const T& b) { return key_fn(a) < key_fn(b); });
    }
    return;
  }

  U base_key = internal_radix_sort::to_unsigned_key(key_fn(first[0]), reverse);
  U diff_mask = 0;
  for (long long i = 1; i < n; ++i) {
    diff_mask |=
        (U)(internal_radix_sort::to_unsigned_key(key_fn(first[i]), reverse) ^
            base_key);
  }
  if (diff_mask == 0) return;

  constexpr int bits = sizeof(U) == 1 ? 8 : 11;
  constexpr int radix = 1 << bits;
  constexpr U mask = (U)(radix - 1);
  constexpr int total_bits = (int)(sizeof(U) * 8);
  constexpr int max_passes = (total_bits + bits - 1) / bits;

  int active_shifts[max_passes];
  int active_cnt = 0;
  for (int shift = 0; shift < total_bits; shift += bits) {
    if (((diff_mask >> shift) & mask) != 0) {
      active_shifts[active_cnt++] = shift;
    }
  }

  std::vector<int> counts((unsigned long long)active_cnt * radix, 0);
  for (long long i = 0; i < n; ++i) {
    U k = internal_radix_sort::to_unsigned_key(key_fn(first[i]), reverse);
    for (int p = 0; p < active_cnt; ++p) {
      ++counts[p * radix + (int)((k >> active_shifts[p]) & mask)];
    }
  }
  for (int p = 0; p < active_cnt; ++p) {
    int* c = counts.data() + p * radix;
    int sum = 0;
    for (int d = 0; d < radix; ++d) {
      int v = c[d];
      c[d] = sum;
      sum += v;
    }
  }

  std::vector<T> buf((unsigned long long)n);
  T* src = first;
  T* dst = buf.data();
  for (int p = 0; p < active_cnt; ++p) {
    int* c = counts.data() + p * radix;
    int shift = active_shifts[p];
    for (long long i = 0; i < n; ++i) {
      U k = internal_radix_sort::to_unsigned_key(key_fn(src[i]), reverse);
      dst[c[(int)((k >> shift) & mask)]++] = src[i];
    }
    std::swap(src, dst);
  }
  if (src != first) {
    std::copy(src, src + n, first);
  }
}

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_ALGORITHM_RADIX_SORT_HPP_
