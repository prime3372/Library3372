// Repository: Library3372
// File: benchmarks/math/floor_sum/solutions/acl_int128.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/floor_sum/solutions/acl_int128.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

struct Query {
  long long n, m, a, b;
};

unsigned long long floor_sum_u128(unsigned __int128 n, unsigned __int128 m,
                                  unsigned __int128 a, unsigned __int128 b) {
  unsigned __int128 ans = 0;
  while (true) {
    if (a >= m) {
      ans += n * (n - 1) / 2 * (a / m);
      a %= m;
    }
    if (b >= m) {
      ans += n * (b / m);
      b %= m;
    }
    unsigned __int128 y_max = a * n + b;
    if (y_max < m) break;
    n = y_max / m;
    b = y_max % m;
    std::swap(m, a);
  }
  return (unsigned long long)ans;
}

unsigned long long floor_sum_signed(long long n, long long m, long long a,
                                    long long b) {
  unsigned __int128 ans = 0;
  unsigned __int128 un = (unsigned __int128)n;
  unsigned __int128 um = (unsigned __int128)m;
  unsigned __int128 ua = 0;
  unsigned __int128 ub = 0;
  if (a < 0) {
    unsigned __int128 q = ((unsigned __int128)(-(__int128)a) + um - 1) / um;
    ans -= (un * (un - 1) / 2) * q;
    ua = (unsigned __int128)((__int128)a + (__int128)(q * um));
  } else {
    ua = (unsigned __int128)a;
  }
  if (b < 0) {
    unsigned __int128 q = ((unsigned __int128)(-(__int128)b) + um - 1) / um;
    ans -= un * q;
    ub = (unsigned __int128)((__int128)b + (__int128)(q * um));
  } else {
    ub = (unsigned __int128)b;
  }
  return (unsigned long long)(ans + floor_sum_u128(un, um, ua, ub));
}

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;
  std::vector<Query> queries(q);
  for (int i = 0; i < q; ++i) {
    std::cin >> queries[i].n >> queries[i].m >> queries[i].a >> queries[i].b;
  }

  library3372::internal::Timer timer;
  std::vector<unsigned long long> res(q);
  for (int i = 0; i < q; ++i) {
    res[i] = floor_sum_signed(queries[i].n, queries[i].m, queries[i].a,
                              queries[i].b);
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
