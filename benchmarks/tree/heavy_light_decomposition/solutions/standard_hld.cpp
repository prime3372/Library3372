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

struct Affine {
  unsigned int a;
  unsigned int b;
};

struct BiAffine {
  Affine fwd;
  Affine bwd;
};

Affine op_affine(const Affine& x, const Affine& y) {
  return {x.a * y.a, x.b * y.a + y.b};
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

class SimpleBit {
 public:
  explicit SimpleBit(const std::vector<unsigned long long>& init)
      : n_((int)init.size()), bit_(n_ + 1, 0ULL), val_(init) {
    for (int i = 0; i < n_; ++i) {
      bit_[i + 1] = init[i];
    }
    for (int i = 1; i <= n_; ++i) {
      int j = i + (i & -i);
      if (j <= n_) bit_[j] += bit_[i];
    }
  }

  void set(int p, unsigned long long x) {
    unsigned long long d = x - val_[p];
    val_[p] = x;
    for (int i = p + 1; i <= n_; i += i & -i) {
      bit_[i] += d;
    }
  }

  unsigned long long sum(int l, int r) const {
    unsigned long long s = 0ULL;
    while (r > l) {
      s += bit_[r];
      r -= r & -r;
    }
    while (l > r) {
      s -= bit_[l];
      l -= l & -l;
    }
    return s;
  }

 private:
  int n_;
  std::vector<unsigned long long> bit_;
  std::vector<unsigned long long> val_;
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
    } else if (qry.type == 2 || qry.type == 3) {
      std::cin >> qry.a >> qry.b >> qry.c;
    } else {
      std::cin >> qry.a;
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
  std::vector<int> out(n, -1);
  std::vector<int> order;
  order.reserve(n);

  std::vector<int> roots;
  if (root != -1) {
    roots.push_back(root);
  } else {
    for (int i = 0; i < n; ++i) {
      if (id[i] == -1 && head[i] == -1) {
        // Defer root discovery until BFS visits.
      }
    }
  }

  std::vector<int> comp_order;
  std::vector<signed char> vis(n, 0);
  int cur_id = 0;
  auto process_root = [&](int r) {
    comp_order.clear();
    vis[r] = 1;
    parent[r] = -1;
    depth[r] = 0;
    comp_order.push_back(r);
    for (int qi = 0; qi < (int)comp_order.size(); ++qi) {
      int u = comp_order[qi];
      for (int v : adj[u]) {
        if (vis[v] == 0) {
          vis[v] = 1;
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
    std::vector<std::pair<int, int>> stk;
    stk.emplace_back(r, r);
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
    for (int i = (int)comp_order.size() - 1; i >= 0; --i) {
      int u = comp_order[i];
      out[u] = id[u] + sub_sz[u];
    }
  };

  if (root != -1) {
    process_root(root);
  } else {
    for (int r = 0; r < n; ++r) {
      if (vis[r] == 0) process_root(r);
    }
  }
  double build_sec = timer.elapsed();

  timer.reset();
  int built_cnt = cur_id;
  std::vector<BiAffine> seg_v_init(built_cnt);
  std::vector<BiAffine> seg_e_init(built_cnt, e_bi());
  std::vector<unsigned long long> ft_v_init(built_cnt);
  std::vector<unsigned long long> ft_e_init(built_cnt, 0ULL);
  for (int i = 0; i < built_cnt; ++i) {
    int v = order[i];
    seg_v_init[i] = {init_v[v], init_v[v]};
    ft_v_init[i] = init_v[v].b;
  }
  std::vector<int> edge_pos(m, -1);
  for (int e = 0; e < m; ++e) {
    auto [u, v] = edges[e];
    if (vis[u] == 0) continue;
    int child = (parent[u] == v) ? u : v;
    int p = id[child];
    edge_pos[e] = p;
    seg_e_init[p] = {init_e[e], init_e[e]};
    ft_e_init[p] = init_e[e].b;
  }
  SimpleSegTree seg_v(seg_v_init);
  SimpleSegTree seg_e(seg_e_init);
  SimpleBit ft_v(ft_v_init);
  SimpleBit ft_e(ft_e_init);
  double init_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const Query& qry : queries) {
    if (qry.type == 0) {
      int p = id[qry.a];
      Affine fn{qry.c, qry.d};
      seg_v.set(p, {fn, fn});
      ft_v.set(p, (unsigned long long)qry.d);
    } else if (qry.type == 1) {
      int p = edge_pos[qry.a];
      Affine fn{qry.c, qry.d};
      seg_e.set(p, {fn, fn});
      ft_e.set(p, (unsigned long long)qry.d);
    } else if (qry.type == 2 || qry.type == 3) {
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
      unsigned int res = comp.a * qry.c + comp.b;
      ans_hash = library3372::internal::hash_combine(ans_hash,
                                                     (unsigned long long)res);
    } else if (qry.type == 4) {
      unsigned long long res = ft_v.sum(id[qry.a], out[qry.a]);
      ans_hash = library3372::internal::hash_combine(ans_hash, res);
    } else {
      unsigned long long res = ft_e.sum(id[qry.a] + 1, out[qry.a]);
      ans_hash = library3372::internal::hash_combine(ans_hash, res);
    }
  }
  double queries_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time init " << init_sec << "\n";
  std::cout << "time queries " << queries_sec << "\n";
  return 0;
}
