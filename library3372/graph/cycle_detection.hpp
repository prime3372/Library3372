// Repository: Library3372
// File: library3372/graph/cycle_detection.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/graph/cycle_detection.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_GRAPH_CYCLE_DETECTION_HPP_
#define LIBRARY3372_LIBRARY3372_GRAPH_CYCLE_DETECTION_HPP_

#include <algorithm>
#include <cassert>
#include <optional>
#include <utility>
#include <vector>

namespace library3372 {

// Cycle detection via depth-first search
// https://en.wikipedia.org/wiki/Cycle_(graph_theory)#Cycle_detection
template <bool is_directed> class CycleDetection {
 public:
  struct Cycle {
    int len;
    std::vector<int> vertices;
    std::vector<int> edges;
  };

  CycleDetection() : n_(0) {}

  explicit CycleDetection(int n) : n_(n) { assert(n >= 0); }

  int add_edge(int u, int v) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    int id = (int)edges_.size();
    edges_.emplace_back(u, v);
    return id;
  }

  std::optional<Cycle> find() const {
    if (n_ == 0 || edges_.empty()) return std::nullopt;

    int m = (int)edges_.size();
    std::vector<int> start(n_ + 1, 0);
    for (int i = 0; i < m; ++i) {
      auto [u, v] = edges_[i];
      if (u == v) return Cycle{1, {u}, {i}};
      ++start[u + 1];
      if constexpr (!is_directed) ++start[v + 1];
    }
    for (int i = 0; i < n_; ++i) {
      start[i + 1] += start[i];
    }

    struct AdjEdge {
      int to;
      int id;
    };
    std::vector<AdjEdge> elist(is_directed ? m : 2 * m);
    std::vector<int> cur = start;
    for (int i = 0; i < m; ++i) {
      auto [u, v] = edges_[i];
      elist[cur[u]++] = {v, i};
      if constexpr (!is_directed) elist[cur[v]++] = {u, i};
    }

    std::copy(start.begin(), start.begin() + n_, cur.begin());
    std::vector<signed char> state(n_, 0);
    std::vector<int> parent_v(n_, -1);
    std::vector<int> parent_e(n_, -1);
    std::vector<int> stk;

    for (int root = 0; root < n_; ++root) {
      if (state[root] != 0) continue;
      state[root] = 1;
      stk.push_back(root);
      while (!stk.empty()) {
        int u = stk.back();
        if (cur[u] < start[u + 1]) {
          AdjEdge e = elist[cur[u]++];
          if constexpr (!is_directed) {
            if (e.id == parent_e[u]) continue;
          }
          int v = e.to;
          if (state[v] == 0) {
            state[v] = 1;
            parent_v[v] = u;
            parent_e[v] = e.id;
            stk.push_back(v);
          } else if (state[v] == 1) {
            std::vector<int> vertices;
            std::vector<int> edges;
            vertices.push_back(u);
            edges.push_back(e.id);
            int x = u;
            while (x != v) {
              edges.push_back(parent_e[x]);
              x = parent_v[x];
              vertices.push_back(x);
            }
            std::reverse(vertices.begin(), vertices.end());
            std::reverse(edges.begin(), edges.end());
            return Cycle{(int)edges.size(), std::move(vertices),
                         std::move(edges)};
          }
        } else {
          state[u] = 2;
          stk.pop_back();
        }
      }
    }
    return std::nullopt;
  }

 private:
  int n_;
  std::vector<std::pair<int, int>> edges_;
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_GRAPH_CYCLE_DETECTION_HPP_
