// Repository: Library3372
// File: benchmarks/data_structure/fenwick_tree/solutions/simple_bit.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/fenwick_tree/solutions/simple_bit.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <bit>
#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

struct Query {
  int type;
  int a;
  long long b;
};

class SimpleBit {
 public:
  explicit SimpleBit(const std::vector<long long>& init)
      : n_((int)init.size()), bit_(n_ + 1, 0ULL) {
    for (int i = 0; i < n_; ++i) {
      bit_[i + 1] = (unsigned long long)init[i];
    }
    for (int i = 1; i <= n_; ++i) {
      int j = i + (i & -i);
      if (j <= n_) bit_[j] += bit_[i];
    }
  }

  void add(int p, long long x) {
    unsigned long long ux = (unsigned long long)x;
    for (int i = p + 1; i <= n_; i += i & -i) {
      bit_[i] += ux;
    }
  }

  void set(int p, long long x) {
    add(p, (long long)((unsigned long long)x - (unsigned long long)get(p)));
  }

  long long get(int p) const {
    return (long long)(prefix_sum(p + 1) - prefix_sum(p));
  }

  long long sum(int l, int r) const {
    return (long long)(prefix_sum(r) - prefix_sum(l));
  }

  int max_right(int l, long long x) const {
    if (l == n_) return n_;
    unsigned long long ux = (unsigned long long)x;
    unsigned long long base = prefix_sum(l);
    unsigned long long s = 0ULL;
    int r = 0;
    for (int d = 1 << (std::bit_width((unsigned int)n_) - 1); d > 0; d >>= 1) {
      if (r + d <= n_) {
        unsigned long long next_s = s + bit_[r + d];
        if (r + d <= l || next_s - base <= ux) {
          r += d;
          s = next_s;
        }
      }
    }
    return r;
  }

  int min_left(int r, long long x) const {
    if (r == 0) return 0;
    unsigned long long ux = (unsigned long long)x;
    unsigned long long s_r = prefix_sum(r);
    if (s_r <= ux) return 0;
    unsigned long long s = 0ULL;
    int l = 0;
    for (int d = 1 << (std::bit_width((unsigned int)r) - 1); d > 0; d >>= 1) {
      if (l + d < r) {
        unsigned long long next_s = s + bit_[l + d];
        if (s_r - next_s > ux) {
          l += d;
          s = next_s;
        }
      }
    }
    return l + 1;
  }

 private:
  unsigned long long prefix_sum(int r) const {
    unsigned long long s = 0ULL;
    for (int i = r; i > 0; i -= i & -i) {
      s += bit_[i];
    }
    return s;
  }

  int n_;
  std::vector<unsigned long long> bit_;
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
    if (queries[i].type != 2) std::cin >> queries[i].b;
  }

  library3372::internal::Timer timer;
  SimpleBit fw(init);
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const auto& qry : queries) {
    if (qry.type == 0) {
      fw.add(qry.a, qry.b);
    } else if (qry.type == 1) {
      fw.set(qry.a, qry.b);
    } else if (qry.type == 2) {
      long long res = fw.get(qry.a);
      ans_hash = library3372::internal::hash_combine(ans_hash,
                                                     (unsigned long long)res);
    } else if (qry.type == 3) {
      long long res = fw.sum(qry.a, (int)qry.b);
      ans_hash = library3372::internal::hash_combine(ans_hash,
                                                     (unsigned long long)res);
    } else if (qry.type == 4) {
      int res = fw.max_right(qry.a, qry.b);
      ans_hash = library3372::internal::hash_combine(ans_hash,
                                                     (unsigned long long)res);
    } else {
      int res = fw.min_left(qry.a, qry.b);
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
