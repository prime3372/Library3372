// Repository: Library3372
// File: library3372/graph/dijkstra.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/graph/dijkstra.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_GRAPH_DIJKSTRA_HPP_
#define LIBRARY3372_LIBRARY3372_GRAPH_DIJKSTRA_HPP_

#include <bit>
#include <cassert>
#include <concepts>
#include <limits>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

#include "library3372/internal/data_structure/radix_heap.hpp"
#include "library3372/internal/type_traits/is_integer.hpp"
#include "library3372/internal/type_traits/to_unsigned.hpp"

namespace library3372 {

// Dijkstra's shortest path algorithm with 0-1 BFS, Dial's algorithm, and
// Radix Heap
// https://en.wikipedia.org/wiki/Dijkstra%27s_algorithm
// https://en.wikipedia.org/wiki/Dial%27s_algorithm
// https://en.wikipedia.org/wiki/Radix_heap
template <typename Cost, Cost inf>
  requires(internal::is_integer_v<Cost> && !std::same_as<Cost, bool> &&
           !std::is_const_v<Cost> && !std::is_volatile_v<Cost>)
class Dijkstra {
  static_assert(inf > 0);

 public:
  struct Path {
    Cost dist;
    std::vector<int> vertices;
    std::vector<int> edges;
  };

  Dijkstra() = default;

  explicit Dijkstra(int n) : n_(n) {
    assert(0 <= n && n < std::numeric_limits<int>::max());
    dist_.reserve(n);
    parent_.reserve(n);
  }

  int add_edge(int from, int to, Cost cost) {
    assert(0 <= from && from < n_);
    assert(0 <= to && to < n_);
    if constexpr (internal::is_signed_integer_v<Cost>) assert(cost >= 0);
    assert(cost < inf);
    assert(edges_.size() < (unsigned long long)std::numeric_limits<int>::max());
    int id = (int)edges_.size();
    edges_.push_back({from, to, cost});
    csr_built_ = false;
    solved_ = false;
    return id;
  }

  void build(int s) {
    assert(0 <= s && s < n_);
    build_impl(&s, 1);
  }

  void build(const std::vector<int>& sources) {
    assert(sources.size() <=
           (unsigned long long)std::numeric_limits<int>::max());
    for (int s : sources) {
      assert(0 <= s && s < n_);
    }
    build_impl(sources.data(), (int)sources.size());
  }

  Cost dist(int v) const {
    assert(0 <= v && v < n_);
    assert(solved_);
    return dist_[v];
  }

  std::optional<Path> path(int v) const {
    assert(0 <= v && v < n_);
    assert(solved_);
    if (dist_[v] == inf) return std::nullopt;
    int len = 1;
    for (int u = v; parent_[u].v != u; u = parent_[u].v) {
      ++len;
    }
    Path res;
    res.dist = dist_[v];
    res.vertices.resize(len);
    res.edges.resize(len - 1);
    int u = v;
    for (int i = len - 1; i > 0; --i) {
      res.vertices[i] = u;
      res.edges[i - 1] = parent_[u].edge;
      u = parent_[u].v;
    }
    res.vertices[0] = u;
    return res;
  }

  int prev(int v) const {
    assert(0 <= v && v < n_);
    assert(solved_);
    if (dist_[v] == inf) return -1;
    return parent_[v].v;
  }

 private:
  using U64 = unsigned long long;

  struct RawEdge {
    int from;
    int to;
    Cost cost;
  };

  struct Edge {
    Edge() {}
    explicit Edge(int t, int i, Cost c) : to(t), id(i), cost(c) {}

    int to;
    int id;
    Cost cost;
  };

  struct Parent {
    Parent() {}
    explicit Parent(int pv, int pe) : v(pv), edge(pe) {}

    int v;
    int edge;
  };

  struct HeapNode {
    HeapNode() {}
    explicit HeapNode(Cost d, int u) : dist(d), v(u) {}

    Cost dist;
    int v;
  };

  template <typename OnSource>
  static void init_sources(const int* sources, int num_sources, Cost* dist_ptr,
                           Parent* parent_ptr, OnSource on_source) {
    for (int i = 0; i < num_sources; ++i) {
      int s = sources[i];
      if (dist_ptr[s] != 0) {
        dist_ptr[s] = 0;
        parent_ptr[s] = Parent(s, -1);
        on_source(s);
      }
    }
  }

