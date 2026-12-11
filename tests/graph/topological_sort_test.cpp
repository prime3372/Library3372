// Repository: Library3372
// File: tests/graph/topological_sort_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/graph/topological_sort_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/graph/topological_sort.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <optional>
#include <random>
#include <utility>
#include <vector>

#include "library3372/internal/test/death_test.hpp"

namespace {

using library3372::TopologicalSort;

// O(V^2 + VE) reference implementation without CSR.
bool naive_is_dag(int n, const std::vector<std::pair<int, int>>& edges) {
  std::vector<std::vector<int>> adj(n);
  std::vector<int> indeg(n, 0);
  for (const auto& [u, v] : edges) {
    adj[u].push_back(v);
    ++indeg[v];
  }
  std::vector<signed char> used(n, 0);
  for (int step = 0; step < n; ++step) {
    int pick = -1;
    for (int i = 0; i < n; ++i) {
      if (used[i] == 0 && indeg[i] == 0) {
        pick = i;
        break;
      }
    }
    if (pick == -1) return false;
    used[pick] = 1;
    for (int v : adj[pick]) {
      --indeg[v];
    }
  }
  return true;
}

void verify_valid_order(int n, const std::vector<std::pair<int, int>>& edges,
                        const std::vector<int>& order) {
  assert((int)order.size() == n);
  std::vector<int> pos(n, -1);
  for (int i = 0; i < n; ++i) {
    int v = order[i];
    assert(0 <= v && v < n);
    assert(pos[v] == -1);
    pos[v] = i;
  }
  for (const auto& [u, v] : edges) {
    assert(pos[u] < pos[v]);
  }
}

void verify(int n, const std::vector<std::pair<int, int>>& edges,
            const TopologicalSort& ts) {
  auto ord = ts.sort();
  bool is_dag = naive_is_dag(n, edges);
  assert(ord.has_value() == is_dag);
  if (ord.has_value()) verify_valid_order(n, edges, *ord);
}

#ifndef NDEBUG
void test_invalid_inputs() {
  library3372::internal::expect_abort([] { TopologicalSort ts(-1); });
  library3372::internal::expect_abort([] { TopologicalSort ts(INT_MIN); });
  library3372::internal::expect_abort([] { TopologicalSort ts(INT_MAX); });

  library3372::internal::expect_abort([] {
    TopologicalSort ts(0);
    ts.add_edge(0, 0);
  });
  library3372::internal::expect_abort([] {
    TopologicalSort ts(3);
    ts.add_edge(-1, 0);
  });
  library3372::internal::expect_abort([] {
    TopologicalSort ts(3);
    ts.add_edge(3, 0);
  });
  library3372::internal::expect_abort([] {
    TopologicalSort ts(3);
    ts.add_edge(0, -1);
  });
  library3372::internal::expect_abort([] {
    TopologicalSort ts(3);
    ts.add_edge(0, 3);
  });
}
#endif

void test_empty_and_single() {
  {
    TopologicalSort ts_default;
    verify(0, {}, ts_default);
    assert(ts_default.sort().has_value());
    assert(ts_default.sort()->empty());
  }
  {
    TopologicalSort ts0(0);
    verify(0, {}, ts0);
  }
  {
    TopologicalSort ts1(1);
    verify(1, {}, ts1);
    assert((*ts1.sort() == std::vector<int>{0}));

    ts1.add_edge(0, 0);
    verify(1, {{0, 0}}, ts1);
    assert(!ts1.sort().has_value());
  }
}

void test_special_graphs() {
  // No edges
  {
    int n = 20;
    TopologicalSort ts(n);
    verify(n, {}, ts);
  }

  // Unique order: reversed chain
  {
    int n = 30;
    TopologicalSort ts(n);
    std::vector<std::pair<int, int>> edges;
    for (int i = n - 1; i > 0; --i) {
      ts.add_edge(i, i - 1);
      edges.emplace_back(i, i - 1);
    }
    verify(n, edges, ts);
  }

  // Parallel edges on DAG
  {
    int n = 10;
    TopologicalSort ts(n);
    std::vector<std::pair<int, int>> edges;
    for (int rep = 0; rep < 5; ++rep) {
      for (int i = 0; i + 1 < n; ++i) {
        ts.add_edge(i, i + 1);
        edges.emplace_back(i, i + 1);
      }
    }
    verify(n, edges, ts);
  }

  // DAG plus disconnected cycle
  {
    int n = 8;
    std::vector<std::pair<int, int>> edges = {{0, 1}, {1, 2}, {2, 3},
                                              {4, 5}, {5, 6}, {6, 4}};
    TopologicalSort ts(n);
    for (auto [u, v] : edges) ts.add_edge(u, v);
    verify(n, edges, ts);
    assert(!ts.sort().has_value());
  }

  // DAG plus self-loop on an isolated vertex
  {
    int n = 6;
    std::vector<std::pair<int, int>> edges = {{0, 1}, {1, 2}, {4, 4}};
    TopologicalSort ts(n);
    for (auto [u, v] : edges) ts.add_edge(u, v);
    verify(n, edges, ts);
    assert(!ts.sort().has_value());
  }

  // Complete DAG (tournament) with shuffled vertex labels
  {
    int n = 25;
    std::vector<int> perm(n);
    std::iota(perm.begin(), perm.end(), 0);
    std::mt19937_64 rng(0x9a3e71b240c58d6fULL);
    std::shuffle(perm.begin(), perm.end(), rng);
    TopologicalSort ts(n);
    std::vector<std::pair<int, int>> edges;
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        ts.add_edge(perm[i], perm[j]);
        edges.emplace_back(perm[i], perm[j]);
      }
    }
    verify(n, edges, ts);
    assert(*ts.sort() == perm);
  }
}

