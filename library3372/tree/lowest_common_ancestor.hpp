// Repository: Library3372
// File: library3372/tree/lowest_common_ancestor.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/tree/lowest_common_ancestor.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_TREE_LOWEST_COMMON_ANCESTOR_HPP_
#define LIBRARY3372_LIBRARY3372_TREE_LOWEST_COMMON_ANCESTOR_HPP_

#include <bit>
#include <cassert>
#include <utility>
#include <vector>

#include "library3372/internal/debug/debug.hpp"
#ifdef LIBRARY3372_INTERNAL_DEBUG
#include "library3372/data_structure/union_find.hpp"
#endif

namespace library3372 {

// Lowest Common Ancestor via Schieber-Vishkin algorithm and HLD
// https://en.wikipedia.org/wiki/Lowest_common_ancestor
// https://en.wikipedia.org/wiki/Heavy_path_decomposition
class LowestCommonAncestor {
 public:
  LowestCommonAncestor() = default;

  explicit LowestCommonAncestor(int n) : n_(n) {
    assert(n >= 0);
#ifdef LIBRARY3372_INTERNAL_DEBUG
    uf_ = UnionFind(n);
#endif
    if (n == 0) return;
    comp_id_.assign(n, -1);
    adj_head_.assign(n, -1);
    id_.resize(n);
    out_.resize(n);
    head_.resize(n);
    parent_.resize(n);
    depth_.resize(n);
    inlabel_.resize(n);
    ascendant_.resize(n);
    heavy_.resize(n);
    next_pos_.resize(n);
    vertex_.reserve(n);
    sv_head_.reserve(n);
  }

  void add_edge(int u, int v) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    assert(u != v);
    assert((int)edges_.size() < n_ - 1);
#ifdef LIBRARY3372_INTERNAL_DEBUG
    assert(uf_.unite(u, v).has_value());
#endif
    int eid = (int)edges_.size();
    edges_.emplace_back(u, v);
    adj_next_.push_back(adj_head_[u]);
    adj_head_[u] = 2 * eid;
    adj_next_.push_back(adj_head_[v]);
    adj_head_[v] = 2 * eid + 1;
    if (comp_id_[u] != -1) comps_[comp_id_[u]].stale = true;
    if (comp_id_[v] != -1) comps_[comp_id_[v]].stale = true;
  }

  void build(int root) {
    assert(0 <= root && root < n_);
    int old_cid = comp_id_[root];
    if (old_cid != -1 && !comps_[old_cid].stale) {
      if (comps_[old_cid].root == root) return;
      if ((int)edges_.size() == n_ - 1) {
        comps_.clear();
        vertex_.clear();
        sv_head_.clear();
        build_peel(root);
        return;
      }
      build_bfs(root, comps_[old_cid].v_base);
      return;
    }

    if (comps_.empty() && (int)edges_.size() == n_ - 1) {
      build_peel(root);
      return;
    }
    build_bfs(root, -1);
  }

  int lca(int u, int v) const {
    int cid = checked_comp(u);
    assert(0 <= v && v < n_);
#ifdef LIBRARY3372_INTERNAL_DEBUG
    assert(cid == comp_id_[v]);
#endif
    return lca_unchecked(u, v, cid);
  }

  int lca(int u, int v, int root) const {
    int cid = checked_comp(u);
    assert(0 <= v && v < n_);
    assert(0 <= root && root < n_);
#ifdef LIBRARY3372_INTERNAL_DEBUG
    assert(cid == comp_id_[v] && cid == comp_id_[root]);
#endif
    return lca_unchecked(u, v, cid) ^ lca_unchecked(u, root, cid) ^
           lca_unchecked(v, root, cid);
  }

  int dist(int u, int v) const {
    int w = lca(u, v);
    return (int)((long long)depth_[u] + depth_[v] - 2LL * depth_[w]);
  }

  int up(int v, int k) const {
    int cid = checked_comp(v);
    assert(k >= 0);
    if (k > depth_[v]) return -1;
    if (k == 0) return v;
    return up_unchecked(v, k, comps_[cid].v_base);
  }

  int jump(int u, int v, int k) const {
    int cid = checked_comp(u);
    assert(0 <= v && v < n_);
#ifdef LIBRARY3372_INTERNAL_DEBUG
    assert(cid == comp_id_[v]);
#endif
    assert(k >= 0);
    int w = lca_unchecked(u, v, cid);
    int d1 = depth_[u] - depth_[w];
    int v_base = comps_[cid].v_base;
    if (k <= d1) return up_unchecked(u, k, v_base);
    long long d = (long long)d1 + (depth_[v] - depth_[w]);
    if (k > d) return -1;
    return up_unchecked(v, (int)(d - k), v_base);
  }