  template <typename OnRelax>
  static void relax_edges(int u, Cost d, const int* start, const Edge* elist,
                          Cost* dist_ptr, Parent* parent_ptr,
                          OnRelax on_relax) {
    if constexpr (sizeof(Cost) <= 8 &&
                  inf <= std::numeric_limits<Cost>::max() / 2) {
      for (int i = start[u], end = start[u + 1]; i < end; ++i) {
        const Edge& e = elist[i];
        Cost nd = (Cost)(d + e.cost);
        if (nd < dist_ptr[e.to]) {
          dist_ptr[e.to] = nd;
          parent_ptr[e.to] = Parent(u, e.id);
          on_relax(e, nd);
        }
      }
    } else {
      Cost rem_inf = (Cost)(inf - d);
      for (int i = start[u], end = start[u + 1]; i < end; ++i) {
        const Edge& e = elist[i];
        if (e.cost < rem_inf) {
          Cost nd = (Cost)(d + e.cost);
          if (nd < dist_ptr[e.to]) {
            dist_ptr[e.to] = nd;
            parent_ptr[e.to] = Parent(u, e.id);
            on_relax(e, nd);
          }
        }
      }
    }
  }

  void build_csr() {
    start_.assign(n_ + 1, 0);
    max_cost_ = 0;
    int m = (int)edges_.size();
    const RawEdge* raw = edges_.data();
    int* start = start_.data();
    for (int i = 0; i < m; ++i) {
      const RawEdge& e = raw[i];
      if (e.from == e.to) continue;
      ++start[e.from + 1];
      if (e.cost > max_cost_) max_cost_ = e.cost;
    }
    for (int i = 0; i < n_; ++i) {
      start[i + 1] += start[i];
    }
    elist_.resize(start[n_]);
    Edge* elist = elist_.data();
    for (int i = 0; i < m; ++i) {
      const RawEdge& e = raw[i];
      if (e.from == e.to) continue;
      elist[start[e.from]++] = Edge(e.to, i, e.cost);
    }
    for (int i = n_; i > 0; --i) {
      start[i] = start[i - 1];
    }
    start[0] = 0;
    csr_built_ = true;
  }

  void build_impl(const int* sources, int num_sources) {
    dist_.assign(n_, inf);
    if (num_sources == 0) {
      solved_ = true;
      return;
    }
    parent_.resize(n_);

    if (!csr_built_) build_csr();

    Cost* d = dist_.data();
    Parent* p = parent_.data();
    if (max_cost_ <= 1) {
      run_zero_one_bfs(sources, num_sources, d, p);
    } else if (should_use_dial()) {
      run_dial(sources, num_sources, d, p);
    } else if constexpr (sizeof(Cost) <= 8) {
      if (should_use_radix_heap()) {
        run_radix_heap(sources, num_sources, d, p);
      } else {
        run_heap(sources, num_sources, d, p);
      }
    } else {
      run_heap(sources, num_sources, d, p);
    }
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
    const int* start = start_.data();
    const Edge* elist = elist_.data();
    for (int u = 0; u < n_; ++u) {
      if (d[u] < inf) {
        for (int i = start[u], end = start[u + 1]; i < end; ++i) {
          assert(d[elist[i].to] < inf);
        }
      }
    }
#endif
    solved_ = true;
  }

  bool should_use_dial() const {
    if (max_cost_ > 256 || n_ <= 1) return false;
    U64 m = (U64)elist_.size();
    if (m < (U64)n_ * 2ULL) return false;
    U64 max_dist = (U64)(n_ - 1) * (U64)max_cost_;
    return max_dist <= m * 4 + (U64)n_ * 4;
  }

  bool should_use_radix_heap() const {
    if (n_ < 4096) return false;
    U64 m = (U64)elist_.size();
    return m * 2ULL >= (U64)n_ * 7ULL;
  }

  void run_zero_one_bfs(const int* sources, int num_sources, Cost* dist_ptr,
                        Parent* parent_ptr) const {
    const int* start = start_.data();
    const Edge* elist = elist_.data();
    std::vector<int> cur;
    std::vector<int> nxt;
    init_sources(sources, num_sources, dist_ptr, parent_ptr,
                 [&](int s) { cur.push_back(s); });

    Cost cur_d = 0;
    while (!cur.empty()) {
      for (int idx = 0; idx < (int)cur.size(); ++idx) {
        int u = cur[idx];
        if (dist_ptr[u] != cur_d) continue;
        relax_edges(u, cur_d, start, elist, dist_ptr, parent_ptr,
                    [&](const Edge& e, Cost) {
                      (e.cost == 0 ? cur : nxt).push_back(e.to);
                    });
      }
      cur.clear();
      std::swap(cur, nxt);
      ++cur_d;
    }
  }

