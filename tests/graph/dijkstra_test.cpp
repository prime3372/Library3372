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
#include <type_traits>
#include <utility>
#include <vector>

#include "library3372/internal/test/death_test.hpp"

namespace {

using library3372::Dijkstra;

template <typename Cost, Cost inf>
concept CanInstantiateDijkstra = requires { typename Dijkstra<Cost, inf>; };

static_assert(CanInstantiateDijkstra<signed char, 100>);
static_assert(CanInstantiateDijkstra<unsigned char, 200>);
static_assert(CanInstantiateDijkstra<short, 30000>);
static_assert(CanInstantiateDijkstra<unsigned short, 60000>);
static_assert(CanInstantiateDijkstra<int, 1000000000>);
static_assert(CanInstantiateDijkstra<unsigned int, 4000000000U>);
static_assert(CanInstantiateDijkstra<long long, 1000000000000000000LL>);
static_assert(
    CanInstantiateDijkstra<unsigned long long, 10000000000000000000ULL>);
static_assert(CanInstantiateDijkstra<__int128, (__int128)1 << 100>);
static_assert(
    CanInstantiateDijkstra<unsigned __int128, (unsigned __int128)1 << 120>);

static_assert(!CanInstantiateDijkstra<bool, true>);
static_assert(!CanInstantiateDijkstra<const int, 100>);
static_assert(!CanInstantiateDijkstra<volatile int, 100>);

template <typename Cost> struct TestEdge {
  int from;
  int to;
  Cost cost;
};

template <typename Cost, Cost inf>
std::vector<Cost> build_min_cost(int n,
                                 const std::vector<TestEdge<Cost>>& edges) {
  std::vector<Cost> min_cost(n * n, inf);
  for (const auto& e : edges) {
    if (e.cost < min_cost[e.from * n + e.to]) {
      min_cost[e.from * n + e.to] = e.cost;
    }
  }
  return min_cost;
}

template <typename Cost, Cost inf>
std::vector<Cost> naive_dijkstra(int n,
                                 const std::vector<TestEdge<Cost>>& edges,
                                 const std::vector<int>& sources) {
  std::vector<std::vector<std::pair<int, Cost>>> adj(n);
  for (const auto& e : edges) {
    adj[e.from].emplace_back(e.to, e.cost);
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

template <typename Cost, Cost inf>
void verify_path(int n, const std::vector<TestEdge<Cost>>& raw_edges,
                 const std::vector<char>& is_source, int t, Cost expected_dist,
                 const typename Dijkstra<Cost, inf>::Path& path) {
  assert(path.dist == expected_dist);
  int l = (int)path.vertices.size();
  assert(l >= 1);
  assert((int)path.edges.size() == l - 1);
  assert(path.vertices.back() == t);
  assert(is_source[path.vertices.front()] != 0);

  std::vector<char> seen_v(n, 0);
  for (int v : path.vertices) {
    assert(0 <= v && v < n);
    assert(seen_v[v] == 0);
    seen_v[v] = 1;
  }

  std::vector<char> seen_e(raw_edges.size(), 0);
  Cost total = 0;
  for (int i = 0; i + 1 < l; ++i) {
    int eid = path.edges[i];
    assert(0 <= eid && eid < (int)raw_edges.size());
    assert(seen_e[eid] == 0);
    seen_e[eid] = 1;
    const auto& e = raw_edges[eid];
    assert(e.from == path.vertices[i]);
    assert(e.to == path.vertices[i + 1]);
    assert(e.cost < inf - total);
    total = (Cost)(total + e.cost);
  }
  assert(total == expected_dist);
}

template <typename Cost, Cost inf>
void verify_tree(int n, const std::vector<Cost>& min_cost,
                 const std::vector<char>& is_source,
                 const std::vector<Cost>& expected,
                 const Dijkstra<Cost, inf>& g) {
  for (int v = 0; v < n; ++v) {
    assert(g.dist(v) == expected[v]);
    int p = g.prev(v);
    if (expected[v] == inf) {
      assert(p == -1);
    } else if (is_source[v] != 0) {
      assert(p == v);
    } else {
      assert(0 <= p && p < n);
      assert(p != v);
      Cost w = min_cost[p * n + v];
      assert(w < inf);
      assert(expected[p] < inf);
      assert(w < inf - expected[p]);
      assert((Cost)(expected[p] + w) == expected[v]);
    }
    if (expected[v] != inf) {
      int steps = 0;
      int u = v;
      while (g.prev(u) != u) {
        u = g.prev(u);
        ++steps;
        assert(steps <= n);
      }
      assert(is_source[u] != 0);
    }
  }
}

template <typename Cost, Cost inf>
void verify_all(int n, const std::vector<TestEdge<Cost>>& edges,
                Dijkstra<Cost, inf>& g, const std::vector<int>& sources) {
  std::vector<char> is_source(n, 0);
  for (int s : sources) {
    is_source[s] = 1;
  }
  std::vector<Cost> min_cost = build_min_cost<Cost, inf>(n, edges);
  std::vector<Cost> expected = naive_dijkstra<Cost, inf>(n, edges, sources);

  g.build(sources);
  const Dijkstra<Cost, inf>& cg = g;
  verify_tree<Cost, inf>(n, min_cost, is_source, expected, cg);

  std::vector<int> targets;
  if (n <= 10) {
    targets.reserve(n);
    for (int t = 0; t < n; ++t) {
      targets.push_back(t);
    }
  } else {
    std::vector<char> added(n, 0);
    auto add_target = [&](int t) {
      if (0 <= t && t < n && added[t] == 0) {
        added[t] = 1;
        targets.push_back(t);
      }
    };
    for (int s : sources) {
      add_target(s);
    }
    int unreachable = -1;
    int farthest = -1;
    for (int v = 0; v < n; ++v) {
      if (expected[v] == inf) {
        if (unreachable == -1) unreachable = v;
      } else if (is_source[v] == 0) {
        if (farthest == -1 || expected[v] > expected[farthest]) farthest = v;
      }
    }
    add_target(unreachable);
    add_target(farthest);
    int step = std::max(1, n / 5);
    for (int t = 0; t < n; t += step) {
      add_target(t);
    }
  }

  for (int t : targets) {
    auto p = cg.path(t);
    if (expected[t] == inf) {
      assert(!p.has_value());
    } else {
      assert(p.has_value());
      verify_path<Cost, inf>(n, edges, is_source, t, expected[t], *p);
    }
  }

  if (sources.size() == 1) {
    g.build(sources[0]);
    verify_tree<Cost, inf>(n, min_cost, is_source, expected, cg);
    for (int t : targets) {
      auto p = cg.path(t);
      if (expected[t] == inf) {
        assert(!p.has_value());
      } else {
        assert(p.has_value());
        verify_path<Cost, inf>(n, edges, is_source, t, expected[t], *p);
      }
    }
  }
}

void test_empty_and_single() {
  constexpr long long inf = 1000000000000000000LL;
  Dijkstra<long long, inf> g_def;
  g_def.build(std::vector<int>{});

  Dijkstra<long long, inf> g0(0);
  g0.build(std::vector<int>{});

  Dijkstra<long long, inf> g1(1);
  verify_all<long long, inf>(1, {}, g1, {});
  verify_all<long long, inf>(1, {}, g1, {0});
  int eid = g1.add_edge(0, 0, 5);
  assert(eid == 0);
  verify_all<long long, inf>(1, {{0, 0, 5}}, g1, {0});
}

void test_edge_cases_and_overflow_guard() {
  // inf == 1: only cost-0 edges allowed.
  Dijkstra<signed char, 1> g_inf1(3);
  assert(g_inf1.add_edge(0, 1, 0) == 0);
  verify_all<signed char, 1>(3, {{0, 1, 0}}, g_inf1, {0});

  // Maximum representable inf without addition overflow.
  constexpr long long max_ll = std::numeric_limits<long long>::max();
  Dijkstra<long long, max_ll> g_max(4);
  std::vector<TestEdge<long long>> edges;
  edges.reserve(4);
  edges.push_back({0, 1, 10});
  // 10 + (max_ll - 10) == max_ll (must not relax!)
  edges.push_back({1, 2, max_ll - 10});
  edges.push_back({0, 2, 20});
  // 20 + (max_ll - 21) == max_ll - 1 < max_ll
  edges.push_back({2, 3, max_ll - 21});
  for (int i = 0; i < (int)edges.size(); ++i) {
    assert(g_max.add_edge(edges[i].from, edges[i].to, edges[i].cost) == i);
  }
  verify_all<long long, max_ll>(4, edges, g_max, {0});

  // Parallel edges, self-loops, zero-weight cycle, duplicate sources, and
  // zero-weight edge between sources.
  constexpr int inf = 1000000000;
  Dijkstra<int, inf> g_par(5);
  std::vector<TestEdge<int>> p_edges;
  p_edges.reserve(10);
  p_edges.push_back({0, 0, 0});
  p_edges.push_back({0, 0, 100});
  p_edges.push_back({0, 1, 10});
  p_edges.push_back({0, 1, 3});
  p_edges.push_back({0, 1, 3});
  p_edges.push_back({1, 2, 0});
  p_edges.push_back({2, 1, 0});
  p_edges.push_back({2, 3, 4});
  p_edges.push_back({0, 3, 12});
  p_edges.push_back({3, 4, 0});
  for (int i = 0; i < (int)p_edges.size(); ++i) {
    assert(g_par.add_edge(p_edges[i].from, p_edges[i].to, p_edges[i].cost) ==
           i);
  }
  verify_all<int, inf>(5, p_edges, g_par, {0, 0});
  verify_all<int, inf>(5, p_edges, g_par, {3, 4, 3});
  verify_all<int, inf>(5, p_edges, g_par, {});
}

void test_incremental() {
  constexpr int inf = 1000000000;
  Dijkstra<int, inf> g(4);
  std::vector<TestEdge<int>> edges;
  edges.reserve(3);
  edges.push_back({0, 1, 5});
  edges.push_back({1, 2, 6});
  edges.push_back({2, 3, 7});
  for (int i = 0; i < (int)edges.size(); ++i) {
    assert(g.add_edge(edges[i].from, edges[i].to, edges[i].cost) == i);
  }
  verify_all<int, inf>(4, edges, g, {0});

  // Repeated build without add_edge (CSR reuse).
  verify_all<int, inf>(4, edges, g, {1});
  verify_all<int, inf>(4, edges, g, {0});

  // Add shortcut edge after build.
  assert(g.add_edge(0, 3, 2) == 3);
  edges.push_back({0, 3, 2});
  verify_all<int, inf>(4, edges, g, {0});
}

void test_algorithm_branches() {
  constexpr int inf = 1000000000;
  // 0-only (max_cost == 0)
  {
    Dijkstra<int, inf> g(5);
    std::vector<TestEdge<int>> es;
    es.reserve(3);
    es.push_back({0, 1, 0});
    es.push_back({1, 2, 0});
    es.push_back({2, 3, 0});
    for (const auto& e : es) {
      g.add_edge(e.from, e.to, e.cost);
    }
    verify_all<int, inf>(5, es, g, {0});
  }
  // 0-1 BFS (max_cost == 1)
  {
    Dijkstra<int, inf> g(6);
    std::vector<TestEdge<int>> es;
    es.reserve(8);
    es.push_back({0, 1, 1});
    es.push_back({1, 2, 0});
    es.push_back({0, 3, 0});
    es.push_back({3, 4, 1});
    es.push_back({4, 2, 0});
    es.push_back({2, 5, 1});
    es.push_back({5, 1, 0});
    es.push_back({4, 0, 1});
    for (const auto& e : es) {
      g.add_edge(e.from, e.to, e.cost);
    }
    verify_all<int, inf>(6, es, g, {0});
    verify_all<int, inf>(6, es, g, {1, 5});
  }
  // Sparse graph (m < 3 * n) to test Dial boundary (256 vs 257) and Radix Heap
  // vs Binary Heap weight boundary (65536 vs 65537).
  const int max_ws[] = {2, 16, 256, 257, 65536, 65537};
  for (int max_w : max_ws) {
    int n = 20;
    Dijkstra<int, inf> g(n);
    std::vector<TestEdge<int>> es;
    for (int i = 0; i < n; ++i) {
      int j1 = (i + 1) % n;
      int w1 = (i == 0) ? max_w : ((i * 7 + j1 * 13) % (max_w + 1));
      es.push_back({i, j1, w1});
      g.add_edge(i, j1, w1);
      if (i + 3 < n) {
        int j2 = i + 3;
        int w2 = ((i * 11 + j2 * 17) % (max_w + 1));
        es.push_back({i, j2, w2});
        g.add_edge(i, j2, w2);
      }
    }
    assert((int)es.size() < 3 * n);
    verify_all<int, inf>(n, es, g, {0});
    verify_all<int, inf>(n, es, g, {0, 10});
  }

  // Dense parallel-edge graph to exercise Dial's algorithm at max_cost == 256.
  const int dial_ws[] = {256, 257};
  for (int max_w : dial_ws) {
    int n = 4;
    Dijkstra<int, inf> g(n);
    std::vector<TestEdge<int>> es;
    es.reserve(200);
    for (int i = 0; i < 200; ++i) {
      int u = i % n;
      int v = (u + 1 + (i / n) % (n - 1)) % n;
      int w = (i == 0) ? max_w : (i * 19) % (max_w + 1);
      es.push_back({u, v, w});
      g.add_edge(u, v, w);
    }
    verify_all<int, inf>(n, es, g, {0});
  }

  // Dense decreasing-cost graph to trigger stale-entry pruning (pushes > 2*n)
  // in Radix Heap.
  {
    constexpr long long infll = 1000000000000000000LL;
    int n = 40;
    Dijkstra<long long, infll> g(n);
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
    verify_all<long long, infll>(n, es, g, {0});
  }

  // Unsigned 64-bit max inf with Radix Heap.
  {
    constexpr unsigned long long max_ull =
        std::numeric_limits<unsigned long long>::max();
    int n = 6;
    Dijkstra<unsigned long long, max_ull> g(n);
    std::vector<TestEdge<unsigned long long>> es;
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        unsigned long long w = (i == 0 && j == 5)
                                   ? max_ull - 1
                                   : (unsigned long long)(j - i) * 1000ULL;
        es.push_back({i, j, w});
        g.add_edge(i, j, w);
      }
    }
    verify_all<unsigned long long, max_ull>(n, es, g, {0});
  }

  // 128-bit integer types with large weights (> 256) to exercise the dedicated
  // 128-bit binary heap path instead of Dial's algorithm.
  {
    constexpr __int128 inf128 = (__int128)1 << 100;
    constexpr __int128 big = (__int128)1 << 70;
    Dijkstra<__int128, inf128> g(6);
    std::vector<TestEdge<__int128>> es = {
        {0, 1, big},     {1, 2, big + 5}, {0, 2, big * 2 + 100},
        {2, 3, big * 3}, {1, 4, big * 4}, {3, 4, 1000},
        {4, 5, big},
    };
    for (const auto& e : es) {
      g.add_edge(e.from, e.to, e.cost);
    }
    verify_all<__int128, inf128>(6, es, g, {0});
    verify_all<__int128, inf128>(6, es, g, {0, 3});
  }
  {
    constexpr unsigned __int128 uinf128 = (unsigned __int128)1 << 120;
    constexpr unsigned __int128 ubig = (unsigned __int128)1 << 80;
    Dijkstra<unsigned __int128, uinf128> g(5);
    std::vector<TestEdge<unsigned __int128>> es = {
        {0, 1, ubig},     {1, 2, ubig + 7}, {0, 2, ubig * 2 + 50},
        {2, 3, ubig * 2}, {3, 4, 500},
    };
    for (const auto& e : es) {
      g.add_edge(e.from, e.to, e.cost);
    }
    verify_all<unsigned __int128, uinf128>(5, es, g, {0});
  }

  // Large dense graph (n >= 4096, m >= 3.5*n) to exercise Radix Heap,
  // single-element bucket pops, and stale-entry pruning (pushes > 2*n).
  {
    constexpr long long infll = 1000000000000000000LL;
    int n = 4096;
    Dijkstra<long long, infll> g(n);
    for (int i = 0; i + 1 < n; ++i) {
      g.add_edge(i, i + 1, 1);
    }
    // Add decreasing-cost edges to push > 2*n entries and trigger pruning.
    for (int i = 0; i < 6; ++i) {
      for (int j = 10; j < n; ++j) {
        g.add_edge(i, j, (long long)(10 - i) * 100000LL + j);
      }
    }
    g.build(0);
    for (int v = 0; v < n; ++v) {
      assert(g.dist(v) == v);
      assert(g.prev(v) == (v == 0 ? 0 : v - 1));
    }
    auto p = g.path(n - 1);
    assert(p.has_value());
    assert(p->dist == n - 1);
    assert((int)p->vertices.size() == n);
    assert((int)p->edges.size() == n - 1);
  }
}

template <typename Cost, Cost inf> void test_integer_type() {
  Dijkstra<Cost, inf> g(4);
  std::vector<TestEdge<Cost>> es;
  es.reserve(5);
  es.push_back({0, 1, (Cost)3});
  es.push_back({1, 2, (Cost)4});
  es.push_back({0, 2, (Cost)10});
  es.push_back({2, 3, (Cost)2});
  es.push_back({3, 0, (Cost)1});
  for (const auto& e : es) {
    g.add_edge(e.from, e.to, e.cost);
  }
  verify_all<Cost, inf>(4, es, g, {0});
  verify_all<Cost, inf>(4, es, g, {3});
}

void test_random_graphs(std::mt19937_64& rng) {
  constexpr long long inf = 1000000000000000000LL;
  for (int trial = 0; trial < 120; ++trial) {
    int n = (int)(rng() % 35) + 1;
    int m = (int)(rng() % (n * n + 10));
    long long w_max = (trial % 4 == 0)   ? 1
                      : (trial % 4 == 1) ? 20
                      : (trial % 4 == 2) ? 300
                                         : 1000000000LL;
    Dijkstra<long long, inf> g(n);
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
    verify_all<long long, inf>(n, edges, g, {s});

    int k = (int)(rng() % 4);
    std::vector<int> sources(k);
    for (int i = 0; i < k; ++i) {
      sources[i] = (int)(rng() % n);
    }
    verify_all<long long, inf>(n, edges, g, sources);
  }
}

void test_doc_example() {
  constexpr long long inf = 1000000000000000000LL;
  library3372::Dijkstra<long long, inf> g(5);
  std::vector<TestEdge<long long>> edges = {
      {0, 1, 2}, {0, 2, 5}, {1, 2, 1}, {1, 3, 4}, {2, 3, 2},
  };
  for (const auto& e : edges) {
    g.add_edge(e.from, e.to, e.cost);
  }
  verify_all<long long, inf>(5, edges, g, {0});
}

void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] { Dijkstra<int, 100> g(-1); });
  expect_abort([] {
    Dijkstra<int, 100> g(2);
    g.add_edge(-1, 0, 1);
  });
  expect_abort([] {
    Dijkstra<int, 100> g(2);
    g.add_edge(0, 2, 1);
  });
  expect_abort([] {
    Dijkstra<int, 100> g(2);
    g.add_edge(0, 1, -1);
  });
  expect_abort([] {
    Dijkstra<int, 100> g(2);
    g.add_edge(0, 1, 100);
  });
  expect_abort([] {
    Dijkstra<int, 100> g(2);
    (void)g.dist(0);
  });
#ifdef LIBRARY3372_DEBUG
  expect_abort([] {
    Dijkstra<int, 10> g(3);
    g.add_edge(0, 1, 6);
    g.add_edge(1, 2, 4);
    g.build(0);
  });
  expect_abort([] {
    Dijkstra<int, 2> g(4);
    g.add_edge(0, 1, 1);
    g.add_edge(1, 2, 1);
    g.build(0);
  });
  expect_abort([] {
    Dijkstra<__int128, 100> g(3);
    g.add_edge(0, 1, 60);
    g.add_edge(1, 2, 50);
    g.build(0);
  });
#endif
#endif
}

}  // namespace

int main() {
  test_invalid_inputs();
  test_empty_and_single();
  test_edge_cases_and_overflow_guard();
  test_incremental();
  test_algorithm_branches();
  test_doc_example();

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
  test_random_graphs(rng);
  return 0;
}
