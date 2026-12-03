// Repository: Library3372
// File: benchmarks/data_structure/dual_fenwick_tree/solutions/simple_bit.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/dual_fenwick_tree/solutions/simple_bit.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

struct Query {
  int type;
  int a;
  int b;
  long long x;
};

class SimpleDualBit {
 public:
  explicit SimpleDualBit(const std::vector<long long>& init)
      : n_((int)init.size()), bit_(n_ + 1, 0) {
    for (int i = 0; i < n_; ++i) {
      long long d = init[i] - (i > 0 ? init[i - 1] : 0LL);
      point_add(i, d);
    }
  }

  void add(int l, int r, long long x) {
    if (l >= r) return;
    point_add(l, x);
    if (r < n_) point_add(r, -x);
  }

  void set(int p, long long x) {
    long long d = x - get(p);
    point_add(p, d);
    if (p + 1 < n_) point_add(p + 1, -d);
  }

  long long get(int p) const {
    long long s = 0;
    for (int i = p + 1; i > 0; i -= i & -i) {
      s += bit_[i];
    }
    return s;
  }

 private:
  void point_add(int p, long long x) {
    for (int i = p + 1; i <= n_; i += i & -i) {
      bit_[i] += x;
    }
  }

  int n_;
  std::vector<long long> bit_;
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
    } else if (queries[i].type == 1) {
      std::cin >> queries[i].x;
    }
  }

  library3372::internal::Timer timer;
  SimpleDualBit fw(init);
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const auto& qry : queries) {
    if (qry.type == 0) {
      fw.add(qry.a, qry.b, qry.x);
    } else if (qry.type == 1) {
      fw.set(qry.a, qry.x);
    } else {
      long long res = fw.get(qry.a);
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
