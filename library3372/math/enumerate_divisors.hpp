// Repository: Library3372
// File: library3372/math/enumerate_divisors.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/math/enumerate_divisors.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_MATH_ENUMERATE_DIVISORS_HPP_
#define LIBRARY3372_LIBRARY3372_MATH_ENUMERATE_DIVISORS_HPP_

#include <algorithm>
#include <cassert>
#include <vector>

#include "library3372/math/factorize.hpp"

namespace library3372 {
namespace internal_enumerate_divisors {

using I64 = long long;
using U8 = unsigned char;

constexpr std::vector<I64> enumerate_divisors(I64 n) {
  assert(n >= 1);
  auto factors = factorize(n);
  if (factors.empty()) return {1};

  using Vec = std::vector<I64>;
  using Size = typename Vec::size_type;

  if (factors.size() == 1) {
    const auto [p, e] = factors[0];
    Vec res((Size)(e + 1));
    I64 v = 1;
    for (int i = 0; i <= e; ++i) {
      res[(Size)i] = v;
      if (i < e) v *= p;
    }
    return res;
  }

  // Process smaller exponents first to minimize intermediate array sizes.
  std::sort(factors.begin(), factors.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; });

  int num_divisors = 1;
  for (const auto& [p, e] : factors) {
    num_divisors *= e + 1;
  }
  const int prev_max = num_divisors / (factors.back().second + 1);

  Vec cur;
  Vec nxt;
  if ((factors.size() & 1U) == 0) {
    cur.reserve((Size)num_divisors);
    nxt.reserve((Size)prev_max);
  } else {
    cur.reserve((Size)prev_max);
    nxt.reserve((Size)num_divisors);
  }
  cur.push_back(1);

  Vec q_val;
  std::vector<U8> q_exp;

  for (const auto& [p, e] : factors) {
    const int m = (int)cur.size();
    nxt.resize((Size)(m * (e + 1)));
    const I64* src = cur.data();
    I64* dst = nxt.data();

    if (e == 1) {
      int i = 0;
      int j = 0;
      int out = 0;
      I64 pv = src[0] * p;
      while (i < m) {
        if (src[i] < pv) {
          dst[out++] = src[i++];
        } else {
          dst[out++] = pv;
          pv = src[++j] * p;
        }
      }
      while (j < m) {
        dst[out++] = src[j++] * p;
      }
    } else {
      const int q_cap = m * e;
      if ((int)q_val.size() < q_cap) {
        q_val.resize((Size)q_cap);
        q_exp.resize((Size)q_cap);
      }
      I64* qv = q_val.data();
      U8* qe = q_exp.data();
      int i = 0;
      int qh = 0;
      int qt = 0;
      int out = 0;
      while (i < m) {
        if (qh == qt || src[i] < qv[qh]) {
          const I64 v = src[i++];
          dst[out++] = v;
          qv[qt] = v * p;
          qe[qt] = 1;
          ++qt;
        } else {
          const I64 v = qv[qh];
          const U8 ex = qe[qh];
          ++qh;
          dst[out++] = v;
          if ((int)ex < e) {
            qv[qt] = v * p;
            qe[qt] = (U8)(ex + 1);
            ++qt;
          }
        }
      }
      while (qh < qt) {
        const I64 v = qv[qh];
        const U8 ex = qe[qh];
        ++qh;
        dst[out++] = v;
        if ((int)ex < e) {
          qv[qt] = v * p;
          qe[qt] = (U8)(ex + 1);
          ++qt;
        }
      }
    }
    cur.swap(nxt);
  }
  return cur;
}

}  // namespace internal_enumerate_divisors

// Sorted divisor enumeration via prime factorization and linear-time merging
// https://en.wikipedia.org/wiki/Divisor
constexpr std::vector<long long> enumerate_divisors(long long n) {
  return internal_enumerate_divisors::enumerate_divisors(n);
}

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_MATH_ENUMERATE_DIVISORS_HPP_
