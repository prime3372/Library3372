// Repository: Library3372
// File: library3372/graph/kruskal.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/graph/kruskal.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_GRAPH_KRUSKAL_HPP_
#define LIBRARY3372_LIBRARY3372_GRAPH_KRUSKAL_HPP_

#include <algorithm>
#include <cassert>
#include <concepts>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

#include "library3372/data_structure/union_find.hpp"
#include "library3372/internal/algorithm/radix_sort.hpp"
#include "library3372/internal/type_traits/is_floating_point.hpp"
#include "library3372/internal/type_traits/is_integer.hpp"

namespace library3372 {

// Kruskal's algorithm with Filter-Kruskal and radix sort
// https://en.wikipedia.org/wiki/Kruskal%27s_algorithm
// https://algo2.iti.kit.edu/documents/filter_kruskal.pdf
template <typename Weight>
  requires((internal::is_integer_v<Weight> ||
            internal::is_floating_point_v<Weight>) &&
           !std::same_as<Weight, bool> && !std::is_const_v<Weight> &&
           !std::is_volatile_v<Weight>)
class Kruskal {
 public:
  struct BuildResult {
    Weight cost;
    std::vector<int> edge_ids;
  };

  Kruskal() = default;

  explicit Kruskal(int n) : n_(n) { assert(n >= 0); }

  int add_edge(int u, int v, Weight w) {
    assert(0 <= u && u < n_);
    assert(0 <= v && v < n_);
    if constexpr (internal::is_floating_point_v<Weight>) {
      assert(w == w && w - w == (Weight)0);
    }
    assert(edges_.size() < (unsigned long long)std::numeric_limits<int>::max());
    int id = (int)edges_.size();
    edges_.push_back({u, v, w});
    return id;
  }

  BuildResult build_min() const { return build_impl(false); }

  BuildResult build_max() const { return build_impl(true); }

 private:
  struct RawEdge {
    int u;
    int v;
    Weight weight;
  };

  struct SortEdge {
    Weight weight;
    int u;
    int v;
    int id;
  };

  BuildResult build_impl(bool maximize) const {
    if (n_ <= 1 || edges_.empty()) return {0, {}};

    std::vector<SortEdge> buf;
    buf.reserve(edges_.size());
    for (int i = 0; i < (int)edges_.size(); ++i) {
      const RawEdge& e = edges_[i];
      if (e.u != e.v) buf.push_back({e.weight, e.u, e.v, i});
    }

    UnionFind uf(n_);
    Weight cost = 0;
    std::vector<int> edge_ids;
    edge_ids.reserve(n_ - 1);

    auto cmp = [maximize](const SortEdge& a, const SortEdge& b) {
      return maximize ? a.weight > b.weight : a.weight < b.weight;
    };

    auto merge_range = [&](int l, int r) {
      for (int i = l; i < r; ++i) {
        const SortEdge& e = buf[i];
        if (uf.unite(e.u, e.v).has_value()) {
          if constexpr (internal::is_integer_v<Weight>) {
#ifndef NDEBUG
            Weight next_cost = 0;
            assert(!__builtin_add_overflow(cost, e.weight, &next_cost));
#endif
            cost = (Weight)(cost + e.weight);
          } else {
            cost += e.weight;
          }
          edge_ids.push_back(e.id);
          if (uf.count_groups() == 1) break;
        }
      }
    };

    auto sort_and_merge = [&](int l, int r) {
      if (r - l <= 0 || uf.count_groups() == 1) return;
      if (r - l > 1) {
        if constexpr (sizeof(Weight) <= 8 &&
                      !std::same_as<Weight, long double>) {
          internal::radix_sort(
              buf.data() + l, buf.data() + r,
              [](const SortEdge& e) { return e.weight; }, maximize);
        } else {
          std::sort(buf.begin() + l, buf.begin() + r, cmp);
        }
      }
      merge_range(l, r);
    };

    auto median3 = [&](Weight a, Weight b, Weight c) -> Weight {
      if (maximize) {
        if (a < b) std::swap(a, b);
        if (b < c) std::swap(b, c);
        if (a < b) std::swap(a, b);
      } else {
        if (b < a) std::swap(a, b);
        if (c < b) std::swap(b, c);
        if (b < a) std::swap(a, b);
      }
      return b;
    };

    auto filter_kruskal = [&](auto& self, int l, int r) -> void {
      if (uf.count_groups() == 1 || l >= r) return;
      int len = r - l;
      if ((long long)len <= (long long)n_ * 8 || len <= 1024) {
        sort_and_merge(l, r);
        return;
      }
      int step = len >> 3;
      Weight m1 = median3(buf[l].weight, buf[l + step].weight,
                          buf[l + 2 * step].weight);
      Weight m2 = median3(buf[l + 3 * step].weight, buf[l + 4 * step].weight,
                          buf[l + 5 * step].weight);
      Weight m3 = median3(buf[l + 6 * step].weight, buf[l + 7 * step].weight,
                          buf[r - 1].weight);
      Weight pivot = median3(m1, m2, m3);
      int split = (int)(std::partition(buf.begin() + l, buf.begin() + r,
                                       [maximize, pivot](const SortEdge& e) {
                                         return maximize ? e.weight > pivot
                                                         : e.weight < pivot;
                                       }) -
                        buf.begin());
      if (split == l) {
        int split2 = (int)(std::partition(buf.begin() + l, buf.begin() + r,
                                          [maximize, pivot](const SortEdge& e) {
                                            return maximize ? e.weight >= pivot
                                                            : e.weight <= pivot;
                                          }) -
                           buf.begin());
        merge_range(l, split2);
        if (uf.count_groups() == 1 || split2 == r) return;
        if (r - split2 > len - (len >> 3)) {
          sort_and_merge(split2, r);
          return;
        }
        split = split2;
      } else {
        if (split - l < (len >> 3) || r - split < (len >> 3)) {
          sort_and_merge(l, r);
          return;
        }
        self(self, l, split);
      }
      if (uf.count_groups() == 1) return;
      int w = split;
      for (int i = split; i < r; ++i) {
        if (!uf.same(buf[i].u, buf[i].v)) buf[w++] = buf[i];
      }
      self(self, split, w);
    };

    filter_kruskal(filter_kruskal, 0, (int)buf.size());
    return {cost, std::move(edge_ids)};
  }

  int n_ = 0;
  std::vector<RawEdge> edges_;
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_GRAPH_KRUSKAL_HPP_
