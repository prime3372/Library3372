// Repository: Library3372
// File: benchmarks/tree/lowest_common_ancestor/solutions/binary_lifting.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/lowest_common_ancestor/solutions/binary_lifting.cpp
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

class BinaryLiftingLca {
 public:
  explicit BinaryLiftingLca(int n)
      : n_(n), adj_head_(n, -1), depth_(n, 0), tin_(n, -1), tout_(n, -1) {}

  void add_edge(int u, int v) {
    int id = (int)edges_.size();
    edges_.emplace_back(u, v);
    adj_next_.push_back(adj_head_[u]);
    adj_head_[u] = 2 * id;
    adj_next_.push_back(adj_head_[v]);
    adj_head_[v] = 2 * id + 1;
  }

  void build(int root) {
    struct Frame {
      int u;
      int p;
      int e;
    };
    std::vector<int> parent(n_, -1);
    std::vector<Frame> stk;
    stk.push_back({root, -1, adj_head_[root]});
    depth_[root] = 0;
    int timer = 0;
    tin_[root] = timer++;
    int max_d = 0;

    while (!stk.empty()) {
      Frame& f = stk.back();
      int u = f.u;
      int e = f.e;
      if (e != -1) {
        f.e = adj_next_[e];
        int v = edges_[e >> 1].first ^ edges_[e >> 1].second ^ u;
        if (v == f.p) continue;
        parent[v] = u;
        depth_[v] = depth_[u] + 1;
        if (depth_[v] > max_d) max_d = depth_[v];
        tin_[v] = timer++;
        stk.push_back({v, u, adj_head_[v]});
      } else {
        tout_[u] = timer;
        stk.pop_back();
      }
    }

    lg_ = (max_d <= 0) ? 1 : std::bit_width((unsigned int)max_d);
    up_.assign((long long)lg_ * n_, -1);
    for (int i = 0; i < n_; ++i) {
      up_[i] = parent[i];
    }
    for (int k = 1; k < lg_; ++k) {
      const int* prev = up_.data() + (long long)(k - 1) * n_;
      int* cur = up_.data() + (long long)k * n_;
      for (int i = 0; i < n_; ++i) {
        int p = prev[i];
        cur[i] = (p == -1) ? -1 : prev[p];
      }
    }
  }

  int up(int v, int k) const {
    if (k > depth_[v]) return -1;
    while (k != 0) {
      int b = std::countr_zero((unsigned int)k);
      v = up_[(long long)b * n_ + v];
      k &= k - 1;
    }
    return v;
  }

  int lca(int u, int v) const {
    if (depth_[u] < depth_[v]) std::swap(u, v);
    u = up(u, depth_[u] - depth_[v]);
    if (u == v) return u;
    for (int k = lg_ - 1; k >= 0; --k) {
      int pu = up_[(long long)k * n_ + u];
      int pv = up_[(long long)k * n_ + v];
      if (pu != pv) {
        u = pu;
        v = pv;
      }
    }
    return up_[u];
  }

  int lca(int u, int v, int root) const {
    return lca(u, v) ^ lca(u, root) ^ lca(v, root);
  }

  int dist(int u, int v) const {
    int w = lca(u, v);
    return depth_[u] + depth_[v] - 2 * depth_[w];
  }

  bool is_ancestor(int u, int v) const {
    return tin_[u] <= tin_[v] && tin_[v] < tout_[u];
  }

  bool on_path(int u, int v, int w) const {
    int x = lca(v, w);
    return is_ancestor(x, u) && (is_ancestor(u, v) || is_ancestor(u, w));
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
  int lg_ = 1;
  std::vector<std::pair<int, int>> edges_;
  std::vector<int> adj_head_;
  std::vector<int> adj_next_;
  std::vector<int> depth_;
  std::vector<int> tin_;
  std::vector<int> tout_;
  std::vector<int> up_;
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
  BinaryLiftingLca solver(n);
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
