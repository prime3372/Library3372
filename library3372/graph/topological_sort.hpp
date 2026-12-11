// Repository: Library3372
// File: library3372/graph/topological_sort.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/graph/topological_sort.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_GRAPH_TOPOLOGICAL_SORT_HPP_
#define LIBRARY3372_LIBRARY3372_GRAPH_TOPOLOGICAL_SORT_HPP_

#include <cassert>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

namespace library3372 {

// Depth-first search topological sorting
// https://en.wikipedia.org/wiki/Topological_sorting#Depth-first_search
class TopologicalSort {
 public:
  TopologicalSort() = default;

  explicit TopologicalSort(int n) : n_(n) {
    assert(0 <= n && n < std::numeric_limits<int>::max());
  }

  void add_edge(int from, int to) {
    assert(0 <= from && from < n_);
    assert(0 <= to && to < n_);
    assert(edges_.size() < (unsigned long long)std::numeric_limits<int>::max());
    edges_.emplace_back(from, to);
  }

  std::optional<std::vector<int>> sort() const {
    if (n_ == 0) return std::vector<int>{};
    int m = (int)edges_.size();
    std::vector<int> start(n_ + 1, 0);
    int* st = start.data();
    const auto* raw = edges_.data();
    for (int i = 0; i < m; ++i) {
      int u = raw[i].first;
      int v = raw[i].second;
      if (u == v) return std::nullopt;
      ++st[u + 1];
    }
    for (int i = 0; i < n_; ++i) {
      st[i + 1] += st[i];
    }
    std::vector<int> elist(m);
    int* el = elist.data();
    for (int i = 0; i < m; ++i) {
      el[st[raw[i].first]++] = raw[i].second;
    }
    for (int i = n_; i > 0; --i) {
      st[i] = st[i - 1];
    }
    st[0] = 0;

    std::vector<signed char> state(n_, 0);
    signed char* vis = state.data();
    std::vector<int> order(n_);
    int* ord = order.data();
    int pos = n_;
    std::vector<Frame> stk;
    stk.reserve(n_);

    for (int root = 0; root < n_; ++root) {
      if (vis[root] != 0) continue;
      vis[root] = 1;
      stk.push_back({root, st[root], st[root + 1]});
      while (!stk.empty()) {
        Frame& f = stk.back();
        int c = f.idx;
        int end = f.end;
        bool pushed = false;
        while (c < end) {
          int v = el[c++];
          signed char sv = vis[v];
          if (sv == 0) {
            vis[v] = 1;
            f.idx = c;
            stk.push_back({v, st[v], st[v + 1]});
            pushed = true;
            break;
          }
          if (sv == 1) return std::nullopt;
        }
        if (!pushed) {
          vis[f.u] = 2;
          ord[--pos] = f.u;
          stk.pop_back();
        }
      }
    }
    return order;
  }

 private:
  struct Frame {
    int u;
    int idx;
    int end;
  };

  int n_ = 0;
  std::vector<std::pair<int, int>> edges_;
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_GRAPH_TOPOLOGICAL_SORT_HPP_
