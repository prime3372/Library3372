// Repository: Library3372
// File: tests/graph/kruskal_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/graph/kruskal_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/graph/kruskal.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <queue>
#include <random>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

using library3372::Kruskal;

struct DummyWeight {};

template <typename T>
concept can_instantiate_kruskal = requires { typename Kruskal<T>; };

static_assert(can_instantiate_kruskal<signed char>);
static_assert(can_instantiate_kruskal<unsigned char>);
static_assert(can_instantiate_kruskal<char>);
static_assert(can_instantiate_kruskal<short>);
static_assert(can_instantiate_kruskal<unsigned short>);
static_assert(can_instantiate_kruskal<int>);
static_assert(can_instantiate_kruskal<unsigned int>);
static_assert(can_instantiate_kruskal<long>);
static_assert(can_instantiate_kruskal<unsigned long>);
static_assert(can_instantiate_kruskal<long long>);
static_assert(can_instantiate_kruskal<unsigned long long>);
static_assert(can_instantiate_kruskal<__int128>);
static_assert(can_instantiate_kruskal<unsigned __int128>);
static_assert(can_instantiate_kruskal<float>);
static_assert(can_instantiate_kruskal<double>);
static_assert(can_instantiate_kruskal<long double>);
static_assert(can_instantiate_kruskal<__float128>);

static_assert(!can_instantiate_kruskal<bool>);
static_assert(!can_instantiate_kruskal<const int>);
static_assert(!can_instantiate_kruskal<volatile int>);
static_assert(!can_instantiate_kruskal<const double>);
static_assert(!can_instantiate_kruskal<int*>);
static_assert(!can_instantiate_kruskal<std::string>);
static_assert(!can_instantiate_kruskal<DummyWeight>);
static_assert(!can_instantiate_kruskal<void>);

template <typename Weight> struct RawEdge {
  int u;
  int v;
  Weight w;
};

template <typename Weight>
Weight naive_prim_msf(int n, const std::vector<RawEdge<Weight>>& edges,
                      bool maximize) {
  std::vector<std::vector<std::pair<int, Weight>>> adj(n);
  for (const auto& e : edges) {
    if (e.u == e.v) continue;
    adj[e.u].emplace_back(e.v, e.w);
    adj[e.v].emplace_back(e.u, e.w);
  }
  std::vector<char> vis(n, 0);
  Weight total = 0;
  for (int start = 0; start < n; ++start) {
    if (vis[start]) continue;
    vis[start] = 1;
    std::vector<int> comp = {start};
    while (true) {
      int best_to = -1;
      Weight best_w = 0;
      for (int u : comp) {
        for (const auto& [v, w] : adj[u]) {
          if (vis[v]) continue;
          if (best_to == -1 || (maximize ? w > best_w : w < best_w)) {
            best_to = v;
            best_w = w;
          }
        }
      }
      if (best_to == -1) break;
      vis[best_to] = 1;
      comp.push_back(best_to);
      total = (Weight)(total + best_w);
    }
  }
  return total;
}

