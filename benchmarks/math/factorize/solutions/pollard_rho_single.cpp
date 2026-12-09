// Repository: Library3372
// File: benchmarks/math/factorize/solutions/pollard_rho_single.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/factorize/solutions/pollard_rho_single.cpp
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
#include "library3372/internal/math/montgomery.hpp"
#include "library3372/math/is_prime.hpp"

namespace {

using U64 = unsigned long long;

U64 pollard_rho_single(U64 n) {
  if ((n & 1ULL) == 0ULL) return 2;
  library3372::internal::Montgomery64 mont(n);
  for (U64 c_raw = 1;; ++c_raw) {
    U64 c = mont.to_mont(c_raw);
    auto f = [&](U64 x) { return mont.add(mont.mul(x, x), c); };
    U64 x = 0;
    U64 y = mont.to_mont(2);
    U64 g = 1;
    for (int r = 1; g == 1; r <<= 1) {
      x = y;
      for (int i = 0; i < r && g == 1; ++i) {
        y = f(y);
        U64 diff = x > y ? x - y : y - x;
        g = std::gcd(diff, n);
      }
    }
    if (g != n) return g;
  }
}

void factor_rec(U64 n, std::vector<U64>& out) {
  if (n <= 1) return;
  if (library3372::is_prime((long long)n)) {
    out.push_back(n);
    return;
  }
  U64 d = pollard_rho_single(n);
  factor_rec(d, out);
  factor_rec(n / d, out);
}

std::vector<std::pair<long long, int>> factorize_single(long long n) {
  std::vector<U64> pf;
  U64 u = (U64)n;
  int tz = std::countr_zero(u);
  for (int i = 0; i < tz; ++i) pf.push_back(2);
  u >>= tz;
  factor_rec(u, pf);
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
  long long max_a = 0;
  for (int i = 0; i < q; ++i) {
    std::cin >> a[i];
    if (a[i] > max_a) max_a = a[i];
  }
  if (max_a > (1LL << 45)) {
    std::cout << "skip max(A) > 2^45\n";
    return 0;
  }

  library3372::internal::Timer timer;
  std::vector<std::vector<std::pair<long long, int>>> res(q);
  for (int i = 0; i < q; ++i) {
    res[i] = factorize_single(a[i]);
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
