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
#include <functional>
#include <queue>
#include <type_traits>
#include <utility>
#include <vector>

#include "library3372/internal/type_traits/is_integer.hpp"

namespace library3372 {

// Dijkstra's shortest path algorithm with 0-1 BFS, Dial's algorithm, and
// Radix Heap
// https://en.wikipedia.org/wiki/Dijkstra%27s_algorithm
// https://en.wikipedia.org/wiki/Dial%27s_algorithm
// https://en.wikipedia.org/wiki/Radix_heap
template <bool is_directed, typename Cost, Cost inf>
  requires(internal::is_integer_v<Cost> && !std::same_as<Cost, bool> &&
           !std::is_const_v<Cost> && !std::is_volatile_v<Cost>)
class Dijkstra {
  static_assert(inf > 0);

 public:
  struct Result {
    std::vector<Cost> dist;
    std::vector<int> prev;
  };

  struct PathResult {
    Cost dist;
    std::vector<int> path;
  };

  Dijkstra() = default;

  explicit Dijkstra(int n) : n_(n) { assert(n >= 0); }

  void add_edge(int from, int to, Cost cost) {
    assert(0 <= from && from < n_);
    assert(0 <= to && to < n_);
    if constexpr (internal::is_signed_integer_v<Cost>) assert(cost >= 0);
    assert(cost < inf);
    edges_.push_back({from, to, cost});
    built_ = false;
  }

  Result solve(int s) {
    assert(0 <= s && s < n_);
    return solve_impl(&s, 1, -1);
  }

  Result solve(const std::vector<int>& sources) {
    for (int s : sources) {
      assert(0 <= s && s < n_);
    }
    return solve_impl(sources.data(), (int)sources.size(), -1);
  }

  PathResult shortest_path(int s, int t) {
    assert(0 <= s && s < n_);
    assert(0 <= t && t < n_);
    if (s == t) return {0, {s}};
    Result res = solve_impl(&s, 1, t);
    if (res.dist[t] == inf) return {inf, {}};
    return {res.dist[t], reconstruct_path(res.prev, t)};
  }

  PathResult shortest_path(const std::vector<int>& sources, int t) {
    assert(0 <= t && t < n_);
    bool hit_target = false;
    for (int s : sources) {
      assert(0 <= s && s < n_);
      if (s == t) hit_target = true;
    }
    if (sources.empty()) return {inf, {}};
    if (hit_target) return {0, {t}};
    Result res = solve_impl(sources.data(), (int)sources.size(), t);
    if (res.dist[t] == inf) return {inf, {}};
    return {res.dist[t], reconstruct_path(res.prev, t)};
  }

 private:
  static std::vector<int> reconstruct_path(const std::vector<int>& prev,
                                           int t) {
    int len = 0;
    for (int v = t; v != -1; v = prev[v]) {
      ++len;
    }
    std::vector<int> path(len);
    for (int v = t, i = len - 1; v != -1; v = prev[v], --i) {
      path[i] = v;
    }
    return path;
  }
  struct RawEdge {
    int from;
    int to;
    Cost cost;
  };

  struct Edge {
    int to;
    Cost cost;
  };

  struct HeapNode {
    Cost dist;
    int v;

    bool operator>(const HeapNode& rhs) const { return dist > rhs.dist; }
  };

  struct RadixNode {
    unsigned long long d;
    int v;
  };

  void build_csr() {
    start_.assign(n_ + 1, 0);
    max_cost_ = 0;
    for (const RawEdge& e : edges_) {
      if (e.from == e.to) continue;
      ++start_[e.from + 1];
      if constexpr (!is_directed) ++start_[e.to + 1];
      if (e.cost > max_cost_) max_cost_ = e.cost;
    }
    for (int i = 0; i < n_; ++i) {
      start_[i + 1] += start_[i];
    }
    elist_.resize(start_[n_]);
    std::vector<int> cur = start_;
    for (const RawEdge& e : edges_) {
      if (e.from == e.to) continue;
      elist_[cur[e.from]++] = {e.to, e.cost};
      if constexpr (!is_directed) {
        elist_[cur[e.to]++] = {e.from, e.cost};
      }
    }
    built_ = true;
  }