  int parent(int v) const {
    assert(0 <= v && v < n_);
#ifdef LIBRARY3372_INTERNAL_DEBUG
    checked_comp(v);
#endif
    return parent_[v];
  }

  int depth(int v) const {
    assert(0 <= v && v < n_);
#ifdef LIBRARY3372_INTERNAL_DEBUG
    checked_comp(v);
#endif
    return depth_[v];
  }

  bool is_ancestor(int u, int v) const {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
#ifdef LIBRARY3372_INTERNAL_DEBUG
    int cid = checked_comp(u);
    assert(cid == comp_id_[v]);
#endif
    return is_ancestor_unchecked(u, v);
  }

  bool on_path(int u, int v, int w) const {
    int cid = checked_comp(u);
    assert(0 <= v && v < n_);
    assert(0 <= w && w < n_);
#ifdef LIBRARY3372_INTERNAL_DEBUG
    assert(cid == comp_id_[v] && cid == comp_id_[w]);
#endif
    int x = lca_unchecked(v, w, cid);
    return is_ancestor_unchecked(x, u) &&
           (is_ancestor_unchecked(u, v) || is_ancestor_unchecked(u, w));
  }

 private:
  struct Component {
    int root;
    int v_base;
    bool stale;
  };

  int checked_comp(int v) const {
    assert(0 <= v && v < n_);
    int cid = comp_id_[v];
#ifdef LIBRARY3372_INTERNAL_DEBUG
    assert(cid != -1 && !comps_[cid].stale);
#endif
    return cid;
  }

  unsigned int calc_inlabel(int u) const {
    unsigned int tin = (unsigned int)(id_[u] + 1);
    unsigned int tout = (unsigned int)out_[u];
    int h = std::bit_width((tin - 1U) ^ tout) - 1;
    return tout & (~0U << h);
  }

  void assign_node(int u, int local_id, int h, int v_base, int* next_pos) {
    int sz = out_[u];
    int hv = heavy_[u];
    id_[u] = local_id;
    head_[u] = h;
    vertex_[v_base + local_id] = u;
    next_pos[u] = local_id + 1 + (hv != -1 ? out_[hv] : 0);
    out_[u] = local_id + sz;
  }

  void init_root(int root, int v_base, int* next_pos) {
    assign_node(root, 0, root, v_base, next_pos);
    unsigned int r_in = calc_inlabel(root);
    inlabel_[root] = r_in;
    ascendant_[root] = r_in & (0U - r_in);
    sv_head_[v_base + (int)r_in - 1] = root;
  }

  void init_child(int u, int v_base, int* next_pos) {
    int p = parent_[u];
    if (u == heavy_[p]) {
      assign_node(u, id_[p] + 1, head_[p], v_base, next_pos);
    } else {
      int csz = out_[u];
      assign_node(u, next_pos[p], u, v_base, next_pos);
      next_pos[p] += csz;
    }
    depth_[u] = depth_[p] + 1;
    unsigned int inl = calc_inlabel(u);
    inlabel_[u] = inl;
    ascendant_[u] = ascendant_[p] | (inl & (0U - inl));
    if (inl != inlabel_[p]) sv_head_[v_base + (int)inl - 1] = u;
  }

  void build_peel(int root) {
    out_.assign(n_, 1);
    heavy_.assign(n_, -1);
    std::vector<int> deg(n_, 0);
    std::vector<int> xor_adj(n_, 0);
    for (const auto& [u, v] : edges_) {
      ++deg[u];
      ++deg[v];
      xor_adj[u] ^= v;
      xor_adj[v] ^= u;
    }
    deg[root] = -1;

    std::vector<int> order;
    order.reserve(n_);
    for (int i = 0; i < n_; ++i) {
      int u = i;
      while (deg[u] == 1) {
        int p = xor_adj[u];
        deg[u] = 0;
        parent_[u] = p;
        order.push_back(u);
        int sz_u = out_[u];
        out_[p] += sz_u;
        if (heavy_[p] == -1 || sz_u > out_[heavy_[p]]) heavy_[p] = u;
        xor_adj[p] ^= u;
        --deg[p];
        u = p;
      }
    }
    assert((int)order.size() == n_ - 1);

    comp_id_.assign(n_, 0);
    parent_[root] = -1;
    depth_[root] = 0;
    vertex_.resize(n_);
    sv_head_.resize(n_);

    int* np = deg.data();
    init_root(root, 0, np);
    for (int i = n_ - 2; i >= 0; --i) {
      init_child(order[i], 0, np);
    }

    comps_.push_back({root, 0, false});
  }

