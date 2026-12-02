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

namespace library3372 {

// Heavy-Light Decomposition via XOR-based leaf peeling
// https://en.wikipedia.org/wiki/Heavy_path_decomposition
// https://cp-algorithms.com/graph/hld.html
class HeavyLightDecomposition {
 public:
  HeavyLightDecomposition() = default;

  explicit HeavyLightDecomposition(int n) : n_(n) { assert(n >= 0); }

  int add_edge(int u, int v) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    assert(u != v);
    assert((int)edges_.size() < n_ - 1);
    int id = (int)edges_.size();
    edges_.emplace_back(u, v);
    built_ = false;
    return id;
  }

  void build() { build_impl(-1); }

  void build(int root) {
    assert(0 <= root && root < n_);
    build_impl(root);
  }

  int idx(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(idx_[v] != -1);
    return idx_[v];
  }

  int vertex(int i) const {
    assert(built_);
    assert(0 <= i && i < (int)vertex_.size());
    return vertex_[i];
  }

  int edge_idx(int i) const {
    assert(built_);
    assert(0 <= i && i < (int)edges_.size());
    auto [u, v] = edges_[i];
    assert(idx_[u] != -1 && idx_[v] != -1);
    return std::max(idx_[u], idx_[v]);
  }

  int parent(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(idx_[v] != -1);
    return parent_[v];
  }

  int head(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(idx_[v] != -1);
    return head_[v];
  }

  int head_parent(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(idx_[v] != -1);
    return parent_[head_[v]];
  }

  std::pair<int, int> subtree(int v) const {
    assert(built_);
    assert(0 <= v && v < n_);
    assert(idx_[v] != -1);
    return {idx_[v], out_[v]};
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

  int size() const { return n_; }

 private:
  template <typename F> static void emit(F& f, int l, int r, bool rev) {
    if constexpr (std::invocable<F&, int, int, bool>) {
      f(l, r, rev);
    } else {
      f(l, r);
    }
  }

  void build_impl(int single_root) {
    if (n_ == 0) {
      idx_.clear();
      out_.clear();
      head_.clear();
      parent_.clear();
      vertex_.clear();
      built_ = true;
      return;
    }

    idx_.assign(n_, -1);
    out_.assign(n_, 1);
    head_.assign(n_, -1);
    parent_.assign(n_, -1);

    std::vector<int> deg(n_, 0);
    std::vector<int> xor_adj(n_, 0);
    for (const auto& [u, v] : edges_) {
      ++deg[u];
      ++deg[v];
      xor_adj[u] ^= v;
      xor_adj[v] ^= u;
    }
    if (single_root != -1) deg[single_root] = -1;

    std::vector<int> heavy(n_, -1);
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
        if (heavy[p] == -1 || sz_u > out_[heavy[p]]) heavy[p] = u;
        xor_adj[p] ^= u;
        --deg[p];
        u = p;
      }
    }

    std::vector<int>& next_pos = deg;
    auto init_node = [&](int u, int id, int h) {
      int sz = out_[u];
      int hv = heavy[u];
      idx_[u] = id;
      head_[u] = h;
      vertex_[id] = u;
      next_pos[u] = id + 1 + (hv != -1 ? out_[hv] : 0);
      out_[u] = id + sz;
      return sz;
    };

    if (single_root != -1) {
      vertex_.resize(out_[single_root]);
      init_node(single_root, 0, single_root);
    } else {
      vertex_.resize(n_);
      int timer = 0;
      for (int r = 0; r < n_; ++r) {
        if (parent_[r] == -1) timer += init_node(r, timer, r);
      }
    }

    for (int i = (int)order.size() - 1; i >= 0; --i) {
      int u = order[i];
      int p = parent_[u];
      if (single_root != -1 && idx_[p] == -1) continue;
      if (u == heavy[p]) {
        init_node(u, idx_[p] + 1, head_[p]);
      } else {
        next_pos[p] += init_node(u, next_pos[p], u);
      }
    }
    built_ = true;
  }

  template <bool is_edge, typename F> void path_impl(int u, int v, F& f) const {
    assert(built_);
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    assert(idx_[u] != -1 && idx_[v] != -1);
    if constexpr (std::is_pointer_v<F>) assert(f != nullptr);

    std::array<std::pair<int, int>, 32> down;
    int down_cnt = 0;
    while (head_[u] != head_[v]) {
      if (idx_[head_[u]] > idx_[head_[v]]) {
        emit(f, idx_[head_[u]], idx_[u] + 1, true);
        u = parent_[head_[u]];
        assert(u != -1);
      } else {
        down[down_cnt++] = {idx_[head_[v]], idx_[v] + 1};
        v = parent_[head_[v]];
        assert(v != -1);
      }
    }

    if (idx_[u] <= idx_[v]) {
      int l = idx_[u] + (is_edge ? 1 : 0);
      int r = idx_[v] + 1;
      if (l < r) emit(f, l, r, false);
    } else {
      int l = idx_[v] + (is_edge ? 1 : 0);
      int r = idx_[u] + 1;
      if (l < r) emit(f, l, r, true);
    }

    for (int i = down_cnt - 1; i >= 0; --i) {
      emit(f, down[i].first, down[i].second, false);
    }
  }

  int n_ = 0;
  bool built_ = false;
  std::vector<std::pair<int, int>> edges_;
  std::vector<int> idx_;
  std::vector<int> out_;
  std::vector<int> head_;
  std::vector<int> parent_;
  std::vector<int> vertex_;
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_TREE_HEAVY_LIGHT_DECOMPOSITION_HPP_
