// Repository: Library3372
// File: library3372/graph/lexicographical_topological_sort.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/graph/lexicographical_topological_sort.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_GRAPH_LEXICOGRAPHICAL_TOPOLOGICAL_SORT_HPP_
#define LIBRARY3372_LIBRARY3372_GRAPH_LEXICOGRAPHICAL_TOPOLOGICAL_SORT_HPP_

#include <bit>
#include <cassert>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

namespace library3372 {

// Kahn's algorithm with a 64-ary bitset tree for lexicographical order
// https://en.wikipedia.org/wiki/Topological_sorting#Kahn's_algorithm
class LexicographicalTopologicalSort {
 public:
  LexicographicalTopologicalSort() = default;

  explicit LexicographicalTopologicalSort(int n) : n_(n) {
    assert(0 <= n && n < std::numeric_limits<int>::max());
  }

  void add_edge(int from, int to) {
    assert(0 <= from && from < n_);
    assert(0 <= to && to < n_);
    assert(edges_.size() < (unsigned long long)std::numeric_limits<int>::max());
    edges_.emplace_back(from, to);
  }

  std::optional<std::vector<int>> sort_min() const {
    return sort_with_bitset<false>();
  }

  std::optional<std::vector<int>> sort_max() const {
    return sort_with_bitset<true>();
  }

 private:
  using U64 = unsigned long long;

  template <bool maximize>
  std::optional<std::vector<int>> sort_with_bitset() const {
    if (n_ == 0) return std::vector<int>{};
    int m = (int)edges_.size();
    std::vector<int> start(n_ + 1, 0);
    std::vector<int> indeg(n_, 0);
    int* st = start.data();
    int* deg = indeg.data();
    const auto* raw = edges_.data();
    for (int i = 0; i < m; ++i) {
      int u = raw[i].first;
      int v = raw[i].second;
      if (u == v) return std::nullopt;
      ++st[u + 1];
      ++deg[v];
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

    int sz[6];
    int off[7];
    int depth = 0;
    int cur_n = n_;
    off[0] = 0;
    do {
      cur_n = ((cur_n - 1) >> 6) + 1;
      sz[depth] = cur_n;
      off[depth + 1] = off[depth] + cur_n;
      ++depth;
    } while (cur_n > 1);

    std::vector<U64> tree(off[depth], 0);
    U64* t = tree.data();

    int first_u = -1;
    int zero_cnt = 0;
    for (int i = 0; i < n_; ++i) {
      if (deg[i] == 0) {
        if (zero_cnt == 0) {
          first_u = i;
        } else if constexpr (maximize) {
          t[first_u >> 6] |= 1ULL << (first_u & 63);
          first_u = i;
        } else {
          t[i >> 6] |= 1ULL << (i & 63);
        }
        ++zero_cnt;
      }
    }
    if (zero_cnt == 0) return std::nullopt;

    if (zero_cnt > 1) {
      for (int d = 0; d + 1 < depth; ++d) {
        const U64* prev = t + off[d];
        U64* next = t + off[d + 1];
        int len = sz[d];
        for (int i = 0; i < len; ++i) {
          if (prev[i] != 0) next[i >> 6] |= 1ULL << (i & 63);
        }
      }
    }

    auto insert = [&](int y) {
      for (int d = 0; d < depth; ++d) {
        int pos = off[d] + (y >> 6);
        U64 prev = t[pos];
        t[pos] = prev | (1ULL << (y & 63));
        if (prev != 0) break;
        y >>= 6;
      }
    };

    auto pop = [&]() -> int {
      int idx = 0;
      for (int d = depth - 1; d >= 0; --d) {
        U64 w = t[off[d] + idx];
        int b = maximize ? (63 - std::countl_zero(w)) : std::countr_zero(w);
        idx = (idx << 6) | b;
      }
      int x = idx;
      for (int d = 0; d < depth; ++d) {
        int pos = off[d] + (x >> 6);
        t[pos] &= ~(1ULL << (x & 63));
        if (t[pos] != 0) break;
        x >>= 6;
      }
      return idx;
    };

    std::vector<int> order;
    order.reserve(n_);
    U64* root_ptr = t + off[depth - 1];

    int u = first_u;
    while (true) {
      order.push_back(u);
      if (*root_ptr == 0) {
        int next_u = -1;
        for (int i = st[u], end = st[u + 1]; i < end; ++i) {
          int v = el[i];
          if (--deg[v] == 0) {
            if (next_u == -1) {
              next_u = v;
            } else if (maximize ? (v > next_u) : (v < next_u)) {
              insert(next_u);
              next_u = v;
            } else {
              insert(v);
            }
          }
        }
        if (next_u == -1) break;
        u = next_u;
      } else {
        for (int i = st[u], end = st[u + 1]; i < end; ++i) {
          int v = el[i];
          if (--deg[v] == 0) insert(v);
        }
        u = pop();
      }
    }

    if ((int)order.size() != n_) return std::nullopt;
    return order;
  }

  int n_ = 0;
  std::vector<std::pair<int, int>> edges_;
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_GRAPH_LEXICOGRAPHICAL_TOPOLOGICAL_SORT_HPP_
