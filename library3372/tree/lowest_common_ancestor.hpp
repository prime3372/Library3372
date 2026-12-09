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

#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
#include "library3372/data_structure/union_find.hpp"
#endif

namespace library3372 {

// Lowest Common Ancestor via Schieber-Vishkin algorithm and HLD
// https://en.wikipedia.org/wiki/Lowest_common_ancestor
// https://en.wikipedia.org/wiki/Heavy_path_decomposition
class LowestCommonAncestor {
 public:
  LowestCommonAncestor() = default;

  explicit LowestCommonAncestor(int n) : n_(0 <= n && n <= (1 << 30) ? n : 0) {
    assert(0 <= n && n <= (1 << 30));
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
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
    sv_.resize(n);
    heavy_.resize(n);
    next_pos_.resize(n);
    vertex_.reserve(n);
    sv_parent_.reserve(n + 1);
  }

  void add_edge(int u, int v) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    assert(u != v);
    assert((int)edges_.size() < n_ - 1);
    single_tree_ = false;
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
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
        single_tree_ = false;
        comps_.clear();
        vertex_.clear();
        sv_parent_.clear();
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

  [[gnu::always_inline]] int lca(int u, int v) const {
    assert(valid_pair(u, v));
    return lca_unchecked(u, v);
  }

  [[gnu::always_inline]] int lca(int u, int v, int root) const {
    assert(valid_triple(u, v, root));
    return lca_unchecked(u, v) ^ lca_unchecked(u, root) ^
           lca_unchecked(v, root);
  }

  [[gnu::always_inline]] int dist(int u, int v) const {
    int w = lca(u, v);
    return (int)((long long)depth_[u] + depth_[v] - 2LL * depth_[w]);
  }

  [[gnu::always_inline]] int up(int v, int k) const {
    assert(valid_vertex(v) && k >= 0);
    if (k > depth_[v]) return -1;
    if (k == 0) return v;
    return up_unchecked(v, k);
  }

  [[gnu::always_inline]] int jump(int u, int v, int k) const {
    assert(valid_pair(u, v) && k >= 0);
    int w = lca_unchecked(u, v);
    int d1 = depth_[u] - depth_[w];
    if (k <= d1) return up_unchecked(u, k);
    long long d = (long long)d1 + (depth_[v] - depth_[w]);
    if (k > d) return -1;
    return up_unchecked(v, (int)(d - k));
  }

  [[gnu::always_inline]] int parent(int v) const {
    assert(valid_vertex(v));
    return parent_[v];
  }

  [[gnu::always_inline]] int depth(int v) const {
    assert(valid_vertex(v));
    return depth_[v];
  }

  [[gnu::always_inline]] bool is_ancestor(int u, int v) const {
    assert(valid_pair(u, v));
    return is_ancestor_unchecked(u, v);
  }

  [[gnu::always_inline]] bool on_path(int u, int v, int w) const {
    assert(valid_triple(u, v, w));
    int x = lca_unchecked(v, w);
    return is_ancestor_unchecked(x, u) &&
           (is_ancestor_unchecked(u, v) || is_ancestor_unchecked(u, w));
  }

 private:
  struct Component {
    int root;
    int v_base;
    bool stale;
  };

  struct SvLabel {
    unsigned int inlabel;
    unsigned int ascendant;
  };

  [[gnu::noinline]] bool valid_vertex_slow(int v) const {
    if ((unsigned int)v >= (unsigned int)n_) return false;
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
    int cid = comp_id_[v];
    return cid != -1 && !comps_[cid].stale;
#else
    return true;
#endif
  }

  [[gnu::noinline]] bool valid_pair_slow(int u, int v) const {
    if ((unsigned int)u >= (unsigned int)n_ ||
        (unsigned int)v >= (unsigned int)n_) {
      return false;
    }
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
    int cid = comp_id_[u];
    return cid != -1 && !comps_[cid].stale && cid == comp_id_[v];
#else
    return true;
#endif
  }

  [[gnu::noinline]] bool valid_triple_slow(int u, int v, int w) const {
    if ((unsigned int)u >= (unsigned int)n_ ||
        (unsigned int)v >= (unsigned int)n_ ||
        (unsigned int)w >= (unsigned int)n_) {
      return false;
    }
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
    int cid = comp_id_[u];
    return cid != -1 && !comps_[cid].stale && cid == comp_id_[v] &&
           cid == comp_id_[w];
#else
    return true;
#endif
  }

  [[gnu::always_inline]] bool valid_vertex(int v) const {
    if (single_tree_) return (unsigned int)v < (unsigned int)n_;
    return valid_vertex_slow(v);
  }

  [[gnu::always_inline]] bool valid_pair(int u, int v) const {
    if (single_tree_) {
      return (unsigned int)u < (unsigned int)n_ &&
             (unsigned int)v < (unsigned int)n_;
    }
    return valid_pair_slow(u, v);
  }

