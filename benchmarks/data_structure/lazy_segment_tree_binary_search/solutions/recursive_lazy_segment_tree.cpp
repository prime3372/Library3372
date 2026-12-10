// Repository: Library3372
// File: benchmarks/data_structure/lazy_segment_tree_binary_search/solutions/recursive_lazy_segment_tree.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/lazy_segment_tree_binary_search/solutions/recursive_lazy_segment_tree.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

constexpr long long neg_inf = -(1LL << 60);

struct Query {
  int type;
  int a;
  int b;
  long long x;
};

class RecursiveLazySeg {
 public:
  explicit RecursiveLazySeg(const std::vector<long long>& init)
      : n_((int)init.size()), d_(4 * n_, neg_inf), lz_(4 * n_, 0LL) {
    if (n_ > 0) build(1, 0, n_, init);
  }

  void apply(int l, int r, long long f) {
    if (l < r) apply(1, 0, n_, l, r, f);
  }

  template <typename Pred> int max_right(int l, Pred pred) {
    if (l == n_) return n_;
    long long acc = neg_inf;
    return max_right(1, 0, n_, l, acc, pred);
  }

  template <typename Pred> int min_left(int r, Pred pred) {
    if (r == 0) return 0;
    long long acc = neg_inf;
    return min_left(1, 0, n_, r, acc, pred);
  }

 private:
  void build(int k, int l, int r, const std::vector<long long>& init) {
    if (l + 1 == r) {
      d_[k] = init[l];
      return;
    }
    int m = (l + r) >> 1;
    build(2 * k, l, m, init);
    build(2 * k + 1, m, r, init);
    d_[k] = std::max(d_[2 * k], d_[2 * k + 1]);
  }

  void apply_node(int k, long long f) {
    d_[k] += f;
    lz_[k] += f;
  }

  void push(int k) {
    if (lz_[k] != 0LL) {
      apply_node(2 * k, lz_[k]);
      apply_node(2 * k + 1, lz_[k]);
      lz_[k] = 0LL;
    }
  }

  void apply(int k, int l, int r, int ql, int qr, long long f) {
    if (ql <= l && r <= qr) {
      apply_node(k, f);
      return;
    }
    push(k);
    int m = (l + r) >> 1;
    if (ql < m) apply(2 * k, l, m, ql, qr, f);
    if (m < qr) apply(2 * k + 1, m, r, ql, qr, f);
    d_[k] = std::max(d_[2 * k], d_[2 * k + 1]);
  }

  template <typename Pred>
  int max_right(int k, int l, int r, int ql, long long& acc, const Pred& pred) {
    if (r <= ql) return n_;
    if (ql <= l) {
      long long cand = std::max(acc, d_[k]);
      if (pred(cand)) {
        acc = cand;
        return n_;
      }
      if (l + 1 == r) return l;
    }
    push(k);
    int m = (l + r) >> 1;
    int res = max_right(2 * k, l, m, ql, acc, pred);
    if (res != n_) return res;
    return max_right(2 * k + 1, m, r, ql, acc, pred);
  }

  template <typename Pred>
  int min_left(int k, int l, int r, int qr, long long& acc, const Pred& pred) {
    if (qr <= l) return 0;
    if (r <= qr) {
      long long cand = std::max(d_[k], acc);
      if (pred(cand)) {
        acc = cand;
        return 0;
      }
      if (l + 1 == r) return r;
    }
    push(k);
    int m = (l + r) >> 1;
    int res = min_left(2 * k + 1, m, r, qr, acc, pred);
    if (res != 0) return res;
    return min_left(2 * k, l, m, qr, acc, pred);
  }

  int n_;
  std::vector<long long> d_;
  std::vector<long long> lz_;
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
    } else {
      std::cin >> queries[i].x;
    }
  }

  library3372::internal::Timer timer;
  RecursiveLazySeg seg(init);
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const auto& qry : queries) {
    if (qry.type == 0) {
      seg.apply(qry.a, qry.b, qry.x);
    } else if (qry.type == 1) {
      long long limit = qry.x;
      int res =
          seg.max_right(qry.a, [limit](long long v) { return v <= limit; });
      ans_hash = library3372::internal::hash_combine(ans_hash,
                                                     (unsigned long long)res);
    } else {
      long long limit = qry.x;
      int res =
          seg.min_left(qry.a, [limit](long long v) { return v <= limit; });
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
