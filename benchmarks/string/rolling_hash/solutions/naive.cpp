// Repository: Library3372
// File: benchmarks/string/rolling_hash/solutions/naive.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/rolling_hash/solutions/naive.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

struct Query {
  int t;
  int l1;
  int r1;
  int l2;
  int r2;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  if (!(std::cin >> n >> q)) return 0;
  std::vector<long long> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }
  std::vector<Query> queries(q);
  for (int i = 0; i < q; ++i) {
    std::cin >> queries[i].t >> queries[i].l1 >> queries[i].r1 >>
        queries[i].l2 >> queries[i].r2;
  }

  if (n > 5000 || q > 5000) {
    std::cout << "skip N > 5000 or Q > 5000\n";
    return 0;
  }

  library3372::internal::Timer timer;
  unsigned long long ans_hash = 0ULL;
  for (const Query& qry : queries) {
    int len1 = qry.r1 - qry.l1;
    int len2 = qry.r2 - qry.l2;
    int res = 0;
    if (qry.t == 0) {
      if (len1 == len2) {
        bool eq = true;
        for (int k = 0; k < len1; ++k) {
          if (a[qry.l1 + k] != a[qry.l2 + k]) {
            eq = false;
            break;
          }
        }
        res = (int)eq;
      }
    } else {
      int lim = std::min(len1, len2);
      while (res < lim && a[qry.l1 + res] == a[qry.l2 + res]) ++res;
    }
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)res);
  }
  double query_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time query " << query_sec << "\n";
  return 0;
}
