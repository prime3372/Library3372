// Repository: Library3372
// File: benchmarks/data_structure/lazy_segment_tree/solutions/bottom_up_naive_push.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/lazy_segment_tree/solutions/bottom_up_naive_push.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <bit>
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

class StandardLazySeg {
 public:
  explicit StandardLazySeg(const std::vector<S>& init)
      : n_((int)init.size()),
        log_((int)std::bit_width((unsigned int)(n_ > 1 ? n_ - 1 : 0))),
        size_(1 << log_),
        d_(2 * size_, {0U, 0U}),
        lz_(size_, {1U, 0U}) {
    for (int i = 0; i < n_; ++i) {
      d_[size_ + i] = init[i];
    }
    for (int i = size_ - 1; i >= 1; --i) {
      update(i);
    }
  }

  void set(int p, S x) {
    p += size_;
    for (int i = log_; i >= 1; --i) push(p >> i);
    d_[p] = x;
    for (int i = 1; i <= log_; ++i) update(p >> i);
  }

  S get(int p) {
    p += size_;
    for (int i = log_; i >= 1; --i) push(p >> i);
    return d_[p];
  }

  S prod(int l, int r) {
    if (l == r) return {0U, 0U};
    l += size_;
    r += size_;
    for (int i = log_; i >= 1; --i) {
      if (((l >> i) << i) != l) push(l >> i);
      if (((r >> i) << i) != r) push((r - 1) >> i);
    }
    S sml = {0U, 0U};
    S smr = {0U, 0U};
    while (l < r) {
      if (l & 1) sml = op(sml, d_[l++]);
      if (r & 1) smr = op(d_[--r], smr);
      l >>= 1;
      r >>= 1;
    }
    return op(sml, smr);
  }

  void apply(int l, int r, F f) {
    if (l == r) return;
    l += size_;
    r += size_;
    for (int i = log_; i >= 1; --i) {
      if (((l >> i) << i) != l) push(l >> i);
      if (((r >> i) << i) != r) push((r - 1) >> i);
    }
    int l2 = l;
    int r2 = r;
    while (l < r) {
      if (l & 1) all_apply(l++, f);
      if (r & 1) all_apply(--r, f);
      l >>= 1;
      r >>= 1;
    }
    l = l2;
    r = r2;
    for (int i = 1; i <= log_; ++i) {
      if (((l >> i) << i) != l) update(l >> i);
      if (((r >> i) << i) != r) update((r - 1) >> i);
    }
  }

 private:
  void update(int k) { d_[k] = op(d_[2 * k], d_[2 * k + 1]); }

  void all_apply(int k, const F& f) {
    d_[k] = mapping(f, d_[k]);
    if (k < size_) lz_[k] = composition(f, lz_[k]);
  }

  void push(int k) {
    if (lz_[k].b != 1U || lz_[k].c != 0U) {
      all_apply(2 * k, lz_[k]);
      all_apply(2 * k + 1, lz_[k]);
      lz_[k] = {1U, 0U};
    }
  }

  int n_;
  int log_;
  int size_;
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
  StandardLazySeg seg(init);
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
