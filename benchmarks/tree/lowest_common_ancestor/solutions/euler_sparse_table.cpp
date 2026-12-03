// Repository: Library3372
// File: benchmarks/tree/lowest_common_ancestor/solutions/euler_sparse_table.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/lowest_common_ancestor/solutions/euler_sparse_table.cpp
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

struct Query {
  int type;
  int a;
  int b;
  int c;
};

class EulerSparseTableLca {
 public:
  explicit EulerSparseTableLca(int n)
      : n_(n),
        adj_head_(n, -1),
        parent_(n, -1),
        depth_(n, 0),
        tin_(n, -1),
        tout_(n, -1),
        first_pos_(n, -1),
        head_(n, -1),
        id_(n, -1),
        heavy_(n, -1),
        sub_(n, 0) {}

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
      int e;
    };
    std::vector<int> order;
    std::vector<Frame> stk;
    stk.push_back({root, adj_head_[root]});
    parent_[root] = -1;
    depth_[root] = 0;
    sub_[root] = 1;
    int timer = 0;
    tin_[root] = timer++;
    first_pos_[root] = (int)euler_.size();
    euler_.push_back(root);
    order.push_back(root);

    while (!stk.empty()) {
      Frame& f = stk.back();
      int u = f.u;
      int e = f.e;
      if (e != -1) {
        f.e = adj_next_[e];
        int v = edges_[e >> 1].first ^ edges_[e >> 1].second ^ u;
        if (v == parent_[u]) continue;
        parent_[v] = u;
        depth_[v] = depth_[u] + 1;
        sub_[v] = 1;
        tin_[v] = timer++;
        first_pos_[v] = (int)euler_.size();
        euler_.push_back(v);
        order.push_back(v);
        stk.push_back({v, adj_head_[v]});
      } else {
        tout_[u] = timer;
        stk.pop_back();
        if (!stk.empty()) {
          int p = stk.back().u;
          sub_[p] += sub_[u];
          if (heavy_[p] == -1 || sub_[u] > sub_[heavy_[p]]) heavy_[p] = u;
          euler_.push_back(p);
        }
      }
    }

    int m = (int)euler_.size();
    int lg = (m <= 1) ? 1 : std::bit_width((unsigned int)m);
    st_.resize((long long)lg * m);
    for (int i = 0; i < m; ++i) {
      st_[i] = euler_[i];
    }
    for (int k = 1; k < lg; ++k) {
      const int* prev = st_.data() + (long long)(k - 1) * m;
      int* cur = st_.data() + (long long)k * m;
      int half = 1 << (k - 1);
      int limit = m - (1 << k) + 1;
      for (int i = 0; i < limit; ++i) {
        int a = prev[i];
        int b = prev[i + half];
        cur[i] = (depth_[a] < depth_[b]) ? a : b;
      }
    }
    euler_len_ = m;

    // HLD order for up/jump
    int comp_sz = (int)order.size();
    std::vector<int> next_pos(n_);
    vertex_.resize(comp_sz);
    auto assign = [&](int u, int id, int h) {
      int sz = sub_[u];
      int hv = heavy_[u];
      id_[u] = id;
      head_[u] = h;
      vertex_[id] = u;
      next_pos[u] = id + 1 + (hv != -1 ? sub_[hv] : 0);
      return sz;
    };
    assign(root, 0, root);
    for (int i = 1; i < comp_sz; ++i) {
      int u = order[i];
      int p = parent_[u];
      if (u == heavy_[p]) {
        assign(u, id_[p] + 1, head_[p]);
      } else {
        next_pos[p] += assign(u, next_pos[p], u);
      }
    }
  }

  int lca(int u, int v) const {
    int l = first_pos_[u];
    int r = first_pos_[v];
    if (l > r) std::swap(l, r);
    int k = std::bit_width((unsigned int)(r - l + 1)) - 1;
    const int* row = st_.data() + (long long)k * euler_len_;
    int a = row[l];
    int b = row[r - (1 << k) + 1];
    return (depth_[a] < depth_[b]) ? a : b;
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
  int euler_len_ = 0;
  std::vector<std::pair<int, int>> edges_;
  std::vector<int> adj_head_;
  std::vector<int> adj_next_;
  std::vector<int> parent_;
  std::vector<int> depth_;
  std::vector<int> tin_;
  std::vector<int> tout_;
  std::vector<int> first_pos_;
  std::vector<int> euler_;
  std::vector<int> st_;
  std::vector<int> head_;
  std::vector<int> id_;
  std::vector<int> heavy_;
  std::vector<int> sub_;
  std::vector<int> vertex_;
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
  EulerSparseTableLca solver(n);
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