  void run_dial(const int* sources, int num_sources, Cost* dist_ptr,
                Parent* parent_ptr) const {
    const int* start = start_.data();
    const Edge* elist = elist_.data();
    int bucket_count = (int)max_cost_ + 1;
    int words = (bucket_count + 63) >> 6;
    U64 mask[5] = {};
    std::vector<std::vector<int>> buckets(bucket_count);
    int active = 0;
    init_sources(sources, num_sources, dist_ptr, parent_ptr, [&](int s) {
      buckets[0].push_back(s);
      mask[0] |= 1ULL;
      ++active;
    });

    Cost cur_d = 0;
    int idx = 0;
    while (active > 0) {
      if (buckets[idx].empty()) {
        int w = idx >> 6;
        U64 hi = mask[w] >> (idx & 63);
        int nidx;
        if (hi != 0) {
          nidx = idx + std::countr_zero(hi);
        } else {
          int nw = w + 1;
          while (nw < words && mask[nw] == 0) ++nw;
          if (nw == words) {
            nw = 0;
            while (mask[nw] == 0) ++nw;
          }
          nidx = (nw << 6) + std::countr_zero(mask[nw]);
        }
        int step = nidx - idx;
        if (step < 0) step += bucket_count;
        cur_d = (Cost)(cur_d + step);
        idx = nidx;
      }
      int u = buckets[idx].back();
      buckets[idx].pop_back();
      if (buckets[idx].empty()) mask[idx >> 6] &= ~(1ULL << (idx & 63));
      --active;
      if (dist_ptr[u] != cur_d) continue;
      relax_edges(u, cur_d, start, elist, dist_ptr, parent_ptr,
                  [&](const Edge& e, Cost) {
                    int nidx = idx + (int)e.cost;
                    if (nidx >= bucket_count) nidx -= bucket_count;
                    buckets[nidx].push_back(e.to);
                    mask[nidx >> 6] |= 1ULL << (nidx & 63);
                    ++active;
                  });
    }
  }

  void run_radix_heap(const int* sources, int num_sources, Cost* dist_ptr,
                      Parent* parent_ptr) const {
    using UCost = internal::to_unsigned_t<Cost>;
    const int* start = start_.data();
    const Edge* elist = elist_.data();
    internal::RadixHeap<UCost, int> heap((long long)n_ * 2);
    init_sources(sources, num_sources, dist_ptr, parent_ptr,
                 [&](int s) { heap.push(0, s); });

    auto is_valid = [dist_ptr](UCost d, int v) {
      return d == (UCost)dist_ptr[v];
    };
    while (auto top = heap.pop(is_valid)) {
      Cost d = (Cost)top->key;
      int u = top->val;
      relax_edges(u, d, start, elist, dist_ptr, parent_ptr,
                  [&](const Edge& e, Cost nd) { heap.push((UCost)nd, e.to); });
    }
  }

  void run_heap(const int* sources, int num_sources, Cost* dist_ptr,
                Parent* parent_ptr) const {
    const int* start = start_.data();
    const Edge* elist = elist_.data();
    std::vector<HeapNode> heap;
    heap.reserve(n_);
    auto push = [&](Cost d, int v) {
      long long i = (long long)heap.size();
      heap.emplace_back();
      HeapNode* h = heap.data();
      while (i > 0) {
        long long p = (i - 1) >> 2;
        if (h[p].dist <= d) break;
        h[i] = h[p];
        i = p;
      }
      h[i] = HeapNode(d, v);
    };
    init_sources(sources, num_sources, dist_ptr, parent_ptr,
                 [&](int s) { push(0, s); });

    while (!heap.empty()) {
      HeapNode* h = heap.data();
      Cost d = h[0].dist;
      int u = h[0].v;
      HeapNode last = heap.back();
      heap.pop_back();
      long long sz = (long long)heap.size();
      if (sz > 0) {
        long long i = 0;
        while (true) {
          long long c = (i << 2) + 1;
          if (c + 3 < sz) {
            Cost d0 = h[c].dist;
            Cost d1 = h[c + 1].dist;
            Cost d2 = h[c + 2].dist;
            Cost d3 = h[c + 3].dist;
            long long c1 = (d1 < d0) ? c + 1 : c;
            Cost m1 = (d1 < d0) ? d1 : d0;
            long long c2 = (d3 < d2) ? c + 3 : c + 2;
            Cost m2 = (d3 < d2) ? d3 : d2;
            long long best = (m2 < m1) ? c2 : c1;
            h[i] = h[best];
            i = best;
          } else {
            if (c < sz) {
              long long best = c;
              for (long long k = c + 1; k < sz; ++k) {
                if (h[k].dist < h[best].dist) best = k;
              }
              h[i] = h[best];
              i = best;
            }
            break;
          }
        }
        while (i > 0) {
          long long p = (i - 1) >> 2;
          if (h[p].dist <= last.dist) break;
          h[i] = h[p];
          i = p;
        }
        h[i] = last;
      }
      if (d != dist_ptr[u]) continue;
      relax_edges(u, d, start, elist, dist_ptr, parent_ptr,
                  [&](const Edge& e, Cost nd) { push(nd, e.to); });
    }
  }

  int n_ = 0;
  bool csr_built_ = false;
  bool solved_ = false;
  Cost max_cost_ = 0;
  std::vector<RawEdge> edges_;
  std::vector<int> start_;
  std::vector<Edge> elist_;
  std::vector<Cost> dist_;
  std::vector<Parent> parent_;
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_GRAPH_DIJKSTRA_HPP_