  Result solve_impl(const int* sources, int num_sources, int target) {
    std::vector<Cost> dist(n_, inf);
    std::vector<int> prev(n_, -1);
    if (num_sources == 0) return {std::move(dist), std::move(prev)};

    if (!built_) build_csr();

    if (max_cost_ <= 1) {
      run_zero_one_bfs(sources, num_sources, target, dist, prev);
    } else if (should_use_dial()) {
      run_dial(sources, num_sources, target, dist, prev);
    } else if (should_use_radix_heap()) {
      run_radix_heap(sources, num_sources, target, dist, prev);
    } else {
      run_heap(sources, num_sources, target, dist, prev);
    }
    return {std::move(dist), std::move(prev)};
  }

  bool should_use_dial() const {
    if (max_cost_ > 256 || n_ <= 1) return false;
    unsigned __int128 max_dist =
        (unsigned __int128)(n_ - 1) * (unsigned __int128)max_cost_;
    unsigned __int128 m = (unsigned __int128)elist_.size();
    return max_dist <= m * 4 + (unsigned __int128)n_ * 4;
  }

  bool should_use_radix_heap() const {
    if constexpr (sizeof(Cost) > 8) {
      return false;
    } else {
      if (n_ == 0) return false;
      unsigned long long m = (unsigned long long)elist_.size();
      return m >= (unsigned long long)n_ * 3ULL ||
             (unsigned long long)max_cost_ <= 65536ULL;
    }
  }

  void run_zero_one_bfs(const int* sources, int num_sources, int target,
                        std::vector<Cost>& dist, std::vector<int>& prev) const {
    const int* start = start_.data();
    const Edge* elist = elist_.data();
    Cost* dist_ptr = dist.data();
    int* prev_ptr = prev.data();

    std::vector<int> cur;
    std::vector<int> nxt;
    for (int i = 0; i < num_sources; ++i) {
      int s = sources[i];
      if (dist_ptr[s] != 0) {
        dist_ptr[s] = 0;
        cur.push_back(s);
      }
    }

    Cost cur_d = 0;
    while (!cur.empty()) {
      Cost rem_inf = (Cost)(inf - cur_d);
      for (int idx = 0; idx < (int)cur.size(); ++idx) {
        int u = cur[idx];
        if (dist_ptr[u] != cur_d) continue;
        if (u == target) return;
        for (int i = start[u], end = start[u + 1]; i < end; ++i) {
          const Edge& e = elist[i];
          if (e.cost < rem_inf) {
            Cost nd = (Cost)(cur_d + e.cost);
            if (nd < dist_ptr[e.to]) {
              dist_ptr[e.to] = nd;
              prev_ptr[e.to] = u;
              if (e.cost == 0) {
                cur.push_back(e.to);
              } else {
                nxt.push_back(e.to);
              }
            }
          }
        }
      }
      cur.clear();
      std::swap(cur, nxt);
      ++cur_d;
    }
  }

  void run_dial(const int* sources, int num_sources, int target,
                std::vector<Cost>& dist, std::vector<int>& prev) const {
    const int* start = start_.data();
    const Edge* elist = elist_.data();
    Cost* dist_ptr = dist.data();
    int* prev_ptr = prev.data();

    int bucket_count = (int)max_cost_ + 1;
    std::vector<std::vector<int>> buckets(bucket_count);
    int active = 0;
    for (int i = 0; i < num_sources; ++i) {
      int s = sources[i];
      if (dist_ptr[s] != 0) {
        dist_ptr[s] = 0;
        buckets[0].push_back(s);
        ++active;
      }
    }

    Cost cur_d = 0;
    int idx = 0;
    while (active > 0) {
      while (buckets[idx].empty()) {
        ++idx;
        if (idx == bucket_count) idx = 0;
        ++cur_d;
      }
      int u = buckets[idx].back();
      buckets[idx].pop_back();
      --active;
      if (dist_ptr[u] != cur_d) continue;
      if (u == target) return;
      Cost rem_inf = (Cost)(inf - cur_d);
      for (int i = start[u], end = start[u + 1]; i < end; ++i) {
        const Edge& e = elist[i];
        if (e.cost < rem_inf) {
          Cost nd = (Cost)(cur_d + e.cost);
          if (nd < dist_ptr[e.to]) {
            dist_ptr[e.to] = nd;
            prev_ptr[e.to] = u;
            int nidx = idx + (int)e.cost;
            if (nidx >= bucket_count) nidx -= bucket_count;
            buckets[nidx].push_back(e.to);
            ++active;
          }
        }
      }
    }
  }

