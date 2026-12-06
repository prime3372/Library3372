// Repository: Library3372
// File: tests/graph/cycle_detection_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/graph/cycle_detection_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/graph/cycle_detection.hpp"

#include <cassert>
#include <queue>
#include <random>
#include <utility>
#include <vector>

namespace {

using library3372::CycleDetection;

bool naive_has_directed_cycle(int n,
                              const std::vector<std::pair<int, int>>& edges) {
  // Kahn's topological sort algorithm
  std::vector<std::vector<int>> adj(n);
  std::vector<int> indeg(n, 0);
  for (const auto& [u, v] : edges) {
    adj[u].push_back(v);
    ++indeg[v];
  }
  std::queue<int> q;
  for (int i = 0; i < n; ++i) {
    if (indeg[i] == 0) q.push(i);
  }
  int visited = 0;
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    ++visited;
    for (int v : adj[u]) {
      if (--indeg[v] == 0) q.push(v);
    }
  }
  return visited < n;
}

bool naive_has_undirected_cycle(int n,
                                const std::vector<std::pair<int, int>>& edges) {
  std::vector<int> parent(n);
  for (int i = 0; i < n; ++i) {
    parent[i] = i;
  }
  auto find_root = [&](auto& self, int x) -> int {
    return parent[x] == x ? x : parent[x] = self(self, parent[x]);
  };
  for (const auto& [u, v] : edges) {
    int ru = find_root(find_root, u);
    int rv = find_root(find_root, v);
    if (ru == rv) return true;
    parent[ru] = rv;
  }
  return false;
}

template <bool is_directed>
void verify_cycle(int n, const std::vector<std::pair<int, int>>& edges,
                  const CycleDetection<is_directed>& g) {
  auto res = g.detect();
  bool expected_cycle = is_directed ? naive_has_directed_cycle(n, edges)
                                    : naive_has_undirected_cycle(n, edges);
  assert(res.has_value() == expected_cycle);
  if (!res) return;

  const auto& cycle = *res;
  assert(cycle.len >= 1);
  assert((int)cycle.vertices.size() == cycle.len);
  assert((int)cycle.edges.size() == cycle.len);

  int m = (int)edges.size();
  std::vector<signed char> used_v(n, 0);
  std::vector<signed char> used_e(m, 0);
  for (int i = 0; i < cycle.len; ++i) {
    int u = cycle.vertices[i];
    int v = cycle.vertices[(i + 1) % cycle.len];
    int e = cycle.edges[i];

    assert(0 <= u && u < n);
    assert(0 <= e && e < m);
    assert(used_v[u] == 0);
    assert(used_e[e] == 0);
    used_v[u] = 1;
    used_e[e] = 1;

    auto [eu, ev] = edges[e];
    if constexpr (is_directed) {
      assert(eu == u && ev == v);
    } else {
      assert((eu == u && ev == v) || (eu == v && ev == u));
    }
  }
}

void test_empty_and_small() {
  {
    CycleDetection<true> gd_def;
    CycleDetection<false> gu_def;
    assert(!gd_def.detect().has_value());
    assert(!gu_def.detect().has_value());

    CycleDetection<true> gd0(0);
    CycleDetection<false> gu0(0);
    assert(!gd0.detect().has_value());
    assert(!gu0.detect().has_value());
  }

  // Single vertex, no edges, then self-loop, then extra self-loop
  {
    CycleDetection<true> gd(1);
    CycleDetection<false> gu(1);
    verify_cycle(1, {}, gd);
    verify_cycle(1, {}, gu);

    assert(gd.add_edge(0, 0) == 0);
    assert(gu.add_edge(0, 0) == 0);
    verify_cycle(1, {{0, 0}}, gd);
    verify_cycle(1, {{0, 0}}, gu);

    assert(gd.add_edge(0, 0) == 1);
    assert(gu.add_edge(0, 0) == 1);
    verify_cycle(1, {{0, 0}, {0, 0}}, gd);
    verify_cycle(1, {{0, 0}, {0, 0}}, gu);
  }

  // Two vertices: parallel edges vs opposite edges
  {
    CycleDetection<true> gd(2);
    CycleDetection<false> gu(2);
    std::vector<std::pair<int, int>> edges = {{0, 1}, {0, 1}};
    for (int i = 0; i < (int)edges.size(); ++i) {
      assert(gd.add_edge(edges[i].first, edges[i].second) == i);
      assert(gu.add_edge(edges[i].first, edges[i].second) == i);
    }
    // Directed parallel edges do not form a cycle; undirected ones do.
    verify_cycle(2, edges, gd);
    verify_cycle(2, edges, gu);

    assert(gd.add_edge(1, 0) == 2);
    edges.emplace_back(1, 0);
    verify_cycle(2, edges, gd);
  }
}

