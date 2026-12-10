// Repository: Library3372
// File: benchmarks/data_structure/lazy_segment_tree_binary_search/solutions/standard_bottom_up.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/lazy_segment_tree_binary_search/solutions/standard_bottom_up.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <bit>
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

class StandardLazySeg {
 public:
  explicit StandardLazySeg(const std::vector<long long>& init)
      : n_((int)init.size()),
        log_((int)std::bit_width((unsigned int)(n_ > 1 ? n_ - 1 : 0))),
        size_(1 << log_),
        d_(2 * size_, neg_inf),
        lz_(size_, 0LL) {
    for (int i = 0; i < n_; ++i) {
      d_[size_ + i] = init[i];
    }
    for (int i = size_ - 1; i >= 1; --i) {
      update(i);
    }
  }

  void apply(int l, int r, long long f) {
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
      if ((l & 1) != 0) all_apply(l++, f);
      if ((r & 1) != 0) all_apply(--r, f);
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

  template <typename Pred> int max_right(int l, Pred pred) {
    if (l == n_) return n_;
    l += size_;
    for (int i = log_; i >= 1; --i) push(l >> i);
    long long sm = neg_inf;
    do {
      while ((l & 1) == 0) l >>= 1;
      if (!pred(std::max(sm, d_[l]))) {
        while (l < size_) {
          push(l);
          l <<= 1;
          long long cand = std::max(sm, d_[l]);
          if (pred(cand)) {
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

  template <typename Pred> int min_left(int r, Pred pred) {
    if (r == 0) return 0;
    r += size_;
    for (int i = log_; i >= 1; --i) push((r - 1) >> i);
    long long sm = neg_inf;
    do {
      --r;
      while (r > 1 && (r & 1) != 0) r >>= 1;
      if (!pred(std::max(d_[r], sm))) {
        while (r < size_) {
          push(r);
          r = 2 * r + 1;
          long long cand = std::max(d_[r], sm);
          if (pred(cand)) {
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
  void update(int k) { d_[k] = std::max(d_[2 * k], d_[2 * k + 1]); }

  void all_apply(int k, long long f) {
    d_[k] += f;
    if (k < size_) lz_[k] += f;
  }

  void push(int k) {
    if (lz_[k] != 0LL) {
      all_apply(2 * k, lz_[k]);
      all_apply(2 * k + 1, lz_[k]);
      lz_[k] = 0LL;
    }
  }

  int n_;
  int log_;
  int size_;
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
  StandardLazySeg seg(init);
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
