// Repository: Library3372
// File: benchmarks/data_structure/segment_tree/solutions/standard_bottom_up.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/segment_tree/solutions/standard_bottom_up.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <bit>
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

class StandardSegTree {
 public:
  explicit StandardSegTree(const std::vector<int>& init)
      : n_((int)init.size()),
        size_(1 << (int)std::bit_width((unsigned int)(n_ > 1 ? n_ - 1 : 0))),
        d_(2 * size_, 0) {
    for (int i = 0; i < n_; ++i) {
      d_[size_ + i] = init[i];
    }
    for (int i = size_ - 1; i >= 1; --i) {
      d_[i] = std::max(d_[2 * i], d_[2 * i + 1]);
    }
  }

  void set(int p, int x) {
    p += size_;
    d_[p] = x;
    while (p > 1) {
      p >>= 1;
      d_[p] = std::max(d_[2 * p], d_[2 * p + 1]);
    }
  }

  int get(int p) const { return d_[size_ + p]; }

  int prod(int l, int r) const {
    int sml = 0;
    int smr = 0;
    l += size_;
    r += size_;
    while (l < r) {
      if (l & 1) sml = std::max(sml, d_[l++]);
      if (r & 1) smr = std::max(d_[--r], smr);
      l >>= 1;
      r >>= 1;
    }
    return std::max(sml, smr);
  }

  template <class F> int max_right(int l, F f) const {
    if (l == n_) return n_;
    l += size_;
    int sm = 0;
    do {
      while ((l & 1) == 0) l >>= 1;
      if (!f(std::max(sm, d_[l]))) {
        while (l < size_) {
          l <<= 1;
          int cand = std::max(sm, d_[l]);
          if (f(cand)) {
            sm = cand;
            ++l;
          }
        }
        return l - size_;
      }
      sm = std::max(sm, d_[l]);
      ++l;
    } while ((l & -l) != l);
    return n_;
  }

  template <class F> int min_left(int r, F f) const {
    if (r == 0) return 0;
    r += size_;
    int sm = 0;
    do {
      --r;
      while (r > 1 && (r & 1)) r >>= 1;
      if (!f(std::max(d_[r], sm))) {
        while (r < size_) {
          r = 2 * r + 1;
          int cand = std::max(d_[r], sm);
          if (f(cand)) {
            sm = cand;
            --r;
          }
        }
        return r + 1 - size_;
      }
      sm = std::max(d_[r], sm);
    } while ((r & -r) != r);
    return 0;
  }

 private:
  int n_;
  int size_;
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
  StandardSegTree seg(init);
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
