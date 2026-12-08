// Repository: Library3372
// File: library3372/tree/tree_diameter.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/tree/tree_diameter.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_TREE_TREE_DIAMETER_HPP_
#define LIBRARY3372_LIBRARY3372_TREE_TREE_DIAMETER_HPP_

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
#include "library3372/data_structure/union_find.hpp"
#endif

namespace library3372 {

// Tree diameter of an unweighted forest via two-pass BFS
// https://cp-algorithms.com/graph/tree_diameter.html
class TreeDiameter {
 public:
  TreeDiameter() = default;

  explicit TreeDiameter(int n) : n_(n) {
    assert(n >= 0);
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
    uf_ = UnionFind(n);
#endif
    if (n == 0) return;
    adj_head_.assign(n, -1);
    comp_id_.assign(n, -1);
    parent_a_.resize(n);
    parent_edge_a_.resize(n);
    dist_a_.resize(n);
    dist_b_.resize(n);
  }

  int add_edge(int u, int v) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    assert(u != v);
    assert((int)edges_.size() < n_ - 1);
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
    assert(uf_.unite(u, v).has_value());
#endif
    int id = (int)edges_.size();
    edges_.emplace_back(u, v);
    if (comp_id_[u] != -1) comps_[comp_id_[u]].stale = true;
    if (comp_id_[v] != -1) comps_[comp_id_[v]].stale = true;
    all_built_ = false;
    return id;
  }

  void build() {
    if (all_built_) return;
    sync_edges();
    std::vector<int> q;
    bool reserved = false;
    for (int r = 0; r < n_; ++r) {
      int old = comp_id_[r];
      if (old == -1 || comps_[old].stale) {
        if (!reserved && adj_head_[r] != -1) {
          q.reserve(n_);
          reserved = true;
        }
        build_component(r, q);
      }
    }
    all_built_ = true;
  }

  void build(int v) {
    assert(0 <= v && v < n_);
    int old = comp_id_[v];
    if (old != -1 && !comps_[old].stale) return;
    sync_edges();
    std::vector<int> q;
    build_component(v, q);
  }

  int diameter(int v) const {
    int cid = checked_comp(v);
    return comps_[cid].diam;
  }

  std::pair<int, int> endpoints(int v) const {
    const CompInfo& c = comps_[checked_comp(v)];
    return {c.a, c.b};
  }

  std::vector<int> path_vertex(int v) const {
    const CompInfo& c = comps_[checked_comp(v)];
    std::vector<int> res(c.diam + 1);
    for (int cur = c.b, i = c.diam; i >= 0; --i, cur = parent_a_[cur]) {
      res[i] = cur;
    }
    return res;
  }

  std::vector<int> path_edge(int v) const {
    const CompInfo& c = comps_[checked_comp(v)];
    std::vector<int> res(c.diam);
    for (int cur = c.b, i = c.diam - 1; i >= 0; --i, cur = parent_a_[cur]) {
      res[i] = parent_edge_a_[cur];
    }
    return res;
  }

  int eccentricity(int v) const {
    checked_comp(v);
    return std::max(dist_a_[v], dist_b_[v]);
  }

  int farthest(int v) const {
    const CompInfo& c = comps_[checked_comp(v)];
    return dist_a_[v] >= dist_b_[v] ? c.a : c.b;
  }

  std::vector<int> centers(int v) const {
    const CompInfo& c = comps_[checked_comp(v)];
    if (c.c2 == -1) return {c.c1};
    return {c.c1, c.c2};
  }

  std::vector<std::vector<int>> endpoint_groups(int v) const {
    const CompInfo& c = comps_[checked_comp(v)];
    if (c.diam == 0) return {{c.c1}};
    std::vector<std::vector<int>> groups;
    if ((c.diam & 1) == 0) {
      int target = (c.diam >> 1) - 1;
      for (int e = adj_head_[c.c1]; e != -1; e = adj_next_[e]) {
        int nxt = edges_[e >> 1].first ^ edges_[e >> 1].second ^ c.c1;
        std::vector<int> g = collect_at_depth(nxt, c.c1, target);
        if (!g.empty()) groups.push_back(std::move(g));
      }
    } else {
      int target = c.diam >> 1;
      groups.push_back(collect_at_depth(c.c1, c.c2, target));
      groups.push_back(collect_at_depth(c.c2, c.c1, target));
    }
    return groups;
  }

 private:
  struct BfsItem {
    int u;
    int p;
    int d;
  };

