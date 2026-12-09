// Repository: Library3372
// File: library3372/internal/math/convolution_exact.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/internal/math/convolution_exact.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_INTERNAL_MATH_CONVOLUTION_EXACT_HPP_
#define LIBRARY3372_LIBRARY3372_INTERNAL_MATH_CONVOLUTION_EXACT_HPP_

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

#include "library3372/internal/math/convolution_garner.hpp"
#include "library3372/internal/math/ntt.hpp"

namespace library3372::internal {

template <typename AccT, bool UnsignedInput, int... Primes, typename T,
          typename Combine>
std::vector<T> convolution_exact(const std::vector<T>& a,
                                 const std::vector<T>& b, Combine&& combine) {
  if (a.empty() || b.empty()) return {};
  int n = (int)a.size();
  int k = (int)b.size();
  long long s = (long long)n + k - 1;
  assert(s <= (1LL << 24));

  int min_lim = (int)sizeof...(Primes) >= 5 ? ntt_naive_threshold * 4
                                            : ntt_naive_threshold;
  int sq_lim = (int)sizeof...(Primes) >= 5
                   ? ntt_naive_threshold * 10
                   : ntt_naive_threshold * ((int)sizeof...(Primes) + 1);
  if (std::min(n, k) <= min_lim ||
      (s <= 2048 && (long long)n * k <= (long long)sq_lim * sq_lim)) {
    const T* pa = a.data();
    const T* pb = b.data();
    if (n < k) {
      std::swap(pa, pb);
      std::swap(n, k);
    }
    std::vector<T> ans((int)s);
    if (s <= 2048) {
      std::vector<AccT> acc((int)s, 0);
      for (int i = 0; i < k; ++i) {
        AccT bi = (AccT)pb[i];
        AccT* dst = acc.data() + i;
        for (int j = 0; j < n; ++j) {
          dst[j] += bi * (AccT)pa[j];
        }
      }
      for (int idx = 0; idx < (int)s; ++idx) {
        ans[idx] = (T)acc[idx];
      }
    } else {
      for (int idx = 0; idx < (int)s; ++idx) {
        int lo = idx >= k - 1 ? idx - k + 1 : 0;
        int hi = idx < n ? idx : n - 1;
        AccT sum = 0;
        for (int i = lo; i <= hi; ++i) {
          sum += (AccT)pa[i] * (AccT)pb[idx - i];
        }
        ans[idx] = (T)sum;
      }
    }
    return ans;
  }

  std::vector<T> res((int)s);
  auto get_elem = [](const std::vector<T>& v, int i) {
    if constexpr (UnsignedInput) {
      return (AccT)v[i];
    } else {
      return v[i];
    }
  };
  convolution_garner<Primes...>(
      [&](int i) { return get_elem(a, i); }, n,
      [&](int i) { return get_elem(b, i); }, k, (&a == &b),
      [&](int i, const unsigned int* x) { res[i] = (T)combine(x); });
  return res;
}

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_MATH_CONVOLUTION_EXACT_HPP_
