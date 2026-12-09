// Repository: Library3372
// File: benchmarks/data_structure/disjoint_sparse_table_heavy_op/solutions/library3372_segment_tree.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/disjoint_sparse_table_heavy_op/solutions/library3372_segment_tree.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <array>
#include <iostream>
#include <utility>
#include <vector>

#include "library3372/data_structure/segment_tree.hpp"
#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

constexpr unsigned long long mod = 998244353ULL;

struct Affine {
  unsigned int a;
  unsigned int b;
};

template <int K>
using AffineArray = std::array<Affine, K>;

template <int K>
AffineArray<K> affine_op(const AffineArray<K>& f, const AffineArray<K>& g) {
  AffineArray<K> res;
  for (int j = 0; j < K; ++j) {
    res[j] = {
        (unsigned int)((unsigned long long)g[j].a * f[j].a % mod),
        (unsigned int)(((unsigned long long)g[j].a * f[j].b + g[j].b) % mod),
    };
  }
  return res;
}

template <int K>
AffineArray<K> affine_e() {
  AffineArray<K> res;
  for (int j = 0; j < K; ++j) {
    res[j] = {1U, 0U};
  }
  return res;
}

template <int K>
void run(int n, int q) {
  std::vector<AffineArray<K>> a(n);
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < K; ++j) {
      std::cin >> a[i][j].a >> a[i][j].b;
    }
  }
  std::vector<std::pair<int, int>> queries(q);
  for (int i = 0; i < q; ++i) {
    std::cin >> queries[i].first >> queries[i].second;
  }

  library3372::internal::Timer timer;
  library3372::SegmentTree<AffineArray<K>, affine_op<K>, affine_e<K>> seg(a);
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const auto& [l, r] : queries) {
    AffineArray<K> res = seg.prod(l, r);
    for (int j = 0; j < K; ++j) {
      ans_hash = library3372::internal::hash_combine(ans_hash, res[j].a);
      ans_hash = library3372::internal::hash_combine(ans_hash, res[j].b);
    }
  }
  double queries_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time queries " << queries_sec << "\n";
}

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q, k;
  std::cin >> n >> q >> k;
  if (k == 1) {
    run<1>(n, q);
  } else if (k == 2) {
    run<2>(n, q);
  } else if (k == 4) {
    run<4>(n, q);
  } else if (k == 8) {
    run<8>(n, q);
  } else if (k == 16) {
    run<16>(n, q);
  } else if (k == 32) {
    run<32>(n, q);
  } else if (k == 64) {
    run<64>(n, q);
  } else {
    return 1;
  }
  return 0;
}