void test_incremental_and_const() {
  int n = 6;
  TopologicalSort ts(n);
  std::vector<std::pair<int, int>> edges;
  const TopologicalSort& cts = ts;

  verify(n, edges, cts);
  std::vector<std::pair<int, int>> to_add = {{4, 2}, {5, 1}, {2, 0}, {1, 0},
                                             {4, 2}, {3, 5}, {0, 4}};
  for (auto [u, v] : to_add) {
    ts.add_edge(u, v);
    edges.emplace_back(u, v);
    verify(n, edges, cts);
  }
}

void test_random() {
  std::mt19937_64 rng(0x1f8b3d72c64a09e5ULL);

  for (int trial = 0; trial < 200; ++trial) {
    int n = (int)(rng() % 50) + 1;
    int max_m = n * (n - 1) / 2;
    int m = max_m == 0 ? 0 : (int)(rng() % (unsigned long long)(max_m * 2 + 1));
    std::vector<int> perm(n);
    std::iota(perm.begin(), perm.end(), 0);
    std::shuffle(perm.begin(), perm.end(), rng);

    TopologicalSort ts(n);
    std::vector<std::pair<int, int>> edges;
    edges.reserve(m);
    for (int i = 0; i < m; ++i) {
      int a = (int)(rng() % (unsigned long long)n);
      int b = (int)(rng() % (unsigned long long)n);
      if (a == b) continue;
      if (a > b) std::swap(a, b);
      ts.add_edge(perm[a], perm[b]);
      edges.emplace_back(perm[a], perm[b]);
    }
    verify(n, edges, ts);
  }

  for (int trial = 0; trial < 200; ++trial) {
    int n = (int)(rng() % 40) + 1;
    int m = (int)(rng() % (unsigned long long)(n * 3 + 1));
    TopologicalSort ts(n);
    std::vector<std::pair<int, int>> edges;
    edges.reserve(m);
    for (int i = 0; i < m; ++i) {
      int u = (int)(rng() % (unsigned long long)n);
      int v = (int)(rng() % (unsigned long long)n);
      ts.add_edge(u, v);
      edges.emplace_back(u, v);
    }
    verify(n, edges, ts);
  }
}

void test_large() {
  {
    int n = 100000;
    TopologicalSort ts(n);
    for (int i = n - 1; i > 0; --i) {
      ts.add_edge(i, i - 1);
    }
    auto ord = ts.sort();
    assert(ord.has_value());
    for (int i = 0; i < n; ++i) {
      assert((*ord)[i] == n - 1 - i);
    }
  }

  {
    int n = 50000;
    int m = 150000;
    std::mt19937_64 rng(0x7c2d9f41e83b605aULL);
    std::vector<int> perm(n);
    std::iota(perm.begin(), perm.end(), 0);
    std::shuffle(perm.begin(), perm.end(), rng);

    TopologicalSort ts(n);
    std::vector<std::pair<int, int>> edges;
    edges.reserve(m);
    for (int i = 0; i < m; ++i) {
      int a = (int)(rng() % (unsigned long long)n);
      int b = (int)(rng() % (unsigned long long)n);
      if (a == b) continue;
      if (a > b) std::swap(a, b);
      ts.add_edge(perm[a], perm[b]);
      edges.emplace_back(perm[a], perm[b]);
    }
    auto ord = ts.sort();
    assert(ord.has_value());
    verify_valid_order(n, edges, *ord);
  }
}

}  // namespace

int main() {
#ifndef NDEBUG
  test_invalid_inputs();
#endif
  test_empty_and_single();
  test_special_graphs();
  test_incremental_and_const();
  test_random();
  test_large();
  return 0;
}
