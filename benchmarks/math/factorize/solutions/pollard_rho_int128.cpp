// Repository: Library3372
// File: benchmarks/math/factorize/solutions/pollard_rho_int128.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/factorize/solutions/pollard_rho_int128.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <bit>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

using U64 = unsigned long long;
using U128 = unsigned __int128;

U64 pow_mod(U64 a, U64 e, U64 m) {
  U64 r = 1 % m;
  a %= m;
  while (e > 0) {
    if (e & 1ULL) r = (U64)((U128)r * a % m);
    a = (U64)((U128)a * a % m);
    e >>= 1;
  }
  return r;
}

bool is_prime_128(U64 n) {
  if (n < 2) return false;
  if (n <= 3) return true;
  if ((n & 1ULL) == 0ULL) return false;
  U64 d = n - 1;
  int s = std::countr_zero(d);
  d >>= s;
  constexpr U64 bases[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
  for (U64 a : bases) {
    if (a % n == 0) continue;
    U64 x = pow_mod(a, d, n);
    if (x == 1 || x == n - 1) continue;
    bool ok = false;
    for (int r = 1; r < s; ++r) {
      x = (U64)((U128)x * x % n);
      if (x == n - 1) {
        ok = true;
        break;
      }
    }
    if (!ok) return false;
  }
  return true;
}

U64 pollard_rho(U64 n) {
  if ((n & 1ULL) == 0ULL) return 2;
  for (U64 c = 1;; ++c) {
    auto f = [&](U64 x) { return (U64)(((U128)x * x + c) % n); };
    U64 x = 0, y = 2, q = 1, g = 1, ys = 0;
    for (int r = 1; g == 1; r <<= 1) {
      x = y;
      for (int i = 0; i < r; ++i) y = f(y);
      for (int k = 0; k < r && g == 1; k += 128) {
        ys = y;
        int lim = std::min(128, r - k);
        for (int i = 0; i < lim; ++i) {
          y = f(y);
          U64 diff = x > y ? x - y : y - x;
          q = (U64)((U128)q * diff % n);
        }
        g = std::gcd(q, n);
      }
    }
    if (g == n) {
      do {
        ys = f(ys);
        U64 diff = x > ys ? x - ys : ys - x;
        g = std::gcd(diff, n);
      } while (g == 1);
    }
    if (g != n) return g;
  }
}

void factor_rec(U64 n, std::vector<U64>& out) {
  if (n <= 1) return;
  if (is_prime_128(n)) {
    out.push_back(n);
    return;
  }
  U64 d = pollard_rho(n);
  factor_rec(d, out);
  factor_rec(n / d, out);
}

std::vector<std::pair<long long, int>> factorize_128(long long n) {
  std::vector<U64> pf;
  factor_rec((U64)n, pf);
  std::sort(pf.begin(), pf.end());
  std::vector<std::pair<long long, int>> res;
  for (U64 p : pf) {
    if (!res.empty() && res.back().first == (long long)p) {
      ++res.back().second;
    } else {
      res.emplace_back((long long)p, 1);
    }
  }
  return res;
}

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;
  std::vector<long long> a(q);
  for (int i = 0; i < q; ++i) {
    std::cin >> a[i];
  }

  library3372::internal::Timer timer;
  std::vector<std::vector<std::pair<long long, int>>> res(q);
  for (int i = 0; i < q; ++i) {
    res[i] = factorize_128(a[i]);
  }
  double run_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  for (int i = 0; i < q; ++i) {
    unsigned long long k = 0;
    for (const auto& [p, e] : res[i]) {
      k += (unsigned long long)e;
    }
    ans_hash = library3372::internal::hash_combine(ans_hash, k);
    for (const auto& [p, e] : res[i]) {
      for (int c = 0; c < e; ++c) {
        ans_hash = library3372::internal::hash_combine(ans_hash,
                                                       (unsigned long long)p);
      }
    }
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}