void test_dag_and_tree() {
  // Diamond DAG: acyclic as directed, cyclic as undirected
  {
    CycleDetection<true> gd(4);
    CycleDetection<false> gu(4);
    std::vector<std::pair<int, int>> edges = {
        {0, 1}, {0, 2}, {1, 3}, {2, 3}, {0, 3}};
    for (auto [u, v] : edges) {
      gd.add_edge(u, v);
      gu.add_edge(u, v);
    }
    verify_cycle(4, edges, gd);
    verify_cycle(4, edges, gu);
  }

  // Disconnected forest + cycle in later component
  {
    CycleDetection<true> gd(6);
    CycleDetection<false> gu(6);
    std::vector<std::pair<int, int>> edges = {
        {0, 1}, {1, 2}, {3, 4}, {4, 5}, {5, 3}};
    for (auto [u, v] : edges) {
      gd.add_edge(u, v);
      gu.add_edge(u, v);
    }
    verify_cycle(6, edges, gd);
    verify_cycle(6, edges, gu);
  }

  // Self-loop placed after many acyclic edges
  {
    CycleDetection<true> gd(5);
    CycleDetection<false> gu(5);
    std::vector<std::pair<int, int>> edges = {
        {0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 4}};
    for (auto [u, v] : edges) {
      gd.add_edge(u, v);
      gu.add_edge(u, v);
    }
    verify_cycle(5, edges, gd);
    verify_cycle(5, edges, gu);
  }
}

template <bool is_directed> void test_incremental_and_copy_move() {
  CycleDetection<is_directed> g(5);
  std::vector<std::pair<int, int>> edges = {{0, 1}, {1, 2}, {3, 4}};
  for (int i = 0; i < (int)edges.size(); ++i) {
    assert(g.add_edge(edges[i].first, edges[i].second) == i);
  }
  verify_cycle(5, edges, g);

  CycleDetection<is_directed> copy_g(g);
  CycleDetection<is_directed> assign_g;
  assign_g = g;
  CycleDetection<is_directed>& self_ref = assign_g;
  assign_g = self_ref;
  verify_cycle(5, edges, copy_g);
  verify_cycle(5, edges, assign_g);

  // Add closing edge to original; copies must stay acyclic.
  assert(g.add_edge(2, 0) == 3);
  edges.emplace_back(2, 0);
  verify_cycle(5, edges, g);
  verify_cycle(5, {{0, 1}, {1, 2}, {3, 4}}, copy_g);
  verify_cycle(5, {{0, 1}, {1, 2}, {3, 4}}, assign_g);

  CycleDetection<is_directed> moved_g(std::move(g));
  verify_cycle(5, edges, moved_g);
  CycleDetection<is_directed> move_assign_g;
  move_assign_g = std::move(moved_g);
  verify_cycle(5, edges, move_assign_g);

  CycleDetection<is_directed>& move_self_ref = move_assign_g;
  move_assign_g = std::move(move_self_ref);
  move_assign_g = copy_g;
  verify_cycle(5, {{0, 1}, {1, 2}, {3, 4}}, move_assign_g);

  moved_g = CycleDetection<is_directed>(2);
  assert(moved_g.add_edge(0, 1) == 0);
  assert(moved_g.add_edge(1, 0) == 1);
  verify_cycle(2, {{0, 1}, {1, 0}}, moved_g);
}

void test_large_graphs() {
  constexpr int n = 100000;
  // Long path (acyclic)
  {
    CycleDetection<true> gd(n);
    CycleDetection<false> gu(n);
    for (int i = 0; i + 1 < n; ++i) {
      gd.add_edge(i, i + 1);
      gu.add_edge(i, i + 1);
    }
    assert(!gd.detect().has_value());
    assert(!gu.detect().has_value());
  }

  // Long reverse path (acyclic)
  {
    CycleDetection<true> gd(n);
    CycleDetection<false> gu(n);
    for (int i = n - 1; i > 0; --i) {
      gd.add_edge(i, i - 1);
      gu.add_edge(i, i - 1);
    }
    assert(!gd.detect().has_value());
    assert(!gu.detect().has_value());
  }

  // Single large cycle
  {
    CycleDetection<true> gd(n);
    CycleDetection<false> gu(n);
    std::vector<std::pair<int, int>> edges;
    edges.reserve(n);
    for (int i = 0; i < n; ++i) {
      int v = (i + 1) % n;
      gd.add_edge(i, v);
      gu.add_edge(i, v);
      edges.emplace_back(i, v);
    }
    auto res_d = gd.detect();
    auto res_u = gu.detect();
    assert(res_d.has_value() && res_d->len == n);
    assert(res_u.has_value() && res_u->len == n);
    verify_cycle(n, edges, gd);
    verify_cycle(n, edges, gu);
  }
}

template <bool is_directed>
void test_random(std::mt19937_64& rng, int n, int m, bool allow_self_loop) {
  CycleDetection<is_directed> g(n);
  std::vector<std::pair<int, int>> edges;
  edges.reserve(m);
  std::uniform_int_distribution<int> vdist(0, n - 1);
  for (int i = 0; i < m; ++i) {
    int u = vdist(rng);
    int v = vdist(rng);
    if (!allow_self_loop && n > 1) {
      while (u == v) v = vdist(rng);
    }
    assert(g.add_edge(u, v) == i);
    edges.emplace_back(u, v);
  }
  verify_cycle(n, edges, g);
}

}  // namespace

int main() {
  test_empty_and_small();
  test_dag_and_tree();
  test_incremental_and_copy_move<true>();
  test_incremental_and_copy_move<false>();
  test_large_graphs();

  std::mt19937_64 rng(0x9e3779b97f4a7c15ULL);
  for (int n : {1, 2, 3, 5, 10, 30, 80, 150}) {
    for (int m : {0, 1, n / 2, n, 2 * n, 4 * n}) {
      for (int trial = 0; trial < 4; ++trial) {
        bool allow_self_loop = (trial % 2 == 0);
        test_random<true>(rng, n, m, allow_self_loop);
        test_random<false>(rng, n, m, allow_self_loop);
      }
    }
  }
  return 0;
}
