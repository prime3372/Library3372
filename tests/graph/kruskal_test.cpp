// Repository: Library3372
// File: tests/graph/kruskal_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/graph/kruskal_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/graph/kruskal.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <cmath>
#include <limits>
#include <queue>
#include <random>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "library3372/internal/test/death_test.hpp"

namespace {

using library3372::Kruskal;

struct DummyWeight {};

template <typename T>
concept CanInstantiateKruskal = requires { typename Kruskal<T>; };

static_assert(CanInstantiateKruskal<signed char>);
static_assert(CanInstantiateKruskal<unsigned char>);
static_assert(CanInstantiateKruskal<char>);
static_assert(CanInstantiateKruskal<short>);
static_assert(CanInstantiateKruskal<unsigned short>);
static_assert(CanInstantiateKruskal<int>);
static_assert(CanInstantiateKruskal<unsigned int>);
static_assert(CanInstantiateKruskal<long>);
static_assert(CanInstantiateKruskal<unsigned long>);
static_assert(CanInstantiateKruskal<long long>);
static_assert(CanInstantiateKruskal<unsigned long long>);
static_assert(CanInstantiateKruskal<__int128>);
static_assert(CanInstantiateKruskal<unsigned __int128>);
static_assert(CanInstantiateKruskal<float>);
static_assert(CanInstantiateKruskal<double>);
static_assert(CanInstantiateKruskal<long double>);
static_assert(CanInstantiateKruskal<__float128>);

static_assert(!CanInstantiateKruskal<bool>);
static_assert(!CanInstantiateKruskal<const int>);
static_assert(!CanInstantiateKruskal<volatile int>);
static_assert(!CanInstantiateKruskal<const double>);
static_assert(!CanInstantiateKruskal<int*>);
static_assert(!CanInstantiateKruskal<std::string>);
static_assert(!CanInstantiateKruskal<DummyWeight>);
static_assert(!CanInstantiateKruskal<void>);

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
  using Acc = std::conditional_t<
      library3372::internal::is_integer_v<Weight>,
      std::conditional_t<library3372::internal::is_signed_integer_v<Weight>,
                         __int128, unsigned __int128>,
      Weight>;
  Acc total = 0;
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
      total = (Acc)(total + (Acc)best_w);
    }
  }
  return (Weight)total;
}

template <typename Weight>
Weight naive_kruskal_msf(int n, const std::vector<RawEdge<Weight>>& edges,
                         bool maximize) {
  int m = (int)edges.size();
  std::vector<int> order(m);
  for (int i = 0; i < m; ++i) {
    order[i] = i;
  }
  std::sort(order.begin(), order.end(), [&](int a, int b) {
    return maximize ? edges[a].w > edges[b].w : edges[a].w < edges[b].w;
  });
  std::vector<int> parent(n, -1);
  auto find = [&](auto& self, int x) -> int {
    return parent[x] < 0 ? x : parent[x] = self(self, parent[x]);
  };
  using Acc = std::conditional_t<
      library3372::internal::is_integer_v<Weight>,
      std::conditional_t<library3372::internal::is_signed_integer_v<Weight>,
                         __int128, unsigned __int128>,
      Weight>;
  Acc total = 0;
  for (int id : order) {
    int u = find(find, edges[id].u);
    int v = find(find, edges[id].v);
    if (u == v) continue;
    if (parent[u] > parent[v]) std::swap(u, v);
    parent[u] += parent[v];
    parent[v] = u;
    total = (Acc)(total + (Acc)edges[id].w);
  }
  return (Weight)total;
}

