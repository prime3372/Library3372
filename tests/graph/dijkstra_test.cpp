// Repository: Library3372
// File: tests/graph/dijkstra_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/graph/dijkstra_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/graph/dijkstra.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <string>
#include <type_traits>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

using library3372::Dijkstra;

template <bool is_directed, typename Cost, Cost inf>
concept can_instantiate_dijkstra =
    requires { typename Dijkstra<is_directed, Cost, inf>; };

static_assert(can_instantiate_dijkstra<true, signed char, 100>);
static_assert(can_instantiate_dijkstra<false, unsigned char, 200>);
static_assert(can_instantiate_dijkstra<true, short, 30000>);
static_assert(can_instantiate_dijkstra<false, unsigned short, 60000>);
static_assert(can_instantiate_dijkstra<true, int, 1000000000>);
static_assert(can_instantiate_dijkstra<false, unsigned int, 4000000000U>);
static_assert(can_instantiate_dijkstra<true, long long, 1000000000000000000LL>);
static_assert(can_instantiate_dijkstra<false, unsigned long long,
                                       10000000000000000000ULL>);
static_assert(can_instantiate_dijkstra<true, __int128, (__int128)1 << 100>);
static_assert(can_instantiate_dijkstra<false, unsigned __int128,
                                       (unsigned __int128)1 << 120>);

static_assert(!can_instantiate_dijkstra<true, bool, true>);
static_assert(!can_instantiate_dijkstra<true, const int, 100>);
static_assert(!can_instantiate_dijkstra<true, volatile int, 100>);

template <typename Cost> struct TestEdge {
  int from;
  int to;
  Cost cost;
};

template <bool is_directed, typename Cost, Cost inf>
std::vector<Cost> naive_dijkstra(int n,
                                 const std::vector<TestEdge<Cost>>& edges,
                                 const std::vector<int>& sources) {
  std::vector<std::vector<std::pair<int, Cost>>> adj(n);
  for (const auto& e : edges) {
    adj[e.from].emplace_back(e.to, e.cost);
    if constexpr (!is_directed) {
      adj[e.to].emplace_back(e.from, e.cost);
    }
  }
  std::vector<Cost> dist(n, inf);
  std::vector<char> used(n, 0);
  for (int s : sources) {
    dist[s] = 0;
  }
  for (int iter = 0; iter < n; ++iter) {
    int u = -1;
    for (int v = 0; v < n; ++v) {
      if (used[v] == 0 && dist[v] < inf && (u == -1 || dist[v] < dist[u])) {
        u = v;
      }
    }
    if (u == -1) break;
    used[u] = 1;
    for (const auto& [to, cost] : adj[u]) {
      if (cost < inf - dist[u]) {
        Cost nd = (Cost)(dist[u] + cost);
        if (nd < dist[to]) dist[to] = nd;
      }
    }
  }
  return dist;
}

template <bool is_directed, typename Cost, Cost inf>
Cost min_edge_cost(const std::vector<TestEdge<Cost>>& edges, int u, int v) {
  Cost best = inf;
  for (const auto& e : edges) {
    if (e.from == u && e.to == v && e.cost < best) best = e.cost;
    if constexpr (!is_directed) {
      if (e.to == u && e.from == v && e.cost < best) best = e.cost;
    }
  }
  return best;
}

template <bool is_directed, typename Cost, Cost inf>
void verify_path(const std::vector<TestEdge<Cost>>& edges,
                 const std::vector<int>& sources, int t, Cost expected_dist,
                 const std::vector<int>& path) {
  if (expected_dist == inf) {
    assert(path.empty());
    return;
  }
  assert(!path.empty());
  assert(path.back() == t);
  std::unordered_set<int> src_set(sources.begin(), sources.end());
  assert(src_set.contains(path.front()));
  Cost total = 0;
  for (int i = 0; i + 1 < (int)path.size(); ++i) {
    Cost w = min_edge_cost<is_directed, Cost, inf>(edges, path[i], path[i + 1]);
    assert(w < inf);
    assert(w < inf - total);
    total = (Cost)(total + w);
  }
  assert(total == expected_dist);
}

