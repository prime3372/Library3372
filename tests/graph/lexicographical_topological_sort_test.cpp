// Repository: Library3372
// File: tests/graph/lexicographical_topological_sort_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/graph/lexicographical_topological_sort_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/graph/lexicographical_topological_sort.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <functional>
#include <numeric>
#include <optional>
#include <queue>
#include <random>
#include <utility>
#include <vector>

#include "library3372/internal/test/death_test.hpp"

namespace {

using library3372::LexicographicalTopologicalSort;

// O(V^2 + VE) reference implementation without heap, bitset tree, or CSR.
std::optional<std::vector<int>> naive_sort_lex(
    int n, const std::vector<std::pair<int, int>>& edges, bool maximize) {
  std::vector<std::vector<int>> adj(n);
  std::vector<int> indeg(n, 0);
  for (const auto& [u, v] : edges) {
    adj[u].push_back(v);
    ++indeg[v];
  }
  std::vector<signed char> used(n, 0);
  std::vector<int> order;
  order.reserve(n);
  for (int step = 0; step < n; ++step) {
    int pick = -1;
    if (!maximize) {
      for (int i = 0; i < n; ++i) {
        if (used[i] == 0 && indeg[i] == 0) {
          pick = i;
          break;
        }
      }
    } else {
      for (int i = n - 1; i >= 0; --i) {
        if (used[i] == 0 && indeg[i] == 0) {
          pick = i;
          break;
        }
      }
    }
    if (pick == -1) return std::nullopt;
    used[pick] = 1;
    order.push_back(pick);
    for (int v : adj[pick]) {
      --indeg[v];
    }
  }
  return order;
}

// O(V log V + E) reference implementation using std::priority_queue for larger
// graphs (including bitset tree depth boundaries n > 4096).
template <typename Compare>
std::optional<std::vector<int>> ref_sort_lex_impl(
    int n, const std::vector<std::pair<int, int>>& edges) {
  std::vector<std::vector<int>> adj(n);
  std::vector<int> indeg(n, 0);
  for (const auto& [u, v] : edges) {
    adj[u].push_back(v);
    ++indeg[v];
  }
  std::priority_queue<int, std::vector<int>, Compare> pq;
  for (int i = 0; i < n; ++i) {
    if (indeg[i] == 0) pq.push(i);
  }
  std::vector<int> order;
  order.reserve(n);
  while (!pq.empty()) {
    int u = pq.top();
    pq.pop();
    order.push_back(u);
    for (int v : adj[u]) {
      if (--indeg[v] == 0) pq.push(v);
    }
  }
  if ((int)order.size() != n) return std::nullopt;
  return order;
}

std::optional<std::vector<int>> ref_sort_lex(
    int n, const std::vector<std::pair<int, int>>& edges, bool maximize) {
  if (maximize) return ref_sort_lex_impl<std::less<int>>(n, edges);
  return ref_sort_lex_impl<std::greater<int>>(n, edges);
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

void verify_all(int n, const std::vector<std::pair<int, int>>& edges,
                const LexicographicalTopologicalSort& ts) {
  auto ord_min = ts.sort_min();
  auto ord_max = ts.sort_max();

  auto exp_min = naive_sort_lex(n, edges, false);
  auto exp_max = naive_sort_lex(n, edges, true);

  assert(ord_min == exp_min);
  assert(ord_max == exp_max);
  if (ord_min.has_value()) {
    verify_valid_order(n, edges, *ord_min);
    verify_valid_order(n, edges, *ord_max);
  }
}

void verify_against_all_permutations(
    int n, const std::vector<std::pair<int, int>>& edges,
    const LexicographicalTopologicalSort& ts) {
  std::vector<int> perm(n);
  std::iota(perm.begin(), perm.end(), 0);
  std::optional<std::vector<int>> first_valid;
  std::optional<std::vector<int>> last_valid;
  std::vector<int> pos(n);
  do {
    for (int i = 0; i < n; ++i) pos[perm[i]] = i;
    bool ok = true;
    for (const auto& [u, v] : edges) {
      if (pos[u] >= pos[v]) {
        ok = false;
        break;
      }
    }
    if (ok) {
      if (!first_valid.has_value()) first_valid = perm;
      last_valid = perm;
    }
  } while (std::next_permutation(perm.begin(), perm.end()));

  assert(ts.sort_min() == first_valid);
  assert(ts.sort_max() == last_valid);
}

#ifndef NDEBUG
void test_invalid_inputs() {
  library3372::internal::expect_abort(
      [] { LexicographicalTopologicalSort ts(-1); });
  library3372::internal::expect_abort(
      [] { LexicographicalTopologicalSort ts(INT_MIN); });
  library3372::internal::expect_abort(
      [] { LexicographicalTopologicalSort ts(INT_MAX); });

  library3372::internal::expect_abort([] {
    LexicographicalTopologicalSort ts(0);
    ts.add_edge(0, 0);
  });
  library3372::internal::expect_abort([] {
    LexicographicalTopologicalSort ts(3);
    ts.add_edge(-1, 0);
  });
  library3372::internal::expect_abort([] {
    LexicographicalTopologicalSort ts(3);
    ts.add_edge(3, 0);
  });
  library3372::internal::expect_abort([] {
    LexicographicalTopologicalSort ts(3);
    ts.add_edge(0, -1);
  });
  library3372::internal::expect_abort([] {
    LexicographicalTopologicalSort ts(3);
    ts.add_edge(0, 3);
  });
}
#endif

void test_empty_and_single() {
  {
    LexicographicalTopologicalSort ts_default;
    verify_all(0, {}, ts_default);
    assert(ts_default.sort_min().has_value());
    assert(ts_default.sort_min()->empty());
    assert(ts_default.sort_max().has_value());
    assert(ts_default.sort_max()->empty());
  }
  {
    LexicographicalTopologicalSort ts0(0);
    verify_all(0, {}, ts0);
  }
  {
    LexicographicalTopologicalSort ts1(1);
    verify_all(1, {}, ts1);
    assert((*ts1.sort_min() == std::vector<int>{0}));
    assert((*ts1.sort_max() == std::vector<int>{0}));

    ts1.add_edge(0, 0);
    verify_all(1, {{0, 0}}, ts1);
    assert(!ts1.sort_min().has_value());
    assert(!ts1.sort_max().has_value());
  }
}

void test_small_permutations() {
  std::mt19937_64 rng(0x52c4a891d7e30f1bULL);
  for (int n = 1; n <= 6; ++n) {
    for (int trial = 0; trial < 40; ++trial) {
      int m = (int)(rng() % (unsigned long long)(n * n + 1));
      LexicographicalTopologicalSort ts(n);
      std::vector<std::pair<int, int>> edges;
      edges.reserve(m);
      for (int i = 0; i < m; ++i) {
        int u = (int)(rng() % (unsigned long long)n);
        int v = (int)(rng() % (unsigned long long)n);
        ts.add_edge(u, v);
        edges.emplace_back(u, v);
      }
      verify_against_all_permutations(n, edges, ts);
    }
  }
}

void test_special_graphs() {
  // No edges
  {
    int n = 20;
    LexicographicalTopologicalSort ts(n);
    verify_all(n, {}, ts);
  }

  // Unique order: reversed chain
  {
    int n = 30;
    LexicographicalTopologicalSort ts(n);
    std::vector<std::pair<int, int>> edges;
    for (int i = n - 1; i > 0; --i) {
      ts.add_edge(i, i - 1);
      edges.emplace_back(i, i - 1);
    }
    verify_all(n, edges, ts);
    assert(*ts.sort_min() == *ts.sort_max());
  }

  // Parallel edges on DAG
  {
    int n = 10;
    LexicographicalTopologicalSort ts(n);
    std::vector<std::pair<int, int>> edges;
    for (int rep = 0; rep < 5; ++rep) {
      for (int i = 0; i + 1 < n; ++i) {
        ts.add_edge(i, i + 1);
        edges.emplace_back(i, i + 1);
      }
    }
    verify_all(n, edges, ts);
  }

  // DAG plus disconnected cycle
  {
    int n = 8;
    std::vector<std::pair<int, int>> edges = {{0, 1}, {1, 2}, {2, 3},
                                              {4, 5}, {5, 6}, {6, 4}};
    LexicographicalTopologicalSort ts(n);
    for (auto [u, v] : edges) ts.add_edge(u, v);
    verify_all(n, edges, ts);
  }

  // DAG plus self-loop on an isolated vertex
  {
    int n = 6;
    std::vector<std::pair<int, int>> edges = {{0, 1}, {1, 2}, {4, 4}};
    LexicographicalTopologicalSort ts(n);
    for (auto [u, v] : edges) ts.add_edge(u, v);
    verify_all(n, edges, ts);
  }

  // 64-ary bitset tree depth boundaries (64^1 and 64^2) and empty-tree
  // fast-path transitions.
  {
    std::mt19937_64 rng(0x4b7e21d9c3a850f2ULL);
    for (int n : {63, 64, 65, 128, 4095, 4096, 4097}) {
      std::vector<int> perm(n);
      std::iota(perm.begin(), perm.end(), 0);
      std::shuffle(perm.begin(), perm.end(), rng);

      LexicographicalTopologicalSort ts(n);
      std::vector<std::pair<int, int>> edges;
      int split = n / 3;
      for (int i = 0; i < split; ++i) {
        ts.add_edge(perm[i], perm[i + 1]);
        edges.emplace_back(perm[i], perm[i + 1]);
      }
      for (int i = split + 1; i < n; ++i) {
        int p = split + (int)(rng() % (unsigned long long)(i - split));
        ts.add_edge(perm[p], perm[i]);
        edges.emplace_back(perm[p], perm[i]);
      }
      if (n <= 128) {
        verify_all(n, edges, ts);
      } else {
        auto ord_min = ts.sort_min();
        auto ord_max = ts.sort_max();
        auto exp_min = ref_sort_lex(n, edges, false);
        auto exp_max = ref_sort_lex(n, edges, true);
        assert(ord_min == exp_min);
        assert(ord_max == exp_max);
        assert(ord_min.has_value());
        verify_valid_order(n, edges, *ord_min);
        verify_valid_order(n, edges, *ord_max);
      }
    }
  }
}

void test_incremental_and_const() {
  int n = 6;
  LexicographicalTopologicalSort ts(n);
  std::vector<std::pair<int, int>> edges;
  const LexicographicalTopologicalSort& cts = ts;

  verify_all(n, edges, cts);
  std::vector<std::pair<int, int>> to_add = {{4, 2}, {5, 1}, {2, 0}, {1, 0},
                                             {4, 2}, {3, 5}, {0, 4}};
  for (auto [u, v] : to_add) {
    ts.add_edge(u, v);
    edges.emplace_back(u, v);
    verify_all(n, edges, cts);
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

    LexicographicalTopologicalSort ts(n);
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
    verify_all(n, edges, ts);
  }

  for (int trial = 0; trial < 200; ++trial) {
    int n = (int)(rng() % 40) + 1;
    int m = (int)(rng() % (unsigned long long)(n * 3 + 1));
    LexicographicalTopologicalSort ts(n);
    std::vector<std::pair<int, int>> edges;
    edges.reserve(m);
    for (int i = 0; i < m; ++i) {
      int u = (int)(rng() % (unsigned long long)n);
      int v = (int)(rng() % (unsigned long long)n);
      ts.add_edge(u, v);
      edges.emplace_back(u, v);
    }
    verify_all(n, edges, ts);
  }
}

void test_large() {
  {
    int n = 100000;
    LexicographicalTopologicalSort ts(n);
    for (int i = n - 1; i > 0; --i) {
      ts.add_edge(i, i - 1);
    }
    auto ord_min = ts.sort_min();
    auto ord_max = ts.sort_max();
    assert(ord_min.has_value());
    assert(ord_min == ord_max);
    for (int i = 0; i < n; ++i) {
      assert((*ord_min)[i] == n - 1 - i);
    }
  }

  {
    int n = 50000;
    int m = 150000;
    std::mt19937_64 rng(0x7c2d9f41e83b605aULL);
    std::vector<int> perm(n);
    std::iota(perm.begin(), perm.end(), 0);
    std::shuffle(perm.begin(), perm.end(), rng);

    LexicographicalTopologicalSort ts(n);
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
    auto ord_min = ts.sort_min();
    auto ord_max = ts.sort_max();
    auto exp_min = ref_sort_lex(n, edges, false);
    auto exp_max = ref_sort_lex(n, edges, true);
    assert(ord_min == exp_min);
    assert(ord_max == exp_max);
    assert(ord_min.has_value());
    verify_valid_order(n, edges, *ord_min);
    verify_valid_order(n, edges, *ord_max);
  }
}

}  // namespace

int main() {
#ifndef NDEBUG
  test_invalid_inputs();
#endif
  test_empty_and_single();
  test_small_permutations();
  test_special_graphs();
  test_incremental_and_const();
  test_random();
  test_large();
  return 0;
}
