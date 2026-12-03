// Repository: Library3372
// File: benchmarks/data_structure/lazy_segment_tree/solutions/recursive_lazy_segment_tree.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/lazy_segment_tree/solutions/recursive_lazy_segment_tree.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

constexpr unsigned long long mod = 998244353ULL;

struct S {
  unsigned int sum;
  unsigned int len;
};

struct F {
  unsigned int b;
  unsigned int c;
};

S op(const S& l, const S& r) {
  unsigned int s = l.sum + r.sum;
  if (s >= mod) s -= (unsigned int)mod;
  return {s, l.len + r.len};
}

S mapping(const F& f, const S& x) {
  return {(unsigned int)(((unsigned long long)f.b * x.sum +
                          (unsigned long long)f.c * x.len) %
                         mod),
          x.len};
}

F composition(const F& f, const F& g) {
  return {(unsigned int)((unsigned long long)f.b * g.b % mod),
          (unsigned int)(((unsigned long long)f.b * g.c + f.c) % mod)};
}

struct Query {
  int type;
  int a;
  int b;
  unsigned int c;
  unsigned int d;
};

class RecursiveLazySeg {
 public:
  explicit RecursiveLazySeg(const std::vector<S>& init)
      : n_((int)init.size()), d_(4 * n_, {0U, 0U}), lz_(4 * n_, {1U, 0U}) {
    if (n_ > 0) build(1, 0, n_, init);
  }

  void set(int p, S x) { set(1, 0, n_, p, x); }

  S get(int p) { return get(1, 0, n_, p); }

  S prod(int l, int r) { return l < r ? prod(1, 0, n_, l, r) : S{0U, 0U}; }

  void apply(int l, int r, F f) {
    if (l < r) apply(1, 0, n_, l, r, f);
  }

 private:
  void build(int k, int l, int r, const std::vector<S>& init) {
    if (l + 1 == r) {
      d_[k] = init[l];
      return;
    }
    int m = (l + r) >> 1;
    build(2 * k, l, m, init);
    build(2 * k + 1, m, r, init);
    d_[k] = op(d_[2 * k], d_[2 * k + 1]);
  }

  void apply_node(int k, const F& f) {
    d_[k] = mapping(f, d_[k]);
    lz_[k] = composition(f, lz_[k]);
  }

  void push(int k) {
    if (lz_[k].b != 1U || lz_[k].c != 0U) {
      apply_node(2 * k, lz_[k]);
      apply_node(2 * k + 1, lz_[k]);
      lz_[k] = {1U, 0U};
    }
  }

  void set(int k, int l, int r, int p, const S& x) {
    if (l + 1 == r) {
      d_[k] = x;
      return;
    }
    push(k);
    int m = (l + r) >> 1;
    if (p < m) {
      set(2 * k, l, m, p, x);
    } else {
      set(2 * k + 1, m, r, p, x);
    }
    d_[k] = op(d_[2 * k], d_[2 * k + 1]);
  }

  S get(int k, int l, int r, int p) {
    if (l + 1 == r) return d_[k];
    push(k);
    int m = (l + r) >> 1;
    return p < m ? get(2 * k, l, m, p) : get(2 * k + 1, m, r, p);
  }

  S prod(int k, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return d_[k];
    push(k);
    int m = (l + r) >> 1;
    if (qr <= m) return prod(2 * k, l, m, ql, qr);
    if (m <= ql) return prod(2 * k + 1, m, r, ql, qr);
    return op(prod(2 * k, l, m, ql, qr), prod(2 * k + 1, m, r, ql, qr));
  }

  void apply(int k, int l, int r, int ql, int qr, const F& f) {
    if (ql <= l && r <= qr) {
      apply_node(k, f);
      return;
    }
    push(k);
    int m = (l + r) >> 1;
    if (ql < m) apply(2 * k, l, m, ql, qr, f);
    if (m < qr) apply(2 * k + 1, m, r, ql, qr, f);
    d_[k] = op(d_[2 * k], d_[2 * k + 1]);
  }

  int n_;
  std::vector<S> d_;
  std::vector<F> lz_;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  std::cin >> n >> q;
  std::vector<S> init(n);
  for (int i = 0; i < n; ++i) {
    unsigned int v;
    std::cin >> v;
    init[i] = {v, 1U};
  }

  std::vector<Query> queries(q);
  for (int i = 0; i < q; ++i) {
    std::cin >> queries[i].type >> queries[i].a;
    if (queries[i].type == 0) {
      std::cin >> queries[i].b >> queries[i].c >> queries[i].d;
    } else if (queries[i].type == 1) {
      std::cin >> queries[i].c;
    } else if (queries[i].type == 3) {
      std::cin >> queries[i].b;
    }
  }

  library3372::internal::Timer timer;
  RecursiveLazySeg seg(init);
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const auto& qry : queries) {
    if (qry.type == 0) {
      seg.apply(qry.a, qry.b, {qry.c, qry.d});
    } else if (qry.type == 1) {
      seg.set(qry.a, {qry.c, 1U});
    } else if (qry.type == 2) {
      unsigned int res = seg.get(qry.a).sum;
      ans_hash = library3372::internal::hash_combine(ans_hash, res);
    } else {
      unsigned int res = seg.prod(qry.a, qry.b).sum;
      ans_hash = library3372::internal::hash_combine(ans_hash, res);
    }
  }
  double queries_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time queries " << queries_sec << "\n";
  return 0;
}
