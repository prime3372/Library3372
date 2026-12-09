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

#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
#include "library3372/data_structure/union_find.hpp"
#endif

namespace library3372 {

// Heavy-Light Decomposition via XOR-based leaf peeling and incremental BFS
// https://en.wikipedia.org/wiki/Heavy_path_decomposition
// https://cp-algorithms.com/graph/hld.html
class HeavyLightDecomposition {
 public:
  HeavyLightDecomposition() = default;

  explicit HeavyLightDecomposition(int n)
      : n_(0 <= n && n <= (1 << 30) ? n : 0) {
    assert(0 <= n && n <= (1 << 30));
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
    uf_ = UnionFind(n);
#endif
    if (n == 0) return;
    nodes_.assign(n, {-1, 0, -1, -1});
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
    assert(nodes_[u].id == -1 && nodes_[v].id == -1);
    single_tree_ = false;
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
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

  [[gnu::always_inline]] int id(int v) const {
    assert(valid_vertex(v));
    return nodes_[v].id;
  }

  [[gnu::always_inline]] int vertex(int i) const {
    assert(valid_vertex_index(i));
    return vertex_[i];
  }

  [[gnu::always_inline]] int edge_id(int i) const {
    assert(valid_edge(i));
    auto [u, v] = edges_[i];
    int iu = nodes_[u].id;
    int iv = nodes_[v].id;
    return iu > iv ? iu : iv;
  }

  [[gnu::always_inline]] int parent(int v) const {
    assert(valid_vertex(v));
    return nodes_[v].parent;
  }

  [[gnu::always_inline]] int head(int v) const {
    assert(valid_vertex(v));
    return nodes_[v].head;
  }

  [[gnu::always_inline]] int climb(int v) const {
    assert(valid_vertex(v));
    return nodes_[nodes_[v].head].parent;
  }

  template <typename F>
    requires(std::invocable<F&, int, int> || std::invocable<F&, int, int, bool>)
  [[gnu::always_inline]] void path_vertex(int u, int v, F f) const {
    path_impl<false>(u, v, f);
  }

  template <typename F>
    requires(std::invocable<F&, int, int> || std::invocable<F&, int, int, bool>)
  [[gnu::always_inline]] void path_edge(int u, int v, F f) const {
    path_impl<true>(u, v, f);
  }

  [[gnu::always_inline]] std::pair<int, int> subtree(int v) const {
    assert(valid_vertex(v));
    return {nodes_[v].id, nodes_[v].out};
  }

 private:
  struct Node {
    int id;
    int out;
    int head;
    int parent;
  };

  [[gnu::noinline]] bool valid_vertex_slow(int v) const {
    return built_ && (unsigned int)v < (unsigned int)n_ && nodes_[v].id != -1;
  }

  [[gnu::noinline]] bool valid_vertex_index_slow(int i) const {
    return built_ && (unsigned int)i < (unsigned int)vertex_.size();
  }

  [[gnu::noinline]] bool valid_edge_slow(int i) const {
    if (!built_ || (unsigned int)i >= (unsigned int)edges_.size()) {
      return false;
    }
    auto [u, v] = edges_[i];
    return nodes_[u].id != -1 && nodes_[v].id != -1;
  }

  [[gnu::noinline]] bool valid_pair_slow(int u, int v) const {
    return built_ && (unsigned int)u < (unsigned int)n_ &&
           (unsigned int)v < (unsigned int)n_ && nodes_[u].id != -1 &&
           nodes_[v].id != -1;
  }

  [[gnu::always_inline]] bool valid_vertex(int v) const {
    if (single_tree_) return (unsigned int)v < (unsigned int)n_;
    return valid_vertex_slow(v);
  }

  [[gnu::always_inline]] bool valid_vertex_index(int i) const {
    if (single_tree_) return (unsigned int)i < (unsigned int)n_;
    return valid_vertex_index_slow(i);
  }

  [[gnu::always_inline]] bool valid_edge(int i) const {
    if (single_tree_) return (unsigned int)i < (unsigned int)edges_.size();
    return valid_edge_slow(i);
  }

  [[gnu::always_inline]] bool valid_pair(int u, int v) const {
    if (single_tree_) {
      return (unsigned int)u < (unsigned int)n_ &&
             (unsigned int)v < (unsigned int)n_;
    }
    return valid_pair_slow(u, v);
  }

  template <typename F>
  [[gnu::always_inline]] static void emit(F& f, int l, int r, bool rev) {
    if constexpr (std::invocable<F&, int, int, bool>) {
      f(l, r, rev);
    } else {
      f(l, r);
    }
  }

  int assign_node(int u, int id, int h, const int* heavy, int* next_pos) {
    int sz = nodes_[u].out;
    int hv = heavy[u];
    nodes_[u].id = id;
    nodes_[u].head = h;
    vertex_[id] = u;
    next_pos[u] = id + 1 + (hv != -1 ? nodes_[hv].out : 0);
    nodes_[u].out = id + sz;
    return sz;
  }

  void assign_child(int u, int p, const int* heavy, int* next_pos) {
    if (u == heavy[p]) {
      assign_node(u, nodes_[p].id + 1, nodes_[p].head, heavy, next_pos);
    } else {
      next_pos[p] += assign_node(u, next_pos[p], u, heavy, next_pos);
    }
  }

  void build_impl(int single_root) {
    if (n_ == 0) {
      built_ = true;
      return;
    }
    if (single_root != -1) assert(nodes_[single_root].id == -1);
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
        if (nodes_[scan_pos_].id == -1) {
          decompose_incremental(scan_pos_, order);
        }
        ++scan_pos_;
      }
    }
  }

