// Repository: Library3372
// File: benchmarks/data_structure/segment_tree/solutions/library3372_lazy_segment_tree.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/segment_tree/solutions/library3372_lazy_segment_tree.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <vector>

#include "library3372/data_structure/lazy_segment_tree.hpp"
#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

struct Query {
  int type;
  int a;
  int b;
};

int max_op(int a, int b) { return std::max(a, b); }
int max_e() { return 0; }
int noop_map(unsigned char, int x) { return x; }
unsigned char noop_comp(unsigned char, unsigned char) { return 0; }
unsigned char noop_id() { return 0; }

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  std::cin >> n >> q;
  std::vector<int> init(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> init[i];
  }

  std::vector<Query> queries(q);
  for (int i = 0; i < q; ++i) {
    std::cin >> queries[i].type >> queries[i].a;
    if (queries[i].type != 1) std::cin >> queries[i].b;
  }

  library3372::internal::Timer timer;
  library3372::LazySegmentTree<int, max_op, max_e, unsigned char, noop_map,
                               noop_comp, noop_id>
      seg(init);
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const auto& qry : queries) {
    if (qry.type == 0) {
      seg.set(qry.a, qry.b);
    } else if (qry.type == 1) {
      int res = seg.get(qry.a);
      ans_hash = library3372::internal::hash_combine(ans_hash,
                                                     (unsigned long long)res);
    } else if (qry.type == 2) {
      int res = seg.prod(qry.a, qry.b);
      ans_hash = library3372::internal::hash_combine(ans_hash,
                                                     (unsigned long long)res);
    } else if (qry.type == 3) {
      int limit = qry.b;
      int res = seg.max_right(qry.a, [limit](int x) { return x <= limit; });
      ans_hash = library3372::internal::hash_combine(ans_hash,
                                                     (unsigned long long)res);
    } else {
      int limit = qry.b;
      int res = seg.min_left(qry.a, [limit](int x) { return x <= limit; });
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
