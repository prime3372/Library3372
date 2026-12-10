// Repository: Library3372
// File: benchmarks/data_structure/disjoint_sparse_table/solutions/standard_dst.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/disjoint_sparse_table/solutions/standard_dst.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <bit>
#include <iostream>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

constexpr unsigned long long mod = 998244353ULL;

struct Affine {
  unsigned int a;
  unsigned int b;
};

Affine affine_op(const Affine& f, const Affine& g) {
  return {
      (unsigned int)((unsigned long long)g.a * f.a % mod),
      (unsigned int)(((unsigned long long)g.a * f.b + g.b) % mod),
  };
}

class StandardDst {
 public:
  explicit StandardDst(const std::vector<Affine>& a)
      : n_((int)a.size()),
        h_(n_ <= 1 ? 1 : (int)std::bit_width((unsigned int)(n_ - 1))),
        table_(h_) {
    table_[0] = a;
    for (int k = 1; k < h_; ++k) {
      table_[k].resize(n_);
      int half = 1 << k;
      int step = half << 1;
      for (int mid = half; mid < n_; mid += step) {
        table_[k][mid - 1] = a[mid - 1];
        for (int i = mid - 2; i >= mid - half; --i) {
          table_[k][i] = affine_op(a[i], table_[k][i + 1]);
        }
        table_[k][mid] = a[mid];
        int end = std::min(n_, mid + half);
        for (int i = mid + 1; i < end; ++i) {
          table_[k][i] = affine_op(table_[k][i - 1], a[i]);
        }
      }
    }
  }

  Affine prod(int l, int r) const {
    if (l == r) return {1U, 0U};
    if (l + 1 == r) return table_[0][l];
    int k = std::bit_width((unsigned int)(l ^ (r - 1))) - 1;
    return affine_op(table_[k][l], table_[k][r - 1]);
  }

 private:
  int n_;
  int h_;
  std::vector<std::vector<Affine>> table_;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  std::cin >> n >> q;
  std::vector<Affine> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i].a >> a[i].b;
  }

  std::vector<std::pair<int, int>> queries(q);
  for (int i = 0; i < q; ++i) {
    std::cin >> queries[i].first >> queries[i].second;
  }

  library3372::internal::Timer timer;
  StandardDst dst(a);
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const auto& [l, r] : queries) {
    Affine res = dst.prod(l, r);
    ans_hash = library3372::internal::hash_combine(ans_hash, res.a);
    ans_hash = library3372::internal::hash_combine(ans_hash, res.b);
  }
  double queries_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time queries " << queries_sec << "\n";
  return 0;
}
