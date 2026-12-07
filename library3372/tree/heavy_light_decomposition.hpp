// Repository: Library3372
// File: library3372/tree/heavy_light_decomposition.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/tree/heavy_light_decomposition.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_TREE_HEAVY_LIGHT_DECOMPOSITION_HPP_
#define LIBRARY3372_LIBRARY3372_TREE_HEAVY_LIGHT_DECOMPOSITION_HPP_

#include <algorithm>
#include <array>
#include <cassert>
#include <concepts>
#include <type_traits>
#include <utility>
#include <vector>

#include "library3372/internal/debug/debug.hpp"
#ifdef LIBRARY3372_INTERNAL_DEBUG
#include "library3372/data_structure/union_find.hpp"
#endif

namespace library3372 {

// Heavy-Light Decomposition via XOR-based leaf peeling and incremental BFS
// https://en.wikipedia.org/wiki/Heavy_path_decomposition
// https://cp-algorithms.com/graph/hld.html
class HeavyLightDecomposition {
 public:
  HeavyLightDecomposition() = default;

  explicit HeavyLightDecomposition(int n) : n_(n) {
    assert(n >= 0);
#ifdef LIBRARY3372_INTERNAL_DEBUG
    uf_ = UnionFind(n);
#endif
    if (n == 0) return;
    id_.assign(n, -1);
    out_.assign(n, 0);
    head_.assign(n, -1);
    parent_.assign(n, -1);
    vertex_.reserve(n);
    adj_head_.assign(n, -1);
    heavy_.assign(n, -1);
    next_pos_.resize(n);
  }

  int add_edge(int u, int v) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    assert(u != v);
    assert((int)edges_.size() < n_ - 1);
    assert(id_[u] == -1 && id_[v] == -1);
#ifdef LIBRARY3372_INTERNAL_DEBUG
    assert(uf_.unite(u, v).has_value());
#endif
    int id = (int)edges_.size();
    edges_.emplace_back(u, v);
    return id;
  }

  void build() { build_impl(-1); }

  void build(int root) {
    assert(0 <= root && root < n_);
    build_impl(root);
  }

  int id(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(id_[v] != -1);
    return id_[v];
  }

  int vertex(int i) const {
    assert(built_);
    assert(0 <= i && i < (int)vertex_.size());
    return vertex_[i];
  }

  int edge_id(int i) const {
    assert(built_);
    assert(0 <= i && i < (int)edges_.size());
    auto [u, v] = edges_[i];
    assert(id_[u] != -1 && id_[v] != -1);
    return std::max(id_[u], id_[v]);
  }

  int parent(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(id_[v] != -1);
    return parent_[v];
  }

  int head(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(id_[v] != -1);
    return head_[v];
  }

  int climb(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(id_[v] != -1);
    return parent_[head_[v]];
  }

  template <typename F>
    requires(std::invocable<F&, int, int> || std::invocable<F&, int, int, bool>)
  void path_vertex(int u, int v, F f) const {
    path_impl<false>(u, v, f);
  }

  template <typename F>
    requires(std::invocable<F&, int, int> || std::invocable<F&, int, int, bool>)
  void path_edge(int u, int v, F f) const {
    path_impl<true>(u, v, f);
  }

  std::pair<int, int> subtree(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(id_[v] != -1);
    return {id_[v], out_[v]};
  }

 private:
  template <typename F> static void emit(F& f, int l, int r, bool rev) {
    if constexpr (std::invocable<F&, int, int, bool>) {
      f(l, r, rev);
    } else {
      f(l, r);
    }
  }

  int assign_node(int u, int id, int h, const int* heavy, int* next_pos) {
    int sz = out_[u];
    int hv = heavy[u];
    id_[u] = id;
    head_[u] = h;
    vertex_[id] = u;
    next_pos[u] = id + 1 + (hv != -1 ? out_[hv] : 0);
    out_[u] = id + sz;
    return sz;
  }

  void assign_child(int u, int p, const int* heavy, int* next_pos) {
    if (u == heavy[p]) {
      assign_node(u, id_[p] + 1, head_[p], heavy, next_pos);
    } else {
      next_pos[p] += assign_node(u, next_pos[p], u, heavy, next_pos);
    }
  }