template <typename Weight>
void verify_result(int n, const std::vector<RawEdge<Weight>>& edges,
                   const typename Kruskal<Weight>::BuildResult& res,
                   bool maximize) {
  int m = (int)edges.size();
  std::vector<char> used(m, 0);
  std::vector<std::vector<std::pair<int, Weight>>> tree_adj(n);
  using Acc = std::conditional_t<
      library3372::internal::is_integer_v<Weight>,
      std::conditional_t<library3372::internal::is_signed_integer_v<Weight>,
                         __int128, unsigned __int128>,
      Weight>;
  Acc sum = 0;
  for (int id : res.edge_ids) {
    assert(0 <= id && id < m);
    assert(used[id] == 0);
    used[id] = 1;
    const auto& e = edges[id];
    assert(e.u != e.v);
    sum = (Acc)(sum + (Acc)e.w);
    tree_adj[e.u].emplace_back(e.v, e.w);
    tree_adj[e.v].emplace_back(e.u, e.w);
  }
  assert(res.cost == (Weight)sum);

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

  Weight expected = n <= 120 ? naive_prim_msf(n, edges, maximize)
                             : naive_kruskal_msf(n, edges, maximize);
  if constexpr (std::is_floating_point_v<Weight>) {
    if (res.cost == expected) {
      // Handles exact equality including +inf / -inf.
    } else {
      Weight scale = std::max((Weight)1.0,
                              std::max(std::abs(expected), std::abs(res.cost)));
      assert(std::abs(res.cost - expected) <=
             (Weight)128 * std::numeric_limits<Weight>::epsilon() * scale);
    }
  } else if constexpr (library3372::internal::is_floating_point_v<Weight>) {
    if (res.cost != expected) {
      Weight diff = res.cost - expected;
      if (diff < 0) diff = -diff;
      Weight a = expected < 0 ? -expected : expected;
      Weight b = res.cost < 0 ? -res.cost : res.cost;
      Weight scale = a > b ? a : b;
      if (scale < (Weight)1) scale = (Weight)1;
      assert(diff <= (Weight)1e-28 * scale);
    }
  } else {
    assert(res.cost == expected);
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

  // Adding more edges after build_* calls works.
  add(0, 1, 10);
  add(2, 3, -1);
  verify_both(5, edges, g);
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
  // double with -0.0 and large finite values
  {
    Kruskal<double> g_min(4);
    std::vector<RawEdge<double>> min_edges = {
        {0, 1, -0.0},
        {1, 2, 1.5},
        {2, 3, 2.5},
        {0, 2, -1e100},
    };
    for (const auto& e : min_edges) {
      g_min.add_edge(e.u, e.v, e.w);
    }
    verify_result(4, min_edges, g_min.build_min(), false);

    Kruskal<double> g_max(4);
    std::vector<RawEdge<double>> max_edges = {
        {0, 1, -0.0},
        {1, 2, 1.5},
        {2, 3, 1e100},
        {0, 2, 2.5},
    };
    for (const auto& e : max_edges) {
      g_max.add_edge(e.u, e.v, e.w);
    }
    verify_result(4, max_edges, g_max.build_max(), true);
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
    verify_both(4, edges, g);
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

    // Skewed pivot (split == l, r - split2 > len - (len >> 3)) fallback to sort
    {
      Kruskal<double> gd_skew1(dn);
      std::vector<RawEdge<double>> skew1;
      skew1.reserve(dm);
      int step = dm >> 3;
      for (int i = 0; i < dm; ++i) {
        int u = dv(rng);
        int v = dv(rng);
        bool is_sample = (i == 0 || i == step || i == 2 * step ||
                          i == 3 * step || i == 4 * step || i == 5 * step ||
                          i == 6 * step || i == 7 * step || i == dm - 1);
        double w = is_sample ? 0.0 : (double)(1 + (i % 1000));
        assert(gd_skew1.add_edge(u, v, w) == i);
        skew1.push_back({u, v, w});
      }
      verify_both(dn, skew1, gd_skew1);
    }

    // Skewed pivot (split != l, split - l < (len >> 3)) fallback to sort
    {
      Kruskal<double> gd_skew2(dn);
      std::vector<RawEdge<double>> skew2;
      skew2.reserve(dm);
      int step = dm >> 3;
      for (int i = 0; i < dm; ++i) {
        int u = dv(rng);
        int v = dv(rng);
        bool is_sample = (i == 0 || i == step || i == 2 * step ||
                          i == 3 * step || i == 4 * step || i == 5 * step ||
                          i == 6 * step || i == 7 * step || i == dm - 1);
        double w =
            (i < 5) ? -10.0 : (is_sample ? 0.0 : (double)(1 + (i % 500)));
        assert(gd_skew2.add_edge(u, v, w) == i);
        skew2.push_back({u, v, w});
      }
      verify_both(dn, skew2, gd_skew2);
    }
  }

  // Signed overflow guard: valid MSF total with mixed positive/negative weights
  // (Prim traversal order would overflow if accumulated in int).
  {
    Kruskal<int> g_mix(4);
    std::vector<RawEdge<int>> mix_edges = {
        {0, 1, INT_MAX},
        {1, 2, 1},
        {2, 3, -1},
    };
    for (const auto& e : mix_edges) {
      g_mix.add_edge(e.u, e.v, e.w);
    }
    auto res_min = g_mix.build_min();
    assert(res_min.cost == INT_MAX);
    verify_result(4, mix_edges, res_min, false);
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

void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] {
    Kruskal<double> g(2);
    g.add_edge(0, 1, std::numeric_limits<double>::quiet_NaN());
  });
  expect_abort([] {
    Kruskal<double> g(2);
    g.add_edge(0, 1, std::numeric_limits<double>::infinity());
  });
  expect_abort([] {
    Kruskal<double> g(2);
    g.add_edge(0, 1, -std::numeric_limits<double>::infinity());
  });
  expect_abort([] {
    Kruskal<int> g(3);
    g.add_edge(0, 1, INT_MAX);
    g.add_edge(1, 2, 1);
    (void)g.build_min();
  });
  expect_abort([] {
    Kruskal<int> g(3);
    g.add_edge(0, 1, INT_MIN);
    g.add_edge(1, 2, -1);
    (void)g.build_max();
  });
#endif
}

}  // namespace

int main() {
  test_invalid_inputs();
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
