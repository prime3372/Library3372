// Repository: Library3372
// File: benchmarks/math/is_prime/solutions/miller_rabin_int128.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/is_prime/solutions/miller_rabin_int128.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <bit>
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

bool is_prime_128(long long n) {
  if (n <= 1) return false;
  if (n <= 3) return true;
  U64 u = (U64)n;
  if ((u & 1ULL) == 0ULL) return false;
  U64 d = u - 1;
  int s = std::countr_zero(d);
  d >>= s;
  constexpr U64 bases[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
  for (U64 a : bases) {
    if (a % u == 0) continue;
    U64 x = pow_mod(a, d, u);
    if (x == 1 || x == u - 1) continue;
    bool ok = false;
    for (int r = 1; r < s; ++r) {
      x = (U64)((U128)x * x % u);
      if (x == u - 1) {
        ok = true;
        break;
      }
    }
    if (!ok) return false;
  }
  return true;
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
  std::vector<unsigned long long> res(q);
  for (int i = 0; i < q; ++i) {
    res[i] = is_prime_128(a[i]) ? 1ULL : 0ULL;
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
