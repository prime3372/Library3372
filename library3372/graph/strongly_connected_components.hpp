// Repository: Library3372
// File: library3372/graph/strongly_connected_components.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/graph/strongly_connected_components.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_GRAPH_STRONGLY_CONNECTED_COMPONENTS_HPP_
#define LIBRARY3372_LIBRARY3372_GRAPH_STRONGLY_CONNECTED_COMPONENTS_HPP_

#include <algorithm>
#include <cassert>
#include <limits>
#include <utility>
#include <vector>

namespace library3372 {

// Tarjan's strongly connected components algorithm
// https://en.wikipedia.org/wiki/Tarjan%27s_strongly_connected_components_algorithm
class StronglyConnectedComponents {
 public:
  struct BuildResult {
    std::vector<int> ids;
    std::vector<std::vector<int>> groups;
  };

  StronglyConnectedComponents() : n_(0) {}

  explicit StronglyConnectedComponents(int n) : n_(n) {
    assert(0 <= n && n < std::numeric_limits<int>::max());
  }

  void add_edge(int from, int to) {
    assert(0 <= from && from < n_);
    assert(0 <= to && to < n_);
    assert(edges_.size() < (unsigned long long)std::numeric_limits<int>::max());
    edges_.emplace_back(from, to);
  }

  BuildResult build() const {
    auto [ids, k] = build_ids_with_count();
    std::vector<int> counts(k, 0);
    for (int id : ids) {
      ++counts[id];
    }
    std::vector<std::vector<int>> groups(k);
    for (int i = 0; i < k; ++i) {
      groups[i].reserve(counts[i]);
    }
    for (int i = 0; i < n_; ++i) {
      groups[ids[i]].push_back(i);
    }
    return {std::move(ids), std::move(groups)};
  }

  std::vector<int> build_ids() const { return build_ids_with_count().first; }

  std::vector<std::vector<int>> build_groups() const { return build().groups; }

 private:
  std::pair<std::vector<int>, int> build_ids_with_count() const {
    if (n_ == 0) return {{}, 0};

    std::vector<int> ids(n_);
    int m = (int)edges_.size();
    std::vector<int> start(n_ + 1, 0);
    for (const auto& e : edges_) {
      ++start[e.first + 1];
    }
    for (int i = 0; i < n_; ++i) {
      start[i + 1] += start[i];
    }

    std::vector<int> elist(m);
    std::vector<int> counter = start;
    for (const auto& e : edges_) {
      elist[counter[e.first]++] = e.second;
    }

    int now_ord = 0;
    int group_num = 0;
    std::vector<int> ord(n_, -1);
    std::vector<int> low(n_);
    std::vector<int> visited;
    visited.reserve(n_);

    auto dfs = [&](auto& self, int v) -> void {
      low[v] = ord[v] = now_ord++;
      visited.push_back(v);
      for (int i = start[v]; i < start[v + 1]; ++i) {
        int to = elist[i];
        if (ord[to] == -1) {
          self(self, to);
          low[v] = std::min(low[v], low[to]);
        } else {
          low[v] = std::min(low[v], ord[to]);
        }
      }
      if (low[v] == ord[v]) {
        while (true) {
          int u = visited.back();
          visited.pop_back();
          ord[u] = n_;
          ids[u] = group_num;
          if (u == v) break;
        }
        ++group_num;
      }
    };

    for (int i = 0; i < n_; ++i) {
      if (ord[i] == -1) dfs(dfs, i);
    }

    for (int& id : ids) {
      id = group_num - 1 - id;
    }
    return {std::move(ids), group_num};
  }

  int n_;
  std::vector<std::pair<int, int>> edges_;
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_GRAPH_STRONGLY_CONNECTED_COMPONENTS_HPP_
