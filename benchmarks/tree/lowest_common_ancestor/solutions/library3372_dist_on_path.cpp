// Repository: Library3372
// File: benchmarks/tree/lowest_common_ancestor/solutions/library3372_dist_on_path.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/lowest_common_ancestor/solutions/library3372_dist_on_path.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/tree/lowest_common_ancestor.hpp"

namespace {

struct Query {
  int type;
  int a;
  int b;
  int c;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  std::cin >> n >> q;
  int m = n - 1;
  std::vector<std::pair<int, int>> edges(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> edges[i].first >> edges[i].second;
  }
  std::vector<Query> queries(q);
  for (int i = 0; i < q; ++i) {
    Query& qry = queries[i];
    std::cin >> qry.type;
    if (qry.type == 0 || qry.type == 2 || qry.type == 4) {
      std::cin >> qry.a >> qry.b;
    } else {
      std::cin >> qry.a >> qry.b >> qry.c;
    }
  }

  library3372::internal::Timer timer;
  library3372::LowestCommonAncestor lca(n);
  for (const auto& [u, v] : edges) {
    lca.add_edge(u, v);
  }
  lca.build(0);
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const Query& qry : queries) {
    int res = 0;
    if (qry.type == 0) {
      res = lca.lca(qry.a, qry.b);
    } else if (qry.type == 1) {
      res = lca.lca(qry.a, qry.b, qry.c);
    } else if (qry.type == 2) {
      res = lca.dist(qry.a, qry.b);
    } else if (qry.type == 3) {
      res = (lca.dist(qry.b, qry.a) + lca.dist(qry.a, qry.c) ==
             lca.dist(qry.b, qry.c))
                ? 1
                : 0;
    } else {
      res = lca.is_ancestor(qry.a, qry.b) ? 1 : 0;
    }
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)res);
  }
  double queries_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time queries " << queries_sec << "\n";
  return 0;
}
