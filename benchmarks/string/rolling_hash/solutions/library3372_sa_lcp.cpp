// Repository: Library3372
// File: benchmarks/string/rolling_hash/solutions/library3372_sa_lcp.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/rolling_hash/solutions/library3372_sa_lcp.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

#include "library3372/data_structure/disjoint_sparse_table.hpp"
#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/string/lcp_array.hpp"
#include "library3372/string/suffix_array.hpp"

namespace {

struct Query {
  int t;
  int l1;
  int r1;
  int l2;
  int r2;
};

int min_op(int a, int b) { return a < b ? a : b; }
int min_e() { return std::numeric_limits<int>::max(); }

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

  library3372::internal::Timer timer;
  std::vector<int> sa = library3372::suffix_array(a);
  std::vector<int> lcp = library3372::lcp_array_from_sa(a, sa);
  std::vector<int> rk(n);
  for (int i = 0; i < n; ++i) {
    rk[sa[i]] = i;
  }
  library3372::DisjointSparseTable<int, min_op, min_e> rmq(lcp);
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0ULL;
  for (const Query& qry : queries) {
    int len1 = qry.r1 - qry.l1;
    int len2 = qry.r2 - qry.l2;
    int lim = std::min(len1, len2);
    int common = 0;
    if (lim > 0) {
      if (qry.l1 == qry.l2) {
        common = lim;
      } else {
        int i = rk[qry.l1];
        int j = rk[qry.l2];
        if (i > j) std::swap(i, j);
        common = std::min(lim, rmq.prod(i, j));
      }
    }
    int res = (qry.t == 0) ? (int)(len1 == len2 && common == len1) : common;
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)res);
  }
  double query_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time query " << query_sec << "\n";
  return 0;
}