template <bool is_directed, typename Cost, Cost inf>
void verify_all(int n, const std::vector<TestEdge<Cost>>& edges,
                Dijkstra<is_directed, Cost, inf>& g,
                const std::vector<int>& sources) {
  std::vector<Cost> expected =
      naive_dijkstra<is_directed, Cost, inf>(n, edges, sources);
  auto res = g.solve(sources);
  assert((int)res.dist.size() == n);
  assert((int)res.prev.size() == n);
  assert(res.dist == expected);

  std::unordered_set<int> src_set(sources.begin(), sources.end());
  for (int v = 0; v < n; ++v) {
    if (expected[v] == inf) {
      assert(res.prev[v] == -1);
    } else if (src_set.contains(v)) {
      assert(res.prev[v] == -1);
    } else {
      int p = res.prev[v];
      assert(0 <= p && p < n);
      Cost w = min_edge_cost<is_directed, Cost, inf>(edges, p, v);
      assert(w < inf);
      assert(expected[p] < inf);
      assert((Cost)(expected[p] + w) == expected[v]);
    }
    if (expected[v] != inf) {
      std::vector<int> p;
      for (int u = v; u != -1; u = res.prev[u]) {
        p.push_back(u);
      }
      std::reverse(p.begin(), p.end());
      verify_path<is_directed, Cost, inf>(edges, sources, v, expected[v], p);
    }
  }

  if (sources.size() == 1) {
    auto res1 = g.solve(sources[0]);
    assert(res1.dist == res.dist);
    assert(res1.prev == res.prev);
  }

  for (int t = 0; t < n; ++t) {
    auto pr = g.shortest_path(sources, t);
    assert(pr.dist == expected[t]);
    verify_path<is_directed, Cost, inf>(edges, sources, t, expected[t],
                                        pr.path);
    if (sources.size() == 1) {
      auto pr1 = g.shortest_path(sources[0], t);
      assert(pr1.dist == expected[t]);
      verify_path<is_directed, Cost, inf>(edges, sources, t, expected[t],
                                          pr1.path);
    }
  }
}

void test_empty_and_single() {
  constexpr long long kInf = 1000000000000000000LL;
  Dijkstra<true, long long, kInf> g_def;
  auto r_def = g_def.solve(std::vector<int>{});
  assert(r_def.dist.empty());
  assert(r_def.prev.empty());

  Dijkstra<false, long long, kInf> g0(0);
  auto r0 = g0.solve(std::vector<int>{});
  assert(r0.dist.empty());
  assert(r0.prev.empty());

  Dijkstra<true, long long, kInf> g1(1);
  verify_all<true, long long, kInf>(1, {}, g1, {});
  verify_all<true, long long, kInf>(1, {}, g1, {0});
  g1.add_edge(0, 0, 5);
  verify_all<true, long long, kInf>(1, {{0, 0, 5}}, g1, {0});
}

void test_edge_cases_and_overflow_guard() {
  // inf == 1: only cost-0 edges allowed.
  Dijkstra<true, signed char, 1> g_inf1(3);
  g_inf1.add_edge(0, 1, 0);
  verify_all<true, signed char, 1>(3, {{0, 1, 0}}, g_inf1, {0});

  // Maximum representable inf without addition overflow.
  constexpr long long kMaxLL = std::numeric_limits<long long>::max();
  Dijkstra<true, long long, kMaxLL> g_max(4);
  std::vector<TestEdge<long long>> edges = {
      {0, 1, 10},
      {1, 2, kMaxLL - 10},  // 10 + (kMaxLL - 10) == kMaxLL (must not relax!)
      {0, 2, 20},
      {2, 3, kMaxLL - 21},  // 20 + (kMaxLL - 21) == kMaxLL - 1 < kMaxLL
  };
  for (const auto& e : edges) {
    g_max.add_edge(e.from, e.to, e.cost);
  }
  verify_all<true, long long, kMaxLL>(4, edges, g_max, {0});

  // Parallel edges, self-loops, zero-weight cycle, duplicate sources.
  constexpr int kInf = 1000000000;
  Dijkstra<false, int, kInf> g_par(5);
  std::vector<TestEdge<int>> p_edges = {
      {0, 0, 0}, {0, 0, 100}, {0, 1, 10}, {0, 1, 3},
      {1, 2, 0}, {2, 1, 0},   {2, 3, 4},  {0, 3, 12},
  };
  for (const auto& e : p_edges) {
    g_par.add_edge(e.from, e.to, e.cost);
  }
  verify_all<false, int, kInf>(5, p_edges, g_par, {0, 0});
  verify_all<false, int, kInf>(5, p_edges, g_par, {3, 4, 3});
}

