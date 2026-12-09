// Repository: Library3372
// File: benchmarks/math/primitive_root/solutions/trial_div_factor.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/primitive_root/solutions/trial_div_factor.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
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

long long primitive_root_trial(long long p) {
  if (p == 2) return 1;
  U64 u = (U64)p;
  U64 phi = u - 1;
  U64 tmp = phi;
  std::vector<U64> exps;
  if ((tmp & 1ULL) == 0ULL) {
    exps.push_back(phi >> 1);
    while ((tmp & 1ULL) == 0ULL) tmp >>= 1;
  }
  for (U64 d = 3; d * d <= tmp; d += 2) {
    if (tmp % d == 0ULL) {
      exps.push_back(phi / d);
      while (tmp % d == 0ULL) tmp /= d;
    }
  }
  if (tmp > 1) exps.push_back(phi / tmp);

  for (U64 g = 2;; ++g) {
    bool ok = true;
    for (U64 exp : exps) {
      if (pow_mod(g, exp, u) == 1ULL) {
        ok = false;
        break;
      }
    }
    if (ok) return (long long)g;
  }
}

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;
  std::vector<long long> a(q);
  long long max_p = 0;
  for (int i = 0; i < q; ++i) {
    std::cin >> a[i];
    if (a[i] > max_p) max_p = a[i];
  }
  if (max_p > 10000000000LL) {
    std::cout << "skip max(P) > 10^10\n";
    return 0;
  }

  library3372::internal::Timer timer;
  std::vector<unsigned long long> res(q);
  for (int i = 0; i < q; ++i) {
    res[i] = (unsigned long long)primitive_root_trial(a[i]);
  }
  double run_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  for (int i = 0; i < q; ++i) {
    ans_hash = library3372::internal::hash_combine(ans_hash, res[i]);
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}
