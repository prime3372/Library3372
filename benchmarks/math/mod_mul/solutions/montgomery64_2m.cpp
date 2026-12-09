// Repository: Library3372
// File: benchmarks/math/mod_mul/solutions/montgomery64_2m.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/mod_mul/solutions/montgomery64_2m.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/internal/math/montgomery.hpp"

namespace {

struct Query {
  unsigned long long m;
  unsigned long long x;
  unsigned long long y;
  int k;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;
  std::vector<Query> queries(q);
  bool overflow = false;
  for (int i = 0; i < q; ++i) {
    std::cin >> queries[i].m >> queries[i].x >> queries[i].y >> queries[i].k;
    if (queries[i].m >= (1ULL << 62)) overflow = true;
  }
  if (overflow) {
    std::cout << "skip M >= 2^62\n";
    return 0;
  }

  library3372::internal::Timer timer;
  std::vector<unsigned long long> ans(2 * q);
  for (int i = 0; i < q; ++i) {
    unsigned long long m = queries[i].m;
    library3372::internal::Montgomery64 mont(m);
    unsigned long long a = mont.to_mont(queries[i].x);
    unsigned long long b = mont.to_mont(queries[i].y);
    int k = queries[i].k;
    for (int j = 0; j < k; ++j) {
      a = mont.mul_2m(a, b);
      b = mont.mul_2m(b, a);
    }
    a = mont.from_mont(a);
    b = mont.from_mont(b);
    if (a >= m) a -= m;
    if (b >= m) b -= m;
    ans[2 * i] = a;
    ans[2 * i + 1] = b;
  }
  double run_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  for (unsigned long long v : ans) {
    ans_hash = library3372::internal::hash_combine(ans_hash, v);
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}