template <typename Weight>
void verify_result(int n, const std::vector<RawEdge<Weight>>& edges,
                   const typename Kruskal<Weight>::BuildResult& res,
                   bool maximize) {
  int m = (int)edges.size();
  std::vector<char> used(m, 0);
  std::vector<std::vector<std::pair<int, Weight>>> tree_adj(n);
  Weight sum = 0;
  for (int id : res.edge_ids) {
    assert(0 <= id && id < m);
    assert(used[id] == 0);
    used[id] = 1;
    const auto& e = edges[id];
    assert(e.u != e.v);
    sum = (Weight)(sum + e.w);
    tree_adj[e.u].emplace_back(e.v, e.w);
    tree_adj[e.v].emplace_back(e.u, e.w);
  }
  assert(res.cost == sum);

  // Verify the chosen edges form a forest spanning every connected component.
  std::vector<int> tree_comp(n, -1);
  int forest_edges = 0;
  int comp_cnt = 0;
  std::queue<int> q;
  for (int s = 0; s < n; ++s) {
    if (tree_comp[s] != -1) continue;
    tree_comp[s] = comp_cnt;
    q.push(s);
    int comp_size = 0;
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      ++comp_size;
      for (const auto& [v, w] : tree_adj[u]) {
        (void)w;
        if (tree_comp[v] == -1) {
          tree_comp[v] = comp_cnt;
          q.push(v);
        }
      }
    }
    forest_edges += comp_size - 1;
    ++comp_cnt;
  }
  assert((int)res.edge_ids.size() == forest_edges);

  // Every original edge must connect vertices in the same forest component,
  // and satisfy the cycle property on small graphs.
  for (int id = 0; id < m; ++id) {
    const auto& e = edges[id];
    assert(tree_comp[e.u] == tree_comp[e.v]);
    if (!used[id] && n <= 120 && e.u != e.v) {
      std::vector<int> parent(n, -1);
      std::vector<Weight> parent_w(n, 0);
      parent[e.u] = e.u;
      q.push(e.u);
      while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u == e.v) break;
        for (const auto& [v, w] : tree_adj[u]) {
          if (parent[v] == -1) {
            parent[v] = u;
            parent_w[v] = w;
            q.push(v);
          }
        }
      }
      while (!q.empty()) q.pop();
      assert(parent[e.v] != -1);
      for (int cur = e.v; cur != e.u; cur = parent[cur]) {
        if (maximize) {
          assert(parent_w[cur] >= e.w);
        } else {
          assert(parent_w[cur] <= e.w);
        }
      }
    }
  }

  if (n <= 120) {
    Weight expected = naive_prim_msf(n, edges, maximize);
    if constexpr (std::is_floating_point_v<Weight>) {
      Weight scale = std::max((Weight)1.0,
                              std::max(std::abs(expected), std::abs(res.cost)));
      assert(std::abs(res.cost - expected) <=
             (Weight)128 * std::numeric_limits<Weight>::epsilon() * scale);
    } else if constexpr (!library3372::internal::is_floating_point_v<Weight>) {
      assert(res.cost == expected);
    }
  }
}

template <typename Weight>
void verify_both(int n, const std::vector<RawEdge<Weight>>& edges,
                 const Kruskal<Weight>& g) {
  verify_result(n, edges, g.build_min(), false);
  verify_result(n, edges, g.build_max(), true);
}

void test_empty_and_single() {
  Kruskal<int> g_default;
  auto r_min = g_default.build_min();
  auto r_max = g_default.build_max();
  assert(r_min.cost == 0 && r_min.edge_ids.empty());
  assert(r_max.cost == 0 && r_max.edge_ids.empty());

  Kruskal<int> g0(0);
  verify_both(0, {}, g0);

  Kruskal<int> g1(1);
  verify_both(1, {}, g1);
  assert(g1.add_edge(0, 0, -5) == 0);
  assert(g1.add_edge(0, 0, 10) == 1);
  verify_both(1, {{0, 0, -5}, {0, 0, 10}}, g1);
}

void test_edge_cases_and_incremental() {
  Kruskal<long long> g(5);
  std::vector<RawEdge<long long>> edges;
  auto add = [&](int u, int v, long long w) {
    int id = g.add_edge(u, v, w);
    assert(id == (int)edges.size());
    edges.push_back({u, v, w});
  };

  add(0, 0, -100);
  add(1, 2, 0);
  add(1, 2, -5);
  add(1, 2, 7);
  add(3, 4, -3);
  verify_both(5, edges, g);

  // Copy and move semantics
  Kruskal<long long> copy_g(g);
  Kruskal<long long> assign_g;
  assign_g = g;
  Kruskal<long long>& self_ref = assign_g;
  assign_g = self_ref;
  verify_both(5, edges, copy_g);
  verify_both(5, edges, assign_g);

  // Adding more edges after build_* calls works without affecting copies.
  add(0, 1, 10);
  add(2, 3, -1);
  verify_both(5, edges, g);
  verify_both(5, {{0, 0, -100}, {1, 2, 0}, {1, 2, -5}, {1, 2, 7}, {3, 4, -3}},
              copy_g);

  Kruskal<long long> moved_g(std::move(g));
  verify_both(5, edges, moved_g);
  Kruskal<long long> move_assign_g;
  move_assign_g = std::move(moved_g);
  verify_both(5, edges, move_assign_g);

  Kruskal<long long>& move_self_ref = move_assign_g;
  move_assign_g = std::move(move_self_ref);
  move_assign_g = copy_g;
  verify_both(5, {{0, 0, -100}, {1, 2, 0}, {1, 2, -5}, {1, 2, 7}, {3, 4, -3}},
              move_assign_g);

  moved_g = Kruskal<long long>(2);
  assert(moved_g.add_edge(0, 1, 42) == 0);
  verify_both(2, {{0, 1, 42}}, moved_g);
}