void test_incremental_and_copy_move() {
  constexpr int kInf = 1000000000;
  Dijkstra<true, int, kInf> g(4);
  std::vector<TestEdge<int>> edges = {{0, 1, 5}, {1, 2, 6}, {2, 3, 7}};
  for (const auto& e : edges) {
    g.add_edge(e.from, e.to, e.cost);
  }
  verify_all<true, int, kInf>(4, edges, g, {0});

  // Copy construction, copy assignment, self-assignment.
  auto g_copy(g);
  Dijkstra<true, int, kInf> g_assign;
  g_assign = g;
  Dijkstra<true, int, kInf>& self_ref = g_assign;
  g_assign = self_ref;
  verify_all<true, int, kInf>(4, edges, g_copy, {0});
  verify_all<true, int, kInf>(4, edges, g_assign, {0});

  // Result copy/move assignment.
  auto res1 = g.solve(0);
  auto res2 = g.solve(2);
  res2 = res1;
  assert(res2.dist == res1.dist);
  assert(res2.prev == res1.prev);
  auto pr1 = g.shortest_path(0, 3);
  auto pr2 = g.shortest_path(1, 3);
  pr2 = std::move(pr1);
  assert(pr2.dist == 18);
  assert((pr2.path == std::vector<int>{0, 1, 2, 3}));

  // Add shortcut edge after solve; original copy remains untouched.
  g.add_edge(0, 3, 2);
  std::vector<TestEdge<int>> edges2 = edges;
  edges2.push_back({0, 3, 2});
  verify_all<true, int, kInf>(4, edges2, g, {0});
  verify_all<true, int, kInf>(4, edges, g_copy, {0});

  // Move construction and reuse after move.
  auto g_moved(std::move(g));
  verify_all<true, int, kInf>(4, edges2, g_moved, {0});
  g = Dijkstra<true, int, kInf>(2);
  g.add_edge(0, 1, 9);
  verify_all<true, int, kInf>(2, {{0, 1, 9}}, g, {0});
}

void test_algorithm_branches() {
  constexpr int kInf = 1000000000;
  // 0-only (max_cost == 0)
  {
    Dijkstra<true, int, kInf> g(5);
    std::vector<TestEdge<int>> es = {{0, 1, 0}, {1, 2, 0}, {2, 3, 0}};
    for (const auto& e : es) {
      g.add_edge(e.from, e.to, e.cost);
    }
    verify_all<true, int, kInf>(5, es, g, {0});
  }
  // 0-1 BFS (max_cost == 1)
  {
    Dijkstra<false, int, kInf> g(6);
    std::vector<TestEdge<int>> es = {
        {0, 1, 1}, {1, 2, 0}, {0, 3, 0}, {3, 4, 1}, {4, 2, 0}, {2, 5, 1},
    };
    for (const auto& e : es) {
      g.add_edge(e.from, e.to, e.cost);
    }
    verify_all<false, int, kInf>(6, es, g, {0});
    verify_all<false, int, kInf>(6, es, g, {1, 5});
  }
  // Dial's algorithm boundary (256 vs 257) and Radix Heap boundary (65536 vs
  // 65537).
  for (int max_w : {2, 16, 256, 257, 65536, 65537}) {
    int n = 20;
    Dijkstra<true, int, kInf> g(n);
    std::vector<TestEdge<int>> es;
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        if (i == j) continue;
        int w = ((i * 7 + j * 13) % (max_w + 1));
        if (i + 1 == j) w = max_w;
        if ((i + j) % 3 == 0 || i + 1 == j) {
          es.push_back({i, j, w});
          g.add_edge(i, j, w);
        }
      }
    }
    verify_all<true, int, kInf>(n, es, g, {0});
    verify_all<true, int, kInf>(n, es, g, {0, 10});
  }

  // Dense decreasing-cost graph to trigger stale-entry pruning (pushes > 2*n)
  // in Radix Heap.
  {
    int n = 40;
    Dijkstra<true, long long, 1000000000000LL> g(n);
    std::vector<TestEdge<long long>> es;
    int k = 12;
    for (int i = 0; i + 1 < k; ++i) {
      es.push_back({i, i + 1, 1});
      g.add_edge(i, i + 1, 1);
    }
    for (int i = 0; i < k; ++i) {
      for (int j = k; j < n; ++j) {
        long long w = (long long)(k - i) * 100000LL + (j - k);
        es.push_back({i, j, w});
        g.add_edge(i, j, w);
      }
    }
    verify_all<true, long long, 1000000000000LL>(n, es, g, {0});
  }

  // Unsigned 64-bit max inf with Radix Heap.
  {
    constexpr unsigned long long kMaxULL =
        std::numeric_limits<unsigned long long>::max();
    int n = 6;
    Dijkstra<true, unsigned long long, kMaxULL> g(n);
    std::vector<TestEdge<unsigned long long>> es;
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        unsigned long long w = (i == 0 && j == 5)
                                   ? kMaxULL - 1
                                   : (unsigned long long)(j - i) * 1000ULL;
        es.push_back({i, j, w});
        g.add_edge(i, j, w);
      }
    }
    verify_all<true, unsigned long long, kMaxULL>(n, es, g, {0});
  }
}