  void build_bfs(int root, int reuse_v_base) {
    int cid = (int)comps_.size();
    std::vector<int> order;
    order.push_back(root);
    comp_id_[root] = cid;
    heavy_[root] = -1;
    out_[root] = 1;
    parent_[root] = -1;
    depth_[root] = 0;

    for (int i = 0; i < (int)order.size(); ++i) {
      int u = order[i];
      int p = parent_[u];
      for (int e = adj_head_[u]; e != -1; e = adj_next_[e]) {
        int v = edges_[e >> 1].first ^ edges_[e >> 1].second ^ u;
        if (v == p) continue;
        assert(comp_id_[v] != cid);
        comp_id_[v] = cid;
        heavy_[v] = -1;
        parent_[v] = u;
        out_[v] = 1;
        order.push_back(v);
      }
    }

    int comp_sz = (int)order.size();
    for (int i = comp_sz - 1; i >= 1; --i) {
      int u = order[i];
      int p = parent_[u];
      out_[p] += out_[u];
      if (heavy_[p] == -1 || out_[u] > out_[heavy_[p]]) heavy_[p] = u;
    }

    int v_base = reuse_v_base;
    if (v_base == -1) {
      v_base = (int)vertex_.size();
      vertex_.resize(v_base + comp_sz);
      sv_head_.resize(v_base + comp_sz);
    }
    int* np = next_pos_.data();

    init_root(root, v_base, np);
    for (int i = 1; i < comp_sz; ++i) {
      init_child(order[i], v_base, np);
    }

    comps_.push_back({root, v_base, false});
  }

  int lca_unchecked(int u, int v, int cid) const {
    unsigned int iu = inlabel_[u];
    unsigned int iv = inlabel_[v];
    if (iu == iv) return depth_[u] < depth_[v] ? u : v;
    int b = std::bit_width((iu ^ iv) | (iu & (0U - iu)) | (iv & (0U - iv))) - 1;
    int j = std::countr_zero((ascendant_[u] & ascendant_[v]) & (~0U << b));
    unsigned int iz = ((iu >> j) | 1U) << j;
    int sv_base = comps_[cid].v_base - 1;
    int xu = u;
    if (iu != iz) {
      int k = std::bit_width(ascendant_[u] & ((1U << j) - 1U)) - 1;
      unsigned int w = ((iu >> k) | 1U) << k;
      xu = parent_[sv_head_[sv_base + (int)w]];
    }
    int xv = v;
    if (iv != iz) {
      int k = std::bit_width(ascendant_[v] & ((1U << j) - 1U)) - 1;
      unsigned int w = ((iv >> k) | 1U) << k;
      xv = parent_[sv_head_[sv_base + (int)w]];
    }
    return depth_[xu] < depth_[xv] ? xu : xv;
  }

  bool is_ancestor_unchecked(int u, int v) const {
    return id_[u] <= id_[v] && id_[v] < out_[u];
  }

  int up_unchecked(int v, int k, int v_base) const {
    int target_depth = depth_[v] - k;
    while (depth_[head_[v]] > target_depth) {
      v = parent_[head_[v]];
    }
    return vertex_[v_base + id_[v] - (depth_[v] - target_depth)];
  }

  int n_ = 0;
  std::vector<std::pair<int, int>> edges_;
  std::vector<int> adj_head_;
  std::vector<int> adj_next_;
  std::vector<int> comp_id_;
  std::vector<int> id_;
  std::vector<int> out_;
  std::vector<int> head_;
  std::vector<int> parent_;
  std::vector<int> depth_;
  std::vector<unsigned int> inlabel_;
  std::vector<unsigned int> ascendant_;
  std::vector<int> sv_head_;
  std::vector<int> vertex_;
  std::vector<int> heavy_;
  std::vector<int> next_pos_;
  std::vector<Component> comps_;
#ifdef LIBRARY3372_INTERNAL_DEBUG
  UnionFind uf_;
#endif
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_TREE_LOWEST_COMMON_ANCESTOR_HPP_