void test_integer_types() {
  // signed char
  {
    Kruskal<signed char> g(3);
    std::vector<RawEdge<signed char>> edges = {
        {0, 1, (signed char)-50},
        {1, 2, (signed char)-70},
        {0, 2, (signed char)60},
    };
    for (const auto& e : edges) {
      g.add_edge(e.u, e.v, e.w);
    }
    verify_both(3, edges, g);
    assert(g.build_min().cost == (signed char)-120);
    assert(g.build_max().cost == (signed char)10);
  }
  // unsigned short
  {
    Kruskal<unsigned short> g(3);
    std::vector<RawEdge<unsigned short>> edges = {
        {0, 1, (unsigned short)1000},
        {1, 2, (unsigned short)2000},
        {0, 2, (unsigned short)3000},
    };
    for (const auto& e : edges) {
      g.add_edge(e.u, e.v, e.w);
    }
    verify_both(3, edges, g);
  }
  // __int128
  {
    Kruskal<__int128> g(4);
    __int128 big = ((__int128)1 << 90);
    std::vector<RawEdge<__int128>> edges = {
        {0, 1, big},
        {1, 2, -big},
        {2, 3, big + 123},
        {0, 3, 5},
    };
    for (const auto& e : edges) {
      g.add_edge(e.u, e.v, e.w);
    }
    verify_both(4, edges, g);
    assert(g.build_min().cost == -big + 5 + big);
    assert(g.build_max().cost == big + big + 123 + 5);
  }
  // unsigned __int128
  {
    Kruskal<unsigned __int128> g(3);
    unsigned __int128 big = ((unsigned __int128)1 << 100);
    std::vector<RawEdge<unsigned __int128>> edges = {
        {0, 1, big},
        {1, 2, big + 10},
        {0, 2, big + 20},
    };
    for (const auto& e : edges) {
      g.add_edge(e.u, e.v, e.w);
    }
    verify_both(3, edges, g);
    assert(g.build_min().cost == big * 2 + 10);
    assert(g.build_max().cost == big * 2 + 30);
  }
}

void test_floating_point_types() {
  // float
  {
    Kruskal<float> g(4);
    std::vector<RawEdge<float>> edges = {
        {0, 1, -1.5f}, {1, 2, 0.25f}, {2, 3, 2.5f}, {0, 3, -0.5f}, {1, 3, 0.0f},
    };
    for (const auto& e : edges) {
      g.add_edge(e.u, e.v, e.w);
    }
    verify_both(4, edges, g);
  }
  // double with -0.0, +inf, and -inf (in separate min/max checks)
  {
    double inf = std::numeric_limits<double>::infinity();
    Kruskal<double> g_min(4);
    g_min.add_edge(0, 1, -0.0);
    g_min.add_edge(1, 2, 1.5);
    g_min.add_edge(2, 3, 2.5);
    g_min.add_edge(0, 2, -inf);
    auto mn = g_min.build_min();
    assert(mn.cost == -inf);
    assert((int)mn.edge_ids.size() == 3);

    Kruskal<double> g_max(4);
    g_max.add_edge(0, 1, -0.0);
    g_max.add_edge(1, 2, 1.5);
    g_max.add_edge(2, 3, inf);
    g_max.add_edge(0, 2, 2.5);
    auto mx = g_max.build_max();
    assert(mx.cost == inf);
    assert((int)mx.edge_ids.size() == 3);
  }
  // long double
  {
    Kruskal<long double> g(3);
    std::vector<RawEdge<long double>> edges = {
        {0, 1, 1.25L},
        {1, 2, -2.5L},
        {0, 2, 0.75L},
    };
    for (const auto& e : edges) {
      g.add_edge(e.u, e.v, e.w);
    }
    verify_both(3, edges, g);
  }
  // __float128
  {
    Kruskal<__float128> g(4);
    std::vector<RawEdge<__float128>> edges = {
        {0, 1, (__float128)1.5},   {1, 2, (__float128)-3.25},
        {2, 3, (__float128)0.125}, {0, 2, (__float128)2.0},
        {1, 3, (__float128)-1.0},
    };
    for (const auto& e : edges) {
      g.add_edge(e.u, e.v, e.w);
    }
    auto mn = g.build_min();
    auto mx = g.build_max();
    assert((int)mn.edge_ids.size() == 3);
    assert((int)mx.edge_ids.size() == 3);
    assert(mn.cost == (__float128)(-3.25 - 1.0 + 1.5));
    assert(mx.cost == (__float128)(2.0 + 1.5 + 0.125));
  }
}

