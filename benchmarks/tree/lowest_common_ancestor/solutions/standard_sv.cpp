// Repository: Library3372
// File: benchmarks/tree/lowest_common_ancestor/solutions/standard_sv.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/lowest_common_ancestor/solutions/standard_sv.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <bit>
#include <iostream>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

struct Query {
  int type;
  int a;
  int b;
  int c;
};

// Standard iterative-DFS Schieber-Vishkin LCA + HLD without leaf peeling.
class StandardSvLca {
 public:
  explicit StandardSvLca(int n)
      : n_(n),
        adj_(n),
        parent_(n, -1),
        depth_(n, 0),
        sub_(n, 0),
        heavy_(n, -1),
        head_(n, -1),
        id_(n, 0),
        out_(n, 0),
        vertex_(n, 0),
        inlabel_(n, 0),
        ascendant_(n, 0),
        sv_head_(n, 0) {}

  void add_edge(int u, int v) {
    adj_[u].push_back(v);
    adj_[v].push_back(u);
  }

  void build(int root) {
    std::vector<int> order;
    order.reserve(n_);
    order.push_back(root);
    parent_[root] = -1;
    depth_[root] = 0;
    for (int i = 0; i < (int)order.size(); ++i) {
      int u = order[i];
      int p = parent_[u];
      for (int v : adj_[u]) {
        if (v == p) continue;
        parent_[v] = u;
        depth_[v] = depth_[u] + 1;
        order.push_back(v);
      }
    }
    for (int i = n_ - 1; i >= 0; --i) {
      int u = order[i];
      sub_[u] = 1;
      int best = 0;
      for (int v : adj_[u]) {
        if (v == parent_[u]) continue;
        sub_[u] += sub_[v];
        if (sub_[v] > best) {
          best = sub_[v];
          heavy_[u] = v;
        }
      }
    }

    int timer = 0;
    std::vector<std::pair<int, int>> stk;
    stk.reserve(n_);
    stk.emplace_back(root, root);
    while (!stk.empty()) {
      auto [u, h] = stk.back();
      stk.pop_back();
      head_[u] = h;
      id_[u] = timer;
      out_[u] = timer + sub_[u];
      vertex_[timer] = u;
      ++timer;
      for (int v : adj_[u]) {
        if (v != parent_[u] && v != heavy_[u]) stk.emplace_back(v, v);
      }
      if (heavy_[u] != -1) stk.emplace_back(heavy_[u], h);
    }

    for (int i = 0; i < n_; ++i) {
      int u = vertex_[i];
      unsigned int tin = (unsigned int)(id_[u] + 1);
      unsigned int tout = (unsigned int)out_[u];
      int h = std::bit_width((tin - 1U) ^ tout) - 1;
      unsigned int inl = tout & (~0U << h);
      inlabel_[u] = inl;
      int p = parent_[u];
      if (p == -1) {
        ascendant_[u] = inl & (0U - inl);
        sv_head_[(int)inl - 1] = u;
      } else {
        ascendant_[u] = ascendant_[p] | (inl & (0U - inl));
        if (inl != inlabel_[p]) sv_head_[(int)inl - 1] = u;
      }
    }
  }

  int lca(int u, int v) const {
    unsigned int iu = inlabel_[u];
    unsigned int iv = inlabel_[v];
    if (iu == iv) return depth_[u] < depth_[v] ? u : v;
    int b = std::bit_width((iu ^ iv) | (iu & (0U - iu)) | (iv & (0U - iv))) - 1;
    int j = std::countr_zero((ascendant_[u] & ascendant_[v]) & (~0U << b));
    unsigned int iz = ((iu >> j) | 1U) << j;
    int xu = u;
    if (iu != iz) {
      int k = std::bit_width(ascendant_[u] & ((1U << j) - 1U)) - 1;
      unsigned int w = ((iu >> k) | 1U) << k;
      xu = parent_[sv_head_[(int)w - 1]];
    }
    int xv = v;
    if (iv != iz) {
      int k = std::bit_width(ascendant_[v] & ((1U << j) - 1U)) - 1;
      unsigned int w = ((iv >> k) | 1U) << k;
      xv = parent_[sv_head_[(int)w - 1]];
    }
    return depth_[xu] < depth_[xv] ? xu : xv;
  }

  int lca(int u, int v, int root) const {
    return lca(u, v) ^ lca(u, root) ^ lca(v, root);
  }

  int dist(int u, int v) const {
    int w = lca(u, v);
    return depth_[u] + depth_[v] - 2 * depth_[w];
  }

  bool is_ancestor(int u, int v) const {
    return id_[u] <= id_[v] && id_[v] < out_[u];
  }

  bool on_path(int u, int v, int w) const {
    int x = lca(v, w);
    return is_ancestor(x, u) && (is_ancestor(u, v) || is_ancestor(u, w));
  }

  int up(int v, int k) const {
    if (k > depth_[v]) return -1;
    int td = depth_[v] - k;
    while (depth_[head_[v]] > td) {
      v = parent_[head_[v]];
    }
    return vertex_[id_[v] - (depth_[v] - td)];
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
  std::vector<std::vector<int>> adj_;
  std::vector<int> parent_;
  std::vector<int> depth_;
  std::vector<int> sub_;
  std::vector<int> heavy_;
  std::vector<int> head_;
  std::vector<int> id_;
  std::vector<int> out_;
  std::vector<int> vertex_;
  std::vector<unsigned int> inlabel_;
  std::vector<unsigned int> ascendant_;
  std::vector<int> sv_head_;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  std::cin >> n >> q;
  int m = n - 1;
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
  StandardSvLca solver(n);
  for (const auto& [u, v] : edges) {
    solver.add_edge(u, v);
  }
  solver.build(0);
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
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)res);
  }
  double queries_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time queries " << queries_sec << "\n";
  return 0;
}
