// Repository: Library3372
// File: benchmarks/tree/heavy_light_decomposition/solutions/standard_hld.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/heavy_light_decomposition/solutions/standard_hld.cpp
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

struct BiAffine {
  Affine fwd;
  Affine bwd;
};

Affine op_affine(const Affine& x, const Affine& y) {
  return {(unsigned int)((unsigned long long)x.a * y.a % mod),
          (unsigned int)(((unsigned long long)x.b * y.a + y.b) % mod)};
}

BiAffine op_bi(const BiAffine& x, const BiAffine& y) {
  return {op_affine(x.fwd, y.fwd), op_affine(y.bwd, x.bwd)};
}

BiAffine e_bi() { return {{1U, 0U}, {1U, 0U}}; }

struct Query {
  int type;
  int a;
  int b;
  unsigned int c;
  unsigned int d;
};

class SimpleSegTree {
 public:
  explicit SimpleSegTree(const std::vector<BiAffine>& init)
      : n_((int)init.size()),
        size_(n_ > 1 ? (int)std::bit_ceil((unsigned int)n_) : 1),
        d_(2 * size_, e_bi()) {
    for (int i = 0; i < n_; ++i) {
      d_[size_ + i] = init[i];
    }
    for (int i = size_ - 1; i >= 1; --i) {
      d_[i] = op_bi(d_[2 * i], d_[2 * i + 1]);
    }
  }

  void set(int p, const BiAffine& x) {
    p += size_;
    d_[p] = x;
    while (p > 1) {
      p >>= 1;
      d_[p] = op_bi(d_[2 * p], d_[2 * p + 1]);
    }
  }

  BiAffine prod(int l, int r) const {
    BiAffine sml = e_bi();
    BiAffine smr = e_bi();
    l += size_;
    r += size_;
    while (l < r) {
      if (l & 1) sml = op_bi(sml, d_[l++]);
      if (r & 1) smr = op_bi(d_[--r], smr);
      l >>= 1;
      r >>= 1;
    }
    return op_bi(sml, smr);
  }

 private:
  int n_;
  int size_;
  std::vector<BiAffine> d_;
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
  std::vector<Affine> init_v(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> init_v[i].a >> init_v[i].b;
  }
  std::vector<Affine> init_e(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> init_e[i].a >> init_e[i].b;
  }
  std::vector<Query> queries(q);
  for (int i = 0; i < q; ++i) {
    Query& qry = queries[i];
    std::cin >> qry.type;
    if (qry.type == 0 || qry.type == 1) {
      std::cin >> qry.a >> qry.c >> qry.d;
    } else {
      std::cin >> qry.a >> qry.b >> qry.c;
    }
  }

  library3372::internal::Timer timer;
  std::vector<std::vector<int>> adj(n);
  for (const auto& [u, v] : edges) {
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  std::vector<int> parent(n, -1);
  std::vector<int> depth(n, 0);
  std::vector<int> sub_sz(n, 1);
  std::vector<int> heavy(n, -1);
  std::vector<int> head(n, -1);
  std::vector<int> id(n, -1);
  std::vector<int> order;
  order.reserve(n);

  std::vector<int> comp_order;
  comp_order.reserve(n);
  parent[0] = -1;
  depth[0] = 0;
  comp_order.push_back(0);
  for (int qi = 0; qi < (int)comp_order.size(); ++qi) {
    int u = comp_order[qi];
    for (int v : adj[u]) {
      if (v != parent[u]) {
        parent[v] = u;
        depth[v] = depth[u] + 1;
        comp_order.push_back(v);
      }
    }
  }
  for (int i = (int)comp_order.size() - 1; i >= 0; --i) {
    int u = comp_order[i];
    int best = 0;
    for (int v : adj[u]) {
      if (v == parent[u]) continue;
      sub_sz[u] += sub_sz[v];
      if (sub_sz[v] > best) {
        best = sub_sz[v];
        heavy[u] = v;
      }
    }
  }
  int cur_id = 0;
  std::vector<std::pair<int, int>> stk;
  stk.emplace_back(0, 0);
  while (!stk.empty()) {
    auto [u, h] = stk.back();
    stk.pop_back();
    head[u] = h;
    id[u] = cur_id++;
    order.push_back(u);
    for (int v : adj[u]) {
      if (v != parent[u] && v != heavy[u]) {
        stk.emplace_back(v, v);
      }
    }
    if (heavy[u] != -1) stk.emplace_back(heavy[u], h);
  }
  double build_sec = timer.elapsed();

  timer.reset();
  std::vector<BiAffine> seg_v_init(n);
  std::vector<BiAffine> seg_e_init(n, e_bi());
  for (int i = 0; i < n; ++i) {
    int v = order[i];
    seg_v_init[i] = {init_v[v], init_v[v]};
  }
  std::vector<int> edge_pos(m, -1);
  for (int e = 0; e < m; ++e) {
    auto [u, v] = edges[e];
    int child = (parent[u] == v) ? u : v;
    int p = id[child];
    edge_pos[e] = p;
    seg_e_init[p] = {init_e[e], init_e[e]};
  }
  SimpleSegTree seg_v(seg_v_init);
  SimpleSegTree seg_e(seg_e_init);
  double init_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const Query& qry : queries) {
    if (qry.type == 0) {
      int p = id[qry.a];
      Affine fn{qry.c, qry.d};
      seg_v.set(p, {fn, fn});
    } else if (qry.type == 1) {
      int p = edge_pos[qry.a];
      Affine fn{qry.c, qry.d};
      seg_e.set(p, {fn, fn});
    } else {
      bool is_edge = (qry.type == 3);
      const SimpleSegTree& seg = is_edge ? seg_e : seg_v;
      int u = qry.a;
      int v = qry.b;
      Affine up_acc{1U, 0U};
      Affine down_acc{1U, 0U};
      while (head[u] != head[v]) {
        if (depth[head[u]] > depth[head[v]]) {
          up_acc = op_affine(up_acc, seg.prod(id[head[u]], id[u] + 1).bwd);
          u = parent[head[u]];
        } else {
          down_acc = op_affine(seg.prod(id[head[v]], id[v] + 1).fwd, down_acc);
          v = parent[head[v]];
        }
      }
      if (depth[u] > depth[v]) {
        int l = id[v] + (is_edge ? 1 : 0);
        int r = id[u] + 1;
        if (l < r) up_acc = op_affine(up_acc, seg.prod(l, r).bwd);
      } else {
        int l = id[u] + (is_edge ? 1 : 0);
        int r = id[v] + 1;
        if (l < r) down_acc = op_affine(seg.prod(l, r).fwd, down_acc);
      }
      Affine comp = op_affine(up_acc, down_acc);
      unsigned int res =
          (unsigned int)(((unsigned long long)comp.a * qry.c + comp.b) % mod);
      ans_hash = library3372::internal::hash_combine(ans_hash,
                                                     (unsigned long long)res);
    }
  }
  double queries_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time init " << init_sec << "\n";
  std::cout << "time queries " << queries_sec << "\n";
  return 0;
}
