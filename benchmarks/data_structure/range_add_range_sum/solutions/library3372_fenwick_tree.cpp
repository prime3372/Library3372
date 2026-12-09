// Repository: Library3372
// File: benchmarks/data_structure/range_add_range_sum/solutions/library3372_fenwick_tree.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/range_add_range_sum/solutions/library3372_fenwick_tree.cpp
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

class TwoFenwickRangeAddRangeSum {
 public:
  explicit TwoFenwickRangeAddRangeSum(const std::vector<long long>& init)
      : n_((int)init.size()), bit0_(n_ + 1), bit1_(init) {}

  void add(int l, int r, long long x) {
    if (l >= r) return;
    bit0_.add(l, x);
    bit0_.add(r, -x);
    bit1_.add(l, -(long long)l * x);
    if (r < n_) bit1_.add(r, (long long)r * x);
  }

  long long sum(int l, int r) const { return prefix_sum(r) - prefix_sum(l); }

  int max_right(int l, long long x) const {
    long long base = prefix_sum(l);
    int lo = l;
    int hi = n_ + 1;
    while (hi - lo > 1) {
      int mid = lo + ((hi - lo) >> 1);
      if (prefix_sum(mid) - base <= x) {
        lo = mid;
      } else {
        hi = mid;
      }
    }
    return lo;
  }

  int min_left(int r, long long x) const {
    long long s_r = prefix_sum(r);
    int lo = -1;
    int hi = r;
    while (hi - lo > 1) {
      int mid = lo + ((hi - lo) >> 1);
      if (s_r - prefix_sum(mid) <= x) {
        hi = mid;
      } else {
        lo = mid;
      }
    }
    return hi;
  }

 private:
  long long prefix_sum(int r) const {
    return bit0_.sum(0, r) * r + bit1_.sum(0, r);
  }

  int n_;
  library3372::FenwickTree<long long> bit0_;
  library3372::FenwickTree<long long> bit1_;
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
    if (queries[i].type <= 1) {
      std::cin >> queries[i].b;
      if (queries[i].type == 0) std::cin >> queries[i].x;
    } else if (queries[i].type <= 3) {
      std::cin >> queries[i].x;
    }
  }

  library3372::internal::Timer timer;
  TwoFenwickRangeAddRangeSum fw(init);
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const auto& qry : queries) {
    if (qry.type == 0) {
      fw.add(qry.a, qry.b, qry.x);
    } else if (qry.type == 1) {
      long long res = fw.sum(qry.a, qry.b);
      ans_hash = library3372::internal::hash_combine(ans_hash,
                                                     (unsigned long long)res);
    } else if (qry.type == 2) {
      int res = fw.max_right(qry.a, qry.x);
      ans_hash = library3372::internal::hash_combine(ans_hash,
                                                     (unsigned long long)res);
    } else if (qry.type == 3) {
      int res = fw.min_left(qry.a, qry.x);
      ans_hash = library3372::internal::hash_combine(ans_hash,
                                                     (unsigned long long)res);
    } else {
      long long res = fw.sum(qry.a, qry.a + 1);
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
