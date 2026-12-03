// Repository: Library3372
// File: benchmarks/data_structure/segment_tree/solutions/recursive_segment_tree.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/segment_tree/solutions/recursive_segment_tree.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

struct Query {
  int type;
  int a;
  int b;
};

class RecursiveSegTree {
 public:
  explicit RecursiveSegTree(const std::vector<int>& init)
      : n_((int)init.size()), d_(4 * n_, 0) {
    if (n_ > 0) build(1, 0, n_, init);
  }

  void set(int p, int x) { set(1, 0, n_, p, x); }

  int get(int p) const { return get(1, 0, n_, p); }

  int prod(int l, int r) const { return l < r ? prod(1, 0, n_, l, r) : 0; }

  template <class F> int max_right(int l, F f) const {
    if (l == n_) return n_;
    int acc = 0;
    return max_right(1, 0, n_, l, acc, f);
  }

  template <class F> int min_left(int r, F f) const {
    if (r == 0) return 0;
    int acc = 0;
    return min_left(1, 0, n_, r, acc, f);
  }

 private:
  void build(int k, int l, int r, const std::vector<int>& init) {
    if (l + 1 == r) {
      d_[k] = init[l];
      return;
    }
    int m = (l + r) >> 1;
    build(2 * k, l, m, init);
    build(2 * k + 1, m, r, init);
    d_[k] = std::max(d_[2 * k], d_[2 * k + 1]);
  }

  void set(int k, int l, int r, int p, int x) {
    if (l + 1 == r) {
      d_[k] = x;
      return;
    }
    int m = (l + r) >> 1;
    if (p < m) {
      set(2 * k, l, m, p, x);
    } else {
      set(2 * k + 1, m, r, p, x);
    }
    d_[k] = std::max(d_[2 * k], d_[2 * k + 1]);
  }

  int get(int k, int l, int r, int p) const {
    if (l + 1 == r) return d_[k];
    int m = (l + r) >> 1;
    return p < m ? get(2 * k, l, m, p) : get(2 * k + 1, m, r, p);
  }

  int prod(int k, int l, int r, int ql, int qr) const {
    if (ql <= l && r <= qr) return d_[k];
    int m = (l + r) >> 1;
    if (qr <= m) return prod(2 * k, l, m, ql, qr);
    if (m <= ql) return prod(2 * k + 1, m, r, ql, qr);
    return std::max(prod(2 * k, l, m, ql, qr), prod(2 * k + 1, m, r, ql, qr));
  }

  template <class F>
  int max_right(int k, int l, int r, int ql, int& acc, const F& f) const {
    if (r <= ql) return n_;
    if (ql <= l) {
      int cand = std::max(acc, d_[k]);
      if (f(cand)) {
        acc = cand;
        return n_;
      }
      if (l + 1 == r) return l;
    }
    int m = (l + r) >> 1;
    int res = max_right(2 * k, l, m, ql, acc, f);
    if (res != n_) return res;
    return max_right(2 * k + 1, m, r, ql, acc, f);
  }

  template <class F>
  int min_left(int k, int l, int r, int qr, int& acc, const F& f) const {
    if (qr <= l) return 0;
    if (r <= qr) {
      int cand = std::max(d_[k], acc);
      if (f(cand)) {
        acc = cand;
        return 0;
      }
      if (l + 1 == r) return r;
    }
    int m = (l + r) >> 1;
    int res = min_left(2 * k + 1, m, r, qr, acc, f);
    if (res != 0) return res;
    return min_left(2 * k, l, m, qr, acc, f);
  }

  int n_;
  std::vector<int> d_;
};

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
  RecursiveSegTree seg(init);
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