  [[gnu::always_inline]] bool valid_triple(int u, int v, int w) const {
    if (single_tree_) {
      return (unsigned int)u < (unsigned int)n_ &&
             (unsigned int)v < (unsigned int)n_ &&
             (unsigned int)w < (unsigned int)n_;
    }
    return valid_triple_slow(u, v, w);
  }

  unsigned int calc_inlabel(int u) const {
    unsigned int tin = (unsigned int)(id_[u] + 1);
    unsigned int tout = (unsigned int)out_[u];
    int h = std::bit_width((tin - 1U) ^ tout) - 1;
    return tout & (~0U << h);
  }

  void assign_node(int u, int global_id, int h, int* next_pos) {
    int sz = out_[u];
    int hv = heavy_[u];
    id_[u] = global_id;
    head_[u] = h;
    vertex_[global_id] = u;
    next_pos[u] = global_id + 1 + (hv != -1 ? out_[hv] : 0);
    out_[u] = global_id + sz;
  }

  void init_root(int root, int v_base, int* next_pos) {
    assign_node(root, v_base, root, next_pos);
    unsigned int r_in = calc_inlabel(root);
    sv_[root] = {r_in, r_in & (0U - r_in)};
    sv_parent_[r_in] = -1;
  }

  void init_child(int u, int* next_pos) {
    int p = parent_[u];
    if (u == heavy_[p]) {
      assign_node(u, id_[p] + 1, head_[p], next_pos);
    } else {
      int csz = out_[u];
      assign_node(u, next_pos[p], u, next_pos);
      next_pos[p] += csz;
    }
    depth_[u] = depth_[p] + 1;
    unsigned int inl = calc_inlabel(u);
    unsigned int p_inl = sv_[p].inlabel;
    sv_[u] = {inl, sv_[p].ascendant | (inl & (0U - inl))};
    if (inl != p_inl) sv_parent_[inl] = p;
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
    sv_parent_.resize(n_ + 1);

    int* np = deg.data();
    init_root(root, 0, np);
    for (int i = n_ - 2; i >= 0; --i) {
      init_child(order[i], np);
    }

    comps_.push_back({root, 0, false});
    single_tree_ = true;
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
      sv_parent_.resize(v_base + comp_sz + 1);
    }
    int* np = next_pos_.data();

    init_root(root, v_base, np);
    for (int i = 1; i < comp_sz; ++i) {
      init_child(order[i], np);
    }

    comps_.push_back({root, v_base, false});
    if (comp_sz == n_) single_tree_ = true;
  }

  [[gnu::always_inline]] int lca_unchecked(int u, int v) const {
    unsigned int iu = sv_[u].inlabel;
    unsigned int iv = sv_[v].inlabel;
    if (iu == iv) return depth_[u] < depth_[v] ? u : v;
    unsigned int au = sv_[u].ascendant;
    unsigned int av = sv_[v].ascendant;
    int b = std::bit_width((iu ^ iv) | (iu & (0U - iu)) | (iv & (0U - iv))) - 1;
    int j = std::countr_zero((au & av) & (~0U << b));
    unsigned int iz = ((iu >> j) | 1U) << j;
    int xu = u;
    if (iu != iz) {
      int k = std::bit_width(au & ((1U << j) - 1U)) - 1;
      unsigned int w = ((iu >> k) | 1U) << k;
      xu = sv_parent_[w];
    }
    int xv = v;
    if (iv != iz) {
      int k = std::bit_width(av & ((1U << j) - 1U)) - 1;
      unsigned int w = ((iv >> k) | 1U) << k;
      xv = sv_parent_[w];
    }
    return depth_[xu] < depth_[xv] ? xu : xv;
  }

  [[gnu::always_inline]] bool is_ancestor_unchecked(int u, int v) const {
    return id_[u] <= id_[v] && id_[v] < out_[u];
  }

  [[gnu::always_inline]] int up_unchecked(int v, int k) const {
    int target_depth = depth_[v] - k;
    while (depth_[head_[v]] > target_depth) {
      v = parent_[head_[v]];
    }
    return vertex_[id_[v] - (depth_[v] - target_depth)];
  }

  int n_ = 0;
  bool single_tree_ = false;
  std::vector<std::pair<int, int>> edges_;
  std::vector<int> adj_head_;
  std::vector<int> adj_next_;
  std::vector<int> comp_id_;
  std::vector<int> id_;
  std::vector<int> out_;
  std::vector<int> head_;
  std::vector<int> parent_;
  std::vector<int> depth_;
  std::vector<SvLabel> sv_;
  std::vector<int> sv_parent_;
  std::vector<int> vertex_;
  std::vector<int> heavy_;
  std::vector<int> next_pos_;
  std::vector<Component> comps_;
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
  UnionFind uf_;
#endif
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_TREE_LOWEST_COMMON_ANCESTOR_HPP_
