// Repository: Library3372
// File: library3372/graph/cycle_detection.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/graph/cycle_detection.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_GRAPH_CYCLE_DETECTION_HPP_
#define LIBRARY3372_LIBRARY3372_GRAPH_CYCLE_DETECTION_HPP_

#include <cassert>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

#include "library3372/data_structure/union_find.hpp"

namespace library3372 {

// Cycle detection via depth-first search and disjoint-set union
// https://en.wikipedia.org/wiki/Cycle_(graph_theory)#Cycle_detection
template <bool is_directed> class CycleDetection {
 public:
  struct Cycle {
    int len;
    std::vector<int> vertices;
    std::vector<int> edges;
  };

  CycleDetection() : n_(0) {}

  explicit CycleDetection(int n) : n_(n) {
    if constexpr (is_directed) {
      assert(0 <= n && n < std::numeric_limits<int>::max());
    } else {
      assert(0 <= n && n <= (1 << 30));
    }
  }

  int add_edge(int u, int v) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    assert(edges_.size() < (unsigned long long)std::numeric_limits<int>::max());
    int id = (int)edges_.size();
    edges_.emplace_back(u, v);
    return id;
  }

  std::optional<Cycle> detect() const {
    if (n_ == 0 || edges_.empty()) return std::nullopt;
    if constexpr (is_directed) {
      return detect_directed();
    } else {
      return detect_undirected();
    }
  }

 private:
  struct AdjEdge {
    int to;
    int id;
  };

  struct Frame {
    int u;
    int cur;
    int end;
    int in_edge;
  };

  int build_csr(int edge_count, std::vector<int>& start,
                std::vector<AdjEdge>& elist) const {
    start.assign(n_ + 1, 0);
    for (int i = 0; i < edge_count; ++i) {
      auto [u, v] = edges_[i];
      if constexpr (is_directed) {
        if (u == v) return i;
      }
      ++start[u + 1];
      if constexpr (!is_directed) ++start[v + 1];
    }
    for (int i = 0; i < n_; ++i) {
      start[i + 1] += start[i];
    }
    elist.resize(is_directed ? edge_count : 2 * edge_count);
    std::vector<int> cur = start;
    for (int i = 0; i < edge_count; ++i) {
      auto [u, v] = edges_[i];
      elist[cur[u]++] = {v, i};
      if constexpr (!is_directed) elist[cur[v]++] = {u, i};
    }
    return -1;
  }

  std::optional<Cycle> detect_directed() const {
    std::vector<int> start;
    std::vector<AdjEdge> elist;
    int self_loop = build_csr((int)edges_.size(), start, elist);
    if (self_loop != -1) {
      return Cycle{1, {edges_[self_loop].first}, {self_loop}};
    }

    std::vector<signed char> state(n_, 0);
    std::vector<Frame> stk;
    for (int root = 0; root < n_; ++root) {
      if (state[root] != 0) continue;
      state[root] = 1;
      stk.push_back({root, start[root], start[root + 1], -1});
      while (!stk.empty()) {
        Frame& f = stk.back();
        int u = f.u;
        int c = f.cur;
        int end = f.end;
        bool pushed = false;
        while (c < end) {
          AdjEdge e = elist[c++];
          int v = e.to;
          if (state[v] == 0) {
            state[v] = 1;
            f.cur = c;
            stk.push_back({v, start[v], start[v + 1], e.id});
            pushed = true;
            break;
          }
          if (state[v] == 1) {
            int start_idx = (int)stk.size() - 1;
            while (stk[start_idx].u != v) --start_idx;
            int k = (int)stk.size() - start_idx;
            std::vector<int> vertices;
            std::vector<int> edges;
            vertices.reserve(k);
            edges.reserve(k);
            vertices.push_back(stk[start_idx].u);
            for (int i = start_idx + 1; i < (int)stk.size(); ++i) {
              vertices.push_back(stk[i].u);
              edges.push_back(stk[i].in_edge);
            }
            edges.push_back(e.id);
            return Cycle{k, std::move(vertices), std::move(edges)};
          }
        }
        if (!pushed) {
          state[u] = 2;
          stk.pop_back();
        }
      }
    }
    return std::nullopt;
  }

  std::optional<Cycle> detect_undirected() const {
    int m = (int)edges_.size();
    UnionFind uf(n_);
    int close_id = -1;
    for (int i = 0; i < m; ++i) {
      auto [u, v] = edges_[i];
      if (u == v) return Cycle{1, {u}, {i}};
      if (!uf.unite(u, v)) {
        close_id = i;
        break;
      }
    }
    if (close_id == -1) return std::nullopt;

    std::vector<int> start;
    std::vector<AdjEdge> elist;
    build_csr(close_id, start, elist);

    auto [src, dst] = edges_[close_id];
    std::vector<signed char> vis(n_, 0);
    std::vector<Frame> stk;
    vis[dst] = 1;
    stk.push_back({dst, start[dst], start[dst + 1], -1});
    while (!stk.empty()) {
      Frame& f = stk.back();
      int c = f.cur;
      int end = f.end;
      int in_e = f.in_edge;
      bool pushed = false;
      while (c < end) {
        AdjEdge e = elist[c++];
        if (e.id == in_e) continue;
        int v = e.to;
        if (v == src) {
          int k = (int)stk.size() + 1;
          std::vector<int> vertices;
          std::vector<int> edges;
          vertices.reserve(k);
          edges.reserve(k);
          vertices.push_back(stk[0].u);
          for (int i = 1; i < (int)stk.size(); ++i) {
            vertices.push_back(stk[i].u);
            edges.push_back(stk[i].in_edge);
          }
          vertices.push_back(src);
          edges.push_back(e.id);
          edges.push_back(close_id);
          return Cycle{k, std::move(vertices), std::move(edges)};
        }
        if (vis[v] == 0) {
          vis[v] = 1;
          f.cur = c;
          stk.push_back({v, start[v], start[v + 1], e.id});
          pushed = true;
          break;
        }
      }
      if (!pushed) stk.pop_back();
    }
    return std::nullopt;
  }

  int n_;
  std::vector<std::pair<int, int>> edges_;
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_GRAPH_CYCLE_DETECTION_HPP_
