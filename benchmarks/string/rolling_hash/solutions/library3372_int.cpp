// Repository: Library3372
// File: benchmarks/string/rolling_hash/solutions/library3372_int.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/rolling_hash/solutions/library3372_int.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <limits>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/string/rolling_hash.hpp"

namespace {

struct Query {
  int t;
  int l1;
  int r1;
  int l2;
  int r2;
};

// Keep the query loop out of main so that its code generation does not
// depend on the surrounding input handling.
__attribute__((noinline)) unsigned long long run_queries(
    const library3372::RollingHash& rh, const std::vector<Query>& queries) {
  unsigned long long ans_hash = 0ULL;
  for (const Query& qry : queries) {
    int res = 0;
    if (qry.t == 0) {
      res = (int)rh.same(qry.l1, qry.r1, qry.l2, qry.r2);
    } else {
      res = rh.lcp(qry.l1, qry.r1, qry.l2, qry.r2);
    }
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)res);
  }
  return ans_hash;
}

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  std::cin >> n >> q;
  std::vector<int> a(n);
  bool out_of_range = false;
  for (int i = 0; i < n; ++i) {
    long long x;
    std::cin >> x;
    if (x < std::numeric_limits<int>::min() ||
        x > std::numeric_limits<int>::max()) {
      out_of_range = true;
    } else {
      a[i] = (int)x;
    }
  }
  std::vector<Query> queries(q);
  for (int i = 0; i < q; ++i) {
    std::cin >> queries[i].t >> queries[i].l1 >> queries[i].r1 >>
        queries[i].l2 >> queries[i].r2;
  }
  if (out_of_range) {
    std::cout << "skip value out of int range\n";
    return 0;
  }

  library3372::internal::Timer timer;
  library3372::RollingHash rh(a);
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = run_queries(rh, queries);
  double query_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time query " << query_sec << "\n";
  return 0;
}