  void build_impl(int single_root) {
    if (n_ == 0) {
      built_ = true;
      return;
    }
    if (single_root != -1) assert(id_[single_root] == -1);
    if ((int)vertex_.size() == n_) return;

    if (!built_ && (single_root == -1 || (int)edges_.size() == n_ - 1)) {
      build_peel(single_root);
      return;
    }
    built_ = true;

    int m = (int)edges_.size();
    if (synced_edges_ < m) {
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

    std::vector<int> order;
    if (single_root != -1) {
      decompose_incremental(single_root, order);
    } else {
      while (scan_pos_ < n_ && (int)vertex_.size() < n_) {
        if (id_[scan_pos_] == -1) decompose_incremental(scan_pos_, order);
        ++scan_pos_;
      }
    }
  }

  void build_peel(int single_root) {
    out_.assign(n_, 1);

    std::vector<int> deg(n_, 0);
    std::vector<int> xor_adj(n_, 0);
    for (const auto& [u, v] : edges_) {
      ++deg[u];
      ++deg[v];
      xor_adj[u] ^= v;
      xor_adj[v] ^= u;
    }
    if (single_root != -1) deg[single_root] = -1;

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

    vertex_.resize(n_);
    int* hv_ptr = heavy_.data();
    int* np_ptr = deg.data();
    if (single_root != -1) {
      assign_node(single_root, 0, single_root, hv_ptr, np_ptr);
    } else {
      int timer = 0;
      for (int r = 0; r < n_; ++r) {
        if (parent_[r] == -1) {
          timer += assign_node(r, timer, r, hv_ptr, np_ptr);
        }
      }
    }
    for (int i = (int)order.size() - 1; i >= 0; --i) {
      int u = order[i];
      assign_child(u, parent_[u], hv_ptr, np_ptr);
    }
    built_ = true;
  }

  void decompose_incremental(int root, std::vector<int>& order) {
    order.clear();
    order.push_back(root);
    out_[root] = 1;
    parent_[root] = -1;
    for (int i = 0; i < (int)order.size(); ++i) {
      int u = order[i];
      int p = parent_[u];
      for (int e = adj_head_[u]; e != -1; e = adj_next_[e]) {
        int v = edges_[e >> 1].first ^ edges_[e >> 1].second ^ u;
        if (v == p) continue;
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

    int base = (int)vertex_.size();
    vertex_.resize(base + comp_sz);
    int* hv_ptr = heavy_.data();
    int* np_ptr = next_pos_.data();
    assign_node(root, base, root, hv_ptr, np_ptr);
    for (int i = 1; i < comp_sz; ++i) {
      int u = order[i];
      assign_child(u, parent_[u], hv_ptr, np_ptr);
    }
  }

  template <bool is_edge, typename F> void path_impl(int u, int v, F& f) const {
    assert(built_);
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    assert(id_[u] != -1 && id_[v] != -1);
    if constexpr (std::is_pointer_v<F>) assert(f != nullptr);

    std::array<std::pair<int, int>, 32> down;
    int down_cnt = 0;
    while (head_[u] != head_[v]) {
      if (id_[head_[u]] > id_[head_[v]]) {
        emit(f, id_[head_[u]], id_[u] + 1, true);
        u = parent_[head_[u]];
        assert(u != -1);
      } else {
        down[down_cnt++] = {id_[head_[v]], id_[v] + 1};
        v = parent_[head_[v]];
        assert(v != -1);
      }
    }

    if (id_[u] <= id_[v]) {
      int l = id_[u] + (is_edge ? 1 : 0);
      int r = id_[v] + 1;
      if (l < r) emit(f, l, r, false);
    } else {
      int l = id_[v] + (is_edge ? 1 : 0);
      int r = id_[u] + 1;
      if (l < r) emit(f, l, r, true);
    }

    for (int i = down_cnt - 1; i >= 0; --i) {
      emit(f, down[i].first, down[i].second, false);
    }
  }

  int n_ = 0;
  bool built_ = false;
  int synced_edges_ = 0;
  int scan_pos_ = 0;
  std::vector<std::pair<int, int>> edges_;
  std::vector<int> id_;
  std::vector<int> out_;
  std::vector<int> head_;
  std::vector<int> parent_;
  std::vector<int> vertex_;
  std::vector<int> adj_head_;
  std::vector<int> adj_next_;
  std::vector<int> heavy_;
  std::vector<int> next_pos_;
#ifdef LIBRARY3372_INTERNAL_DEBUG
  UnionFind uf_;
#endif
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_TREE_HEAVY_LIGHT_DECOMPOSITION_HPP_
