// Repository: Library3372
// File: benchmarks/data_structure/dual_fenwick_tree/solutions/library3372_fenwick_tree.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/dual_fenwick_tree/solutions/library3372_fenwick_tree.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/data_structure/fenwick_tree.hpp"
#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

struct Query {
  int type;
  int a;
  int b;
  long long x;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  std::cin >> n >> q;
  std::vector<long long> init(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> init[i];
  }

  std::vector<Query> queries(q);
  for (int i = 0; i < q; ++i) {
    std::cin >> queries[i].type >> queries[i].a;
    if (queries[i].type == 0) {
      std::cin >> queries[i].b >> queries[i].x;
    } else if (queries[i].type == 1) {
      std::cin >> queries[i].x;
    }
  }

  library3372::internal::Timer timer;
  std::vector<long long> diff(n);
  diff[0] = init[0];
  for (int i = 1; i < n; ++i) {
    diff[i] = init[i] - init[i - 1];
  }
  library3372::FenwickTree<long long> fw(diff);
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const auto& qry : queries) {
    if (qry.type == 0) {
      if (qry.a < qry.b) {
        fw.add(qry.a, qry.x);
        if (qry.b < n) fw.add(qry.b, -qry.x);
      }
    } else if (qry.type == 1) {
      long long cur = fw.sum(0, qry.a + 1);
      long long d = qry.x - cur;
      fw.add(qry.a, d);
      if (qry.a + 1 < n) fw.add(qry.a + 1, -d);
    } else {
      long long res = fw.sum(0, qry.a + 1);
      ans_hash = library3372::internal::hash_combine(ans_hash,
                                                     (unsigned long long)res);
    }
  }
  double queries_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time queries " << queries_sec << "\n";
  return 0;
}