void test_large_graph() {
  constexpr int n = 20000;
  constexpr int m = 60000;
  std::mt19937_64 rng(0x9e3779b97f4a7c15ULL);
  std::uniform_int_distribution<int> vdist(0, n - 1);
  std::uniform_int_distribution<long long> wdist(-1000000000LL, 1000000000LL);

  Kruskal<long long> g(n);
  std::vector<RawEdge<long long>> edges;
  edges.reserve(m);
  for (int i = 0; i < m; ++i) {
    int u = vdist(rng);
    int v = vdist(rng);
    long long w = wdist(rng);
    assert(g.add_edge(u, v, w) == i);
    edges.push_back({u, v, w});
  }
  verify_both(n, edges, g);

  // Dense graph triggering Filter-Kruskal + radix sort (m > 8 * n, m > 1024)
  {
    constexpr int dn = 120;
    constexpr int dm = 6000;
    Kruskal<int> gd_int(dn);
    std::vector<RawEdge<int>> iedges;
    iedges.reserve(dm);
    std::uniform_int_distribution<int> dv(0, dn - 1);
    std::uniform_int_distribution<int> dw(-100000, 100000);
    for (int i = 0; i < dm; ++i) {
      int u = dv(rng);
      int v = dv(rng);
      int w = dw(rng);
      assert(gd_int.add_edge(u, v, w) == i);
      iedges.push_back({u, v, w});
    }
    verify_both(dn, iedges, gd_int);

    // All-equal weights triggering split == l in Filter-Kruskal
    Kruskal<double> gd_eq(dn);
    std::vector<RawEdge<double>> eq_edges;
    eq_edges.reserve(dm);
    for (int i = 0; i < dm; ++i) {
      int u = dv(rng);
      int v = dv(rng);
      assert(gd_eq.add_edge(u, v, 3.5) == i);
      eq_edges.push_back({u, v, 3.5});
    }
    verify_both(dn, eq_edges, gd_eq);
  }
}

void test_random(std::mt19937_64& rng, int n, int m) {
  std::uniform_int_distribution<int> vdist(0, n - 1);
  std::uniform_int_distribution<long long> wdist(-1000000LL, 1000000LL);
  Kruskal<long long> g(n);
  std::vector<RawEdge<long long>> edges;
  edges.reserve(m);
  for (int i = 0; i < m; ++i) {
    int u = vdist(rng);
    int v = vdist(rng);
    long long w = wdist(rng);
    assert(g.add_edge(u, v, w) == i);
    edges.push_back({u, v, w});
  }
  verify_both(n, edges, g);

  std::uniform_real_distribution<double> dwdist(-100.0, 100.0);
  Kruskal<double> gd(n);
  std::vector<RawEdge<double>> dedges;
  dedges.reserve(m);
  for (int i = 0; i < m; ++i) {
    int u = vdist(rng);
    int v = vdist(rng);
    double w = dwdist(rng);
    assert(gd.add_edge(u, v, w) == i);
    dedges.push_back({u, v, w});
  }
  verify_both(n, dedges, gd);
}

}  // namespace

int main() {
  test_empty_and_single();
  test_edge_cases_and_incremental();
  test_integer_types();
  test_floating_point_types();
  test_large_graph();

  std::mt19937_64 rng(0x243f6a8885a308d3ULL);
  for (int n : {1, 2, 5, 12, 35, 90}) {
    for (int m_mult : {0, 1, 2, 5}) {
      for (int trial = 0; trial < 3; ++trial) {
        test_random(rng, n, n * m_mult);
      }
    }
  }
  return 0;
}