  void build_peel(int single_root) {
    for (int i = 0; i < n_; ++i) {
      nodes_[i].out = 1;
    }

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
        nodes_[u].parent = p;
        order.push_back(u);
        int sz_u = nodes_[u].out;
        nodes_[p].out += sz_u;
        if (heavy_[p] == -1 || sz_u > nodes_[heavy_[p]].out) heavy_[p] = u;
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
        if (nodes_[r].parent == -1) {
          timer += assign_node(r, timer, r, hv_ptr, np_ptr);
        }
      }
    }
    for (int i = (int)order.size() - 1; i >= 0; --i) {
      int u = order[i];
      assign_child(u, nodes_[u].parent, hv_ptr, np_ptr);
    }
    built_ = true;
    if (single_root != -1 && (int)order.size() == n_ - 1) single_tree_ = true;
  }

  void decompose_incremental(int root, std::vector<int>& order) {
    order.clear();
    order.push_back(root);
    nodes_[root].out = 1;
    nodes_[root].parent = -1;
    for (int i = 0; i < (int)order.size(); ++i) {
      int u = order[i];
      int p = nodes_[u].parent;
      for (int e = adj_head_[u]; e != -1; e = adj_next_[e]) {
        int v = edges_[e >> 1].first ^ edges_[e >> 1].second ^ u;
        if (v == p) continue;
        nodes_[v].parent = u;
        nodes_[v].out = 1;
        order.push_back(v);
      }
    }

    int comp_sz = (int)order.size();
    for (int i = comp_sz - 1; i >= 1; --i) {
      int u = order[i];
      int p = nodes_[u].parent;
      nodes_[p].out += nodes_[u].out;
      if (heavy_[p] == -1 || nodes_[u].out > nodes_[heavy_[p]].out) {
        heavy_[p] = u;
      }
    }

    int base = (int)vertex_.size();
    vertex_.resize(base + comp_sz);
    int* hv_ptr = heavy_.data();
    int* np_ptr = next_pos_.data();
    assign_node(root, base, root, hv_ptr, np_ptr);
    for (int i = 1; i < comp_sz; ++i) {
      int u = order[i];
      assign_child(u, nodes_[u].parent, hv_ptr, np_ptr);
    }
    if (base == 0 && comp_sz == n_) single_tree_ = true;
  }

  template <bool is_edge, bool check_parent, typename F>
  [[gnu::always_inline]] void path_loop_impl(int u, int v, F& f) const {
    std::array<std::pair<int, int>, 32> down;
    int down_cnt = 0;
    while (nodes_[u].head != nodes_[v].head) {
      int hu = nodes_[u].head;
      int hv = nodes_[v].head;
      if (nodes_[hu].id > nodes_[hv].id) {
        emit(f, nodes_[hu].id, nodes_[u].id + 1, true);
        u = nodes_[hu].parent;
        if constexpr (check_parent) assert(u != -1);
      } else {
        down[down_cnt++] = {nodes_[hv].id, nodes_[v].id + 1};
        v = nodes_[hv].parent;
        if constexpr (check_parent) assert(v != -1);
      }
    }

    if (nodes_[u].id <= nodes_[v].id) {
      int l = nodes_[u].id + (is_edge ? 1 : 0);
      int r = nodes_[v].id + 1;
      if (l < r) emit(f, l, r, false);
    } else {
      int l = nodes_[v].id + (is_edge ? 1 : 0);
      int r = nodes_[u].id + 1;
      if (l < r) emit(f, l, r, true);
    }

    for (int i = down_cnt - 1; i >= 0; --i) {
      emit(f, down[i].first, down[i].second, false);
    }
  }

  template <bool is_edge, typename F>
  [[gnu::noinline]] void path_loop_slow(int u, int v, F& f) const {
    path_loop_impl<is_edge, true>(u, v, f);
  }

  template <bool is_edge, typename F>
  [[gnu::always_inline]] void path_impl(int u, int v, F& f) const {
    assert(valid_pair(u, v));
    if constexpr (std::is_pointer_v<F>) assert(f != nullptr);
    if (single_tree_) {
      path_loop_impl<is_edge, false>(u, v, f);
    } else {
      path_loop_slow<is_edge>(u, v, f);
    }
  }

  int n_ = 0;
  bool built_ = false;
  bool single_tree_ = false;
  int synced_edges_ = 0;
  int scan_pos_ = 0;
  std::vector<std::pair<int, int>> edges_;
  std::vector<Node> nodes_;
  std::vector<int> vertex_;
  std::vector<int> adj_head_;
  std::vector<int> adj_next_;
  std::vector<int> heavy_;
  std::vector<int> next_pos_;
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
  UnionFind uf_;
#endif
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_TREE_HEAVY_LIGHT_DECOMPOSITION_HPP_