template <typename Cost, Cost inf> void test_integer_type() {
  Dijkstra<true, Cost, inf> gd(4);
  std::vector<TestEdge<Cost>> es = {
      {0, 1, (Cost)3},
      {1, 2, (Cost)4},
      {0, 2, (Cost)10},
      {2, 3, (Cost)2},
  };
  for (const auto& e : es) {
    gd.add_edge(e.from, e.to, e.cost);
  }
  verify_all<true, Cost, inf>(4, es, gd, {0});

  Dijkstra<false, Cost, inf> gu(4);
  for (const auto& e : es) {
    gu.add_edge(e.from, e.to, e.cost);
  }
  verify_all<false, Cost, inf>(4, es, gu, {3});
}

template <bool is_directed> void test_random_graphs(std::mt19937_64& rng) {
  constexpr long long kInf = 1000000000000000000LL;
  for (int trial = 0; trial < 80; ++trial) {
    int n = (int)(rng() % 35) + 1;
    int m = (int)(rng() % (n * n + 10));
    long long w_max = (trial % 4 == 0)   ? 1
                      : (trial % 4 == 1) ? 20
                      : (trial % 4 == 2) ? 300
                                         : 1000000000LL;
    Dijkstra<is_directed, long long, kInf> g(n);
    std::vector<TestEdge<long long>> edges;
    edges.reserve(m);
    for (int i = 0; i < m; ++i) {
      int u = (int)(rng() % n);
      int v = (int)(rng() % n);
      long long w = (long long)(rng() % (unsigned long long)(w_max + 1));
      edges.push_back({u, v, w});
      g.add_edge(u, v, w);
    }

    int s = (int)(rng() % n);
    verify_all<is_directed, long long, kInf>(n, edges, g, {s});

    int k = (int)(rng() % 4);
    std::vector<int> sources(k);
    for (int i = 0; i < k; ++i) {
      sources[i] = (int)(rng() % n);
    }
    verify_all<is_directed, long long, kInf>(n, edges, g, sources);
  }
}

}  // namespace

int main() {
  test_empty_and_single();
  test_edge_cases_and_overflow_guard();
  test_incremental_and_copy_move();
  test_algorithm_branches();

  test_integer_type<signed char, 120>();
  test_integer_type<unsigned char, 250>();
  test_integer_type<short, 30000>();
  test_integer_type<unsigned short, 60000>();
  test_integer_type<int, 1000000000>();
  test_integer_type<unsigned int, 4000000000U>();
  test_integer_type<long long, 1000000000000000000LL>();
  test_integer_type<unsigned long long, 10000000000000000000ULL>();
  test_integer_type<__int128, (__int128)1 << 100>();
  test_integer_type<unsigned __int128, (unsigned __int128)1 << 120>();

  std::mt19937_64 rng(0x3f8c2a91b74e51d3ULL);
  test_random_graphs<true>(rng);
  test_random_graphs<false>(rng);
  return 0;
}
