// Repository: Library3372
// File: benchmarks/tree/lowest_common_ancestor/solutions/hld_only.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/lowest_common_ancestor/solutions/hld_only.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/tree/heavy_light_decomposition.hpp"

namespace {

struct Query {
  int type;
  int a;
  int b;
  int c;
};

class HldLca {
 public:
  explicit HldLca(int n) : n_(n), hld_(n), depth_(n, 0) {}

  void add_edge(int u, int v) { hld_.add_edge(u, v); }

  void build(int root) {
    hld_.build(root);
    int k = hld_.subtree(root).second;
    for (int i = 1; i < k; ++i) {
      int v = hld_.vertex(i);
      depth_[v] = depth_[hld_.parent(v)] + 1;
    }
  }

  int lca(int u, int v) const {
    while (hld_.head(u) != hld_.head(v)) {
      if (hld_.id(u) > hld_.id(v)) {
        u = hld_.head_parent(u);
      } else {
        v = hld_.head_parent(v);
      }
    }
    return hld_.id(u) < hld_.id(v) ? u : v;
  }

  int lca(int u, int v, int root) const {
    return lca(u, v) ^ lca(u, root) ^ lca(v, root);
  }

  int dist(int u, int v) const {
    int w = lca(u, v);
    return depth_[u] + depth_[v] - 2 * depth_[w];
  }

  bool is_ancestor(int u, int v) const {
    auto [l, r] = hld_.subtree(u);
    int iv = hld_.id(v);
    return l <= iv && iv < r;
  }

  bool on_path(int u, int v, int w) const {
    int x = lca(v, w);
    return is_ancestor(x, u) && (is_ancestor(u, v) || is_ancestor(u, w));
  }

  int up(int v, int k) const {
    if (k > depth_[v]) return -1;
    int td = depth_[v] - k;
    while (depth_[hld_.head(v)] > td) {
      v = hld_.head_parent(v);
    }
    return hld_.vertex(hld_.id(v) - (depth_[v] - td));
  }

  int jump(int u, int v, int k) const {
    int w = lca(u, v);
    int d1 = depth_[u] - depth_[w];
    if (k <= d1) return up(u, k);
    long long d = (long long)d1 + (depth_[v] - depth_[w]);
    if (k > d) return -1;
    return up(v, (int)(d - k));
  }

 private:
  int n_;
  library3372::HeavyLightDecomposition hld_;
  std::vector<int> depth_;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m, q, root;
  std::cin >> n >> m >> q >> root;
  std::vector<std::pair<int, int>> edges(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> edges[i].first >> edges[i].second;
  }
  std::vector<Query> queries(q);
  for (int i = 0; i < q; ++i) {
    Query& qry = queries[i];
    std::cin >> qry.type;
    if (qry.type == 0 || qry.type == 2 || qry.type == 4) {
      std::cin >> qry.a >> qry.b;
    } else {
      std::cin >> qry.a >> qry.b >> qry.c;
    }
  }

  library3372::internal::Timer timer;
  HldLca solver(n);
  for (const auto& [u, v] : edges) {
    solver.add_edge(u, v);
  }
  solver.build(root);
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const Query& qry : queries) {
    int res = 0;
    if (qry.type == 0) {
      res = solver.lca(qry.a, qry.b);
    } else if (qry.type == 1) {
      res = solver.lca(qry.a, qry.b, qry.c);
    } else if (qry.type == 2) {
      res = solver.dist(qry.a, qry.b);
    } else if (qry.type == 3) {
      res = solver.on_path(qry.a, qry.b, qry.c) ? 1 : 0;
    } else if (qry.type == 4) {
      res = solver.up(qry.a, qry.b);
    } else {
      res = solver.jump(qry.a, qry.b, qry.c);
    }
    ans_hash = library3372::internal::hash_combine(
        ans_hash, (unsigned long long)(res + 1));
  }
  double queries_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time queries " << queries_sec << "\n";
  return 0;
}