  struct CompInfo {
    int a;
    int b;
    int diam;
    int c1;
    int c2;
    bool stale;
  };

  std::vector<int> collect_at_depth(int start, int forbidden_parent,
                                    int target_dist) const {
    if (target_dist == 0) return {start};
    std::vector<int> res;
    std::vector<BfsItem> q;
    q.push_back({start, forbidden_parent, 0});
    for (int i = 0; i < (int)q.size(); ++i) {
      auto [u, p, d] = q[i];
      int nd = d + 1;
      for (int e = adj_head_[u]; e != -1; e = adj_next_[e]) {
        int nxt = edges_[e >> 1].first ^ edges_[e >> 1].second ^ u;
        if (nxt == p) continue;
        if (nd == target_dist) {
          res.push_back(nxt);
        } else {
          q.push_back({nxt, u, nd});
        }
      }
    }
    return res;
  }

  int checked_comp(int v) const {
    assert(0 <= v && v < n_);
    int cid = comp_id_[v];
    assert(cid != -1 && !comps_[cid].stale);
    return cid;
  }

  void sync_edges() {
    int m = (int)edges_.size();
    if (synced_edges_ == m) return;
    adj_next_.resize(2 * m);
    for (int i = synced_edges_; i < m; ++i) {
      auto [u, v] = edges_[i];
      adj_next_[2 * i] = adj_head_[u];
      adj_head_[u] = 2 * i;
      adj_next_[2 * i + 1] = adj_head_[v];
      adj_head_[v] = 2 * i + 1;
    }
    synced_edges_ = m;
  }

  void build_component(int r, std::vector<int>& q) {
    int cid = (int)comps_.size();
    if (adj_head_[r] == -1) {
      comp_id_[r] = cid;
      parent_a_[r] = -1;
      parent_edge_a_[r] = -1;
      dist_a_[r] = 0;
      dist_b_[r] = 0;
      comps_.push_back({r, r, 0, r, -1, false});
      return;
    }

    q.clear();
    comp_id_[r] = cid;
    q.push_back(r);
    for (int i = 0; i < (int)q.size(); ++i) {
      int u = q[i];
      for (int e = adj_head_[u]; e != -1; e = adj_next_[e]) {
        int v = edges_[e >> 1].first ^ edges_[e >> 1].second ^ u;
        if (comp_id_[v] != cid) {
          comp_id_[v] = cid;
          q.push_back(v);
        }
      }
    }
    int a = q.back();

    q.clear();
    parent_a_[a] = -1;
    parent_edge_a_[a] = -1;
    dist_a_[a] = 0;
    q.push_back(a);
    for (int i = 0; i < (int)q.size(); ++i) {
      int u = q[i];
      int p = parent_a_[u];
      int d = dist_a_[u] + 1;
      for (int e = adj_head_[u]; e != -1; e = adj_next_[e]) {
        int eid = e >> 1;
        int v = edges_[eid].first ^ edges_[eid].second ^ u;
        if (v != p) {
          parent_a_[v] = u;
          parent_edge_a_[v] = eid;
          dist_a_[v] = d;
          q.push_back(v);
        }
      }
    }
    int b = q.back();
    int diam = dist_a_[b];

    int half = diam >> 1;
    int mid = (diam + 1) >> 1;
    int c1 = -1;
    int c2 = -1;
    for (int cur = b, step = 0; cur != -1; cur = parent_a_[cur], ++step) {
      dist_b_[cur] = step;
      dist_a_[cur] = ~dist_a_[cur];
      if (step == mid) c1 = cur;
      if ((diam & 1) != 0 && step == half) c2 = cur;
    }
    for (int u : q) {
      if (dist_a_[u] < 0) {
        dist_a_[u] = ~dist_a_[u];
      } else {
        dist_b_[u] = dist_b_[parent_a_[u]] + 1;
      }
    }

    comps_.push_back({a, b, diam, c1, c2, false});
  }

  int n_ = 0;
  int synced_edges_ = 0;
  bool all_built_ = false;
  std::vector<std::pair<int, int>> edges_;
  std::vector<int> adj_head_;
  std::vector<int> adj_next_;
  std::vector<int> comp_id_;
  std::vector<int> parent_a_;
  std::vector<int> parent_edge_a_;
  std::vector<int> dist_a_;
  std::vector<int> dist_b_;
  std::vector<CompInfo> comps_;
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
  UnionFind uf_;
#endif
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_TREE_TREE_DIAMETER_HPP_