  void run_radix_heap(const int* sources, int num_sources, int target,
                      std::vector<Cost>& dist, std::vector<int>& prev) const {
    const int* start = start_.data();
    const Edge* elist = elist_.data();
    Cost* dist_ptr = dist.data();
    int* prev_ptr = prev.data();

    std::vector<RadixNode> buckets[65];
    unsigned long long non_empty = 0;
    unsigned long long last = 0;
    long long pushes = 0;
    long long prune_threshold = (long long)n_ * 2;

    auto push = [&](unsigned long long d, int v) {
      ++pushes;
      int b = std::bit_width(d ^ last);
      buckets[b].push_back({d, v});
      if (b > 0) non_empty |= (1ULL << (b - 1));
    };

    for (int i = 0; i < num_sources; ++i) {
      int s = sources[i];
      if (dist_ptr[s] != 0) {
        dist_ptr[s] = 0;
        push(0, s);
      }
    }

    while (true) {
      if (buckets[0].empty()) {
        if (non_empty == 0) break;
        int b = std::countr_zero(non_empty) + 1;
        non_empty &= ~(1ULL << (b - 1));
        std::vector<RadixNode>& vec = buckets[b];
        if (pushes > prune_threshold) {
          int write = 0;
          unsigned long long mn = ~0ULL;
          for (int i = 0; i < (int)vec.size(); ++i) {
            RadixNode x = vec[i];
            if (x.d == (unsigned long long)dist_ptr[x.v]) {
              vec[write++] = x;
              if (x.d < mn) mn = x.d;
            }
          }
          vec.resize(write);
          if (write > 0) {
            last = mn;
            for (const RadixNode& x : vec) {
              int nb = std::bit_width(x.d ^ last);
              buckets[nb].push_back(x);
              if (nb > 0) non_empty |= (1ULL << (nb - 1));
            }
          }
        } else {
          unsigned long long mn = vec[0].d;
          for (int i = 1; i < (int)vec.size(); ++i) {
            if (vec[i].d < mn) mn = vec[i].d;
          }
          last = mn;
          for (const RadixNode& x : vec) {
            int nb = std::bit_width(x.d ^ last);
            buckets[nb].push_back(x);
            if (nb > 0) non_empty |= (1ULL << (nb - 1));
          }
        }
        vec.clear();
        continue;
      }

      RadixNode top = buckets[0].back();
      buckets[0].pop_back();
      Cost d = (Cost)top.d;
      int u = top.v;
      if (d != dist_ptr[u]) continue;
      if (u == target) return;
      Cost rem_inf = (Cost)(inf - d);
      for (int i = start[u], end = start[u + 1]; i < end; ++i) {
        const Edge& e = elist[i];
        if (e.cost < rem_inf) {
          Cost nd = (Cost)(d + e.cost);
          if (nd < dist_ptr[e.to]) {
            dist_ptr[e.to] = nd;
            prev_ptr[e.to] = u;
            push((unsigned long long)nd, e.to);
          }
        }
      }
    }
  }

  void run_heap(const int* sources, int num_sources, int target,
                std::vector<Cost>& dist, std::vector<int>& prev) const {
    const int* start = start_.data();
    const Edge* elist = elist_.data();
    Cost* dist_ptr = dist.data();
    int* prev_ptr = prev.data();

    std::vector<HeapNode> heap_buf;
    heap_buf.reserve(n_);
    std::priority_queue<HeapNode, std::vector<HeapNode>, std::greater<>> pq(
        std::greater<>{}, std::move(heap_buf));
    for (int i = 0; i < num_sources; ++i) {
      int s = sources[i];
      if (dist_ptr[s] != 0) {
        dist_ptr[s] = 0;
        pq.push({0, s});
      }
    }

    while (!pq.empty()) {
      auto [d, u] = pq.top();
      pq.pop();
      if (d != dist_ptr[u]) continue;
      if (u == target) return;
      Cost rem_inf = (Cost)(inf - d);
      for (int i = start[u], end = start[u + 1]; i < end; ++i) {
        const Edge& e = elist[i];
        if (e.cost < rem_inf) {
          Cost nd = (Cost)(d + e.cost);
          if (nd < dist_ptr[e.to]) {
            dist_ptr[e.to] = nd;
            prev_ptr[e.to] = u;
            pq.push({nd, e.to});
          }
        }
      }
    }
  }

  int n_ = 0;
  bool built_ = false;
  Cost max_cost_ = 0;
  std::vector<RawEdge> edges_;
  std::vector<int> start_;
  std::vector<Edge> elist_;
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_GRAPH_DIJKSTRA_HPP_
