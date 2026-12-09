// Repository: Library3372
// File: tests/graph/max_flow_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/graph/max_flow_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/graph/max_flow.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <queue>
#include <random>
#include <type_traits>
#include <utility>
#include <vector>

#include "library3372/internal/test/death_test.hpp"

namespace {

using library3372::MaxFlow;

template <typename T>
concept CanInstantiateMaxFlow = requires { typename MaxFlow<T>; };

template <typename Cap> class NaiveMaxFlow {
 public:
  explicit NaiveMaxFlow(int n) : g_(n) {}

  int add_edge(int from, int to, Cap cap) {
    int m = (int)pos_.size();
    int from_id = (int)g_[from].size();
    int to_id = (int)g_[to].size();
    if (from == to) ++to_id;
    pos_.emplace_back(from, from_id);
    g_[from].push_back({to, to_id, cap});
    g_[to].push_back({from, from_id, 0});
    return m;
  }

  typename MaxFlow<Cap>::Edge get_edge(int i) const {
    const auto& e = g_[pos_[i].first][pos_[i].second];
    const auto& re = g_[e.to][e.rev];
    return {pos_[i].first, e.to, (Cap)(e.cap + re.cap), re.cap};
  }

  Cap flow(int s, int t) {
    int n = (int)g_.size();
    for (int i = 0; i < (int)pos_.size(); ++i) {
      auto [u, idx] = pos_[i];
      auto& e = g_[u][idx];
      auto& re = g_[e.to][e.rev];
      Cap total_cap = (Cap)(e.cap + re.cap);
      e.cap = total_cap;
      re.cap = 0;
    }
    Cap total = 0;
    while (true) {
      std::vector<int> pv(n, -1);
      std::vector<int> pe(n, -1);
      std::queue<int> q;
      pv[s] = s;
      q.push(s);
      while (!q.empty() && pv[t] == -1) {
        int v = q.front();
        q.pop();
        for (int i = 0; i < (int)g_[v].size(); ++i) {
          const auto& e = g_[v][i];
          if (e.cap > 0 && pv[e.to] == -1) {
            pv[e.to] = v;
            pe[e.to] = i;
            q.push(e.to);
          }
        }
      }
      if (pv[t] == -1) break;
      Cap add = std::numeric_limits<Cap>::max();
      for (int v = t; v != s; v = pv[v]) {
        Cap c = g_[pv[v]][pe[v]].cap;
        if (c < add) add = c;
      }
      for (int v = t; v != s; v = pv[v]) {
        auto& e = g_[pv[v]][pe[v]];
        e.cap = (Cap)(e.cap - add);
        g_[v][e.rev].cap = (Cap)(g_[v][e.rev].cap + add);
      }
      total = (Cap)(total + add);
    }
    return total;
  }

  std::vector<bool> min_cut(int s, int t) const {
    int n = (int)g_.size();
    std::vector<bool> vis(n, false);
    std::queue<int> q;
    vis[s] = true;
    q.push(s);
    while (!q.empty()) {
      int v = q.front();
      q.pop();
      for (const auto& e : g_[v]) {
        if (e.cap > 0 && !vis[e.to]) {
          vis[e.to] = true;
          q.push(e.to);
        }
      }
    }
    assert(!vis[t]);
    return vis;
  }

 private:
  struct RawEdge {
    int to;
    int rev;
    Cap cap;
  };
  std::vector<std::pair<int, int>> pos_;
  std::vector<std::vector<RawEdge>> g_;
};

template <typename Cap>
void assert_edge_eq(const typename MaxFlow<Cap>::Edge& lhs,
                    const typename MaxFlow<Cap>::Edge& rhs) {
  assert(lhs.from == rhs.from);
  assert(lhs.to == rhs.to);
  assert(lhs.cap == rhs.cap);
  assert(lhs.flow == rhs.flow);
}

template <typename Cap>
void verify_flow_and_cut(
    int n, int s, int t,
    const std::vector<std::pair<std::pair<int, int>, Cap>>& added,
    const MaxFlow<Cap>& mf, Cap total_flow) {
  auto all_edges = mf.edges();
  int m = (int)added.size();
  assert((int)all_edges.size() == m);

  std::vector<Cap> in_flow(n, 0);
  std::vector<Cap> out_flow(n, 0);
  for (int i = 0; i < m; ++i) {
    auto e = mf.get_edge(i);
    assert_edge_eq<Cap>(e, all_edges[i]);
    assert(e.from == added[i].first.first);
    assert(e.to == added[i].first.second);
    assert(e.cap == added[i].second);
    assert(e.flow >= 0 && e.flow <= e.cap);
    if (e.from != e.to) {
      out_flow[e.from] = (Cap)(out_flow[e.from] + e.flow);
      in_flow[e.to] = (Cap)(in_flow[e.to] + e.flow);
    }
  }

  for (int v = 0; v < n; ++v) {
    if (v == s) {
      assert(out_flow[v] >= in_flow[v]);
      assert((Cap)(out_flow[v] - in_flow[v]) == total_flow);
    } else if (v == t) {
      assert(in_flow[v] >= out_flow[v]);
      assert((Cap)(in_flow[v] - out_flow[v]) == total_flow);
    } else {
      assert(in_flow[v] == out_flow[v]);
    }
  }

  auto cut = mf.min_cut(s, t);
  assert((int)cut.size() == n);
  assert(cut[s]);
  assert(!cut[t]);
  Cap cut_cap = 0;
  for (const auto& e : all_edges) {
    if (cut[e.from] && !cut[e.to]) {
      assert(e.flow == e.cap);
      cut_cap = (Cap)(cut_cap + e.cap);
    } else if (!cut[e.from] && cut[e.to]) {
      assert(e.flow == 0);
    }
  }
  assert(cut_cap == total_flow);
}

void test_type_constraints() {
  static_assert(CanInstantiateMaxFlow<int>);
  static_assert(CanInstantiateMaxFlow<long long>);
  static_assert(CanInstantiateMaxFlow<__int128>);
  static_assert(CanInstantiateMaxFlow<unsigned __int128>);
  static_assert(!CanInstantiateMaxFlow<bool>);
  static_assert(!CanInstantiateMaxFlow<double>);
  static_assert(!CanInstantiateMaxFlow<const int>);
  static_assert(!CanInstantiateMaxFlow<volatile long long>);
}

template <typename Cap> void test_integer_type() {
  MaxFlow<Cap> mf(4);
  NaiveMaxFlow<Cap> naive(4);
  std::vector<std::pair<std::pair<int, int>, Cap>> added = {
      {{0, 1}, (Cap)3}, {{0, 2}, (Cap)2}, {{1, 2}, (Cap)1},
      {{1, 3}, (Cap)2}, {{2, 3}, (Cap)3},
  };
  for (int i = 0; i < (int)added.size(); ++i) {
    const auto& [uv, cap] = added[i];
    assert(mf.add_edge(uv.first, uv.second, cap) == i);
    assert(naive.add_edge(uv.first, uv.second, cap) == i);
  }

  Cap f = mf.flow(0, 3);
  Cap nf = naive.flow(0, 3);
  assert(f == nf);
  verify_flow_and_cut(4, 0, 3, added, mf, f);
  assert(mf.flow(0, 3) == f);
}

void test_all_integer_types() {
  test_integer_type<char>();
  test_integer_type<signed char>();
  test_integer_type<unsigned char>();
  test_integer_type<wchar_t>();
  test_integer_type<char8_t>();
  test_integer_type<char16_t>();
  test_integer_type<char32_t>();
  test_integer_type<short>();
  test_integer_type<unsigned short>();
  test_integer_type<int>();
  test_integer_type<unsigned int>();
  test_integer_type<long>();
  test_integer_type<unsigned long>();
  test_integer_type<long long>();
  test_integer_type<unsigned long long>();
  test_integer_type<__int128>();
  test_integer_type<unsigned __int128>();
}

void test_empty_and_single() {
  MaxFlow<int> mf_default;
  assert(mf_default.edges().empty());

  MaxFlow<int> mf0(0);
  assert(mf0.edges().empty());

  MaxFlow<int> mf1(1);
  assert(mf1.add_edge(0, 0, 10) == 0);
  assert(mf1.add_edge(0, 0, 0) == 1);
  auto es = mf1.edges();
  assert(es.size() == 2);
  assert_edge_eq<int>(es[0], {0, 0, 10, 0});
  assert_edge_eq<int>(es[1], {0, 0, 0, 0});
}

void test_multiple_calls() {
  // General-capacity graph: repeated same-(s, t) calls and different-(s, t)
  // calls with capacity reset.
  {
    MaxFlow<long long> mf(4);
    NaiveMaxFlow<long long> naive(4);
    std::vector<std::pair<std::pair<int, int>, long long>> added = {
        {{0, 1}, 10}, {{1, 3}, 5}, {{0, 2}, 4}, {{2, 3}, 10}, {{1, 2}, 3}};
    for (int i = 0; i < (int)added.size(); ++i) {
      assert(mf.add_edge(added[i].first.first, added[i].first.second,
                         added[i].second) == i);
      assert(naive.add_edge(added[i].first.first, added[i].first.second,
                            added[i].second) == i);
    }

    // Before calling flow, edges have zero flow.
    assert((int)mf.edges().size() == (int)added.size());
    for (int i = 0; i < (int)added.size(); ++i) {
      assert(mf.get_edge(i).flow == 0);
    }

    for (auto [s, t] : std::vector<std::pair<int, int>>{
             {0, 3}, {0, 3}, {1, 3}, {3, 0}, {0, 3}}) {
      long long f = mf.flow(s, t);
      long long nf = naive.flow(s, t);
      assert(f == nf);
      verify_flow_and_cut(4, s, t, added, mf, f);
      // Repeated call returns cached max flow without altering edges or cut.
      assert(mf.flow(s, t) == f);
      verify_flow_and_cut(4, s, t, added, mf, f);
    }
  }

  // Unit-capacity graph: repeated same-(s, t) calls and different-(s, t)
  // calls with capacity reset (including self-loops and zero-capacity edges).
  {
    MaxFlow<int> mf(4);
    NaiveMaxFlow<int> naive(4);
    std::vector<std::pair<std::pair<int, int>, int>> added = {
        {{0, 1}, 1}, {{0, 2}, 1}, {{1, 3}, 1}, {{2, 3}, 1},
        {{1, 2}, 1}, {{0, 0}, 1}, {{2, 1}, 0}, {{3, 0}, 1}};
    for (const auto& [uv, c] : added) {
      mf.add_edge(uv.first, uv.second, c);
      naive.add_edge(uv.first, uv.second, c);
    }

    for (auto [s, t] :
         std::vector<std::pair<int, int>>{{0, 3}, {1, 3}, {3, 0}, {0, 3}}) {
      int f = mf.flow(s, t);
      int nf = naive.flow(s, t);
      assert(f == nf);
      verify_flow_and_cut(4, s, t, added, mf, f);
      assert(mf.flow(s, t) == f);
    }
  }
}

void test_special_and_boundary_cases() {
  // Disconnected s and t.
  {
    MaxFlow<int> mf(4);
    NaiveMaxFlow<int> naive(4);
    mf.add_edge(0, 1, 100);
    naive.add_edge(0, 1, 100);
    mf.add_edge(2, 3, 100);
    naive.add_edge(2, 3, 100);
    assert(mf.flow(0, 3) == naive.flow(0, 3));
    assert(mf.min_cut(0, 3) == naive.min_cut(0, 3));
    assert(mf.flow(0, 3) == 0);
    assert(mf.min_cut(0, 3) == naive.min_cut(0, 3));
  }

  // Unit-capacity graph at small integer type limit (signed char max = 127).
  {
    MaxFlow<signed char> mf(2);
    for (int i = 0; i < 127; ++i) {
      mf.add_edge(0, 1, 1);
    }
    assert(mf.flow(0, 1) == 127);
    auto cut = mf.min_cut(0, 1);
    assert(cut[0] && !cut[1]);
  }

  // Self-loops, zero-capacity edges, and parallel edges.
  {
    MaxFlow<int> mf(3);
    NaiveMaxFlow<int> naive(3);
    std::vector<std::pair<std::pair<int, int>, int>> added = {
        {{0, 0}, 50}, {{0, 1}, 0}, {{0, 1}, 3},  {{0, 1}, 4},
        {{1, 1}, 20}, {{1, 2}, 5}, {{1, 2}, 10}, {{2, 0}, 7}};
    for (const auto& [uv, c] : added) {
      mf.add_edge(uv.first, uv.second, c);
      naive.add_edge(uv.first, uv.second, c);
    }
    int ans = mf.flow(0, 2);
    assert(ans == naive.flow(0, 2));
    verify_flow_and_cut(3, 0, 2, added, mf, ans);
    assert(mf.get_edge(0).flow == 0);
    assert(mf.get_edge(1).flow == 0);
    assert(mf.get_edge(4).flow == 0);
  }

  // Long path graph.
  {
    constexpr int n = 10000;
    MaxFlow<int> mf(n);
    for (int i = 0; i + 1 < n; ++i) {
      mf.add_edge(i, i + 1, 1000000000);
    }
    assert(mf.flow(0, n - 1) == 1000000000);
    auto cut = mf.min_cut(0, n - 1);
    assert(cut[0] && !cut[n - 1]);
  }

  // Dinic worst-case graph triggering fallback and trapped excess return.
  {
    constexpr int k = 30;
    constexpr int chain_len = 30;
    constexpr int p = 30;
    constexpr int inf = 1000000000;
    int n = 2 * k + chain_len + 3;
    int s = 0;
    int dead = n - 2;
    int t = n - 1;
    int x_base = 1;
    int c_base = 1 + k;
    int y_base = 1 + k + chain_len;

    MaxFlow<int> mf(n);
    std::vector<std::pair<std::pair<int, int>, int>> added;
    auto push_e = [&](int u, int v, int c) {
      mf.add_edge(u, v, c);
      added.push_back({{u, v}, c});
    };

    for (int r = 0; r < k; ++r) {
      push_e(s, x_base + r, p);
    }
    for (int r = 1; r < k; ++r) {
      push_e(x_base + r, x_base + r - 1, inf);
    }
    push_e(x_base, c_base, inf);
    for (int i = 0; i + 1 < chain_len; ++i) {
      push_e(c_base + i, c_base + i + 1, inf);
    }
    push_e(c_base + chain_len - 1, y_base, inf);
    for (int r = 0; r + 1 < k; ++r) {
      push_e(y_base + r, y_base + r + 1, inf);
    }
    for (int r = 0; r < k; ++r) {
      for (int j = 0; j < p; ++j) {
        push_e(y_base + r, t, 1);
      }
    }
    // Dead-end branch with tiny sink capacity and self-loop to exercise Phase 2.
    push_e(s, dead, inf);
    push_e(dead, t, 1);
    push_e(c_base, c_base, inf);

    int f = mf.flow(s, t);
    assert(f == k * p + 1);
    verify_flow_and_cut(n, s, t, added, mf, f);
    assert(mf.flow(s, t) == f);
  }

  // Dinic -> HLPP fallback hitting numeric_limits<Cap>::max() after switching,
  // plus gap relabeling of multiple higher-level vertices.
  {
    constexpr int k = 30;
    constexpr int chain_len = 30;
    constexpr int p = 30;
    constexpr short cap_max = std::numeric_limits<short>::max();
    constexpr int gap_chain = 6;
    int n = 2 * k + chain_len + 2 + gap_chain;
    int s = 0;
    int t = n - 1;
    int x_base = 1;
    int c_base = 1 + k;
    int y_base = 1 + k + chain_len;
    int g_base = y_base + k;

    MaxFlow<short> mf(n);
    std::vector<std::pair<std::pair<int, int>, short>> added;
    auto push_e = [&](int u, int v, short c) {
      mf.add_edge(u, v, c);
      added.push_back({{u, v}, c});
    };

    for (int r = 0; r < k; ++r) {
      push_e(s, x_base + r, (short)p);
    }
    for (int r = 1; r < k; ++r) {
      push_e(x_base + r, x_base + r - 1, cap_max);
    }
    push_e(x_base, c_base, cap_max);
    for (int i = 0; i + 1 < chain_len; ++i) {
      push_e(c_base + i, c_base + i + 1, cap_max);
    }
    push_e(c_base + chain_len - 1, y_base, cap_max);
    for (int r = 0; r + 1 < k; ++r) {
      push_e(y_base + r, y_base + r + 1, cap_max);
    }
    for (int r = 0; r < k; ++r) {
      for (int j = 0; j < p; ++j) {
        push_e(y_base + r, t, (short)1);
      }
    }
    // Side chain with narrow bottleneck near t to trigger relabeling and gap
    // invalidation of vertices at higher heights during HLPP Phase 1.
    push_e(s, g_base, (short)100);
    for (int i = 0; i + 1 < gap_chain; ++i) {
      push_e(g_base + i, g_base + i + 1, (short)100);
    }
    push_e(g_base + gap_chain - 1, t, (short)1);
    // Extra capacity through the long chain so total flow equals cap_max
    // exactly after switching to HLPP (without exceeding cap_max).
    short extra_cap = (short)(cap_max - k * p - 1);
    push_e(s, x_base + k - 1, extra_cap);
    push_e(y_base + k - 1, t, extra_cap);

    short f = mf.flow(s, t);
    assert(f == cap_max);
    verify_flow_and_cut(n, s, t, added, mf, f);
  }

  // Non-unit network with small capacity sum (dinic_bound * 4 <= hlpp_bound),
  // exercising Dinic completion without HLPP fallback.
  {
    constexpr int k = 15;
    constexpr int chain_len = 20;
    constexpr int p = 2;
    constexpr int chain_cap = k * p;
    constexpr int extra_n = 200;
    int n = 2 * k + chain_len + 2 + extra_n;
    int s = 0;
    int t = n - 1;
    int x_base = 1;
    int c_base = 1 + k;
    int y_base = 1 + k + chain_len;

    MaxFlow<int> mf(n);
    std::vector<std::pair<std::pair<int, int>, int>> added;
    auto push_e = [&](int u, int v, int c) {
      mf.add_edge(u, v, c);
      added.push_back({{u, v}, c});
    };

    for (int r = 0; r < k; ++r) {
      push_e(s, x_base + r, p);
    }
    for (int r = 1; r < k; ++r) {
      push_e(x_base + r, x_base + r - 1, chain_cap);
    }
    push_e(x_base, c_base, chain_cap);
    for (int i = 0; i + 1 < chain_len; ++i) {
      push_e(c_base + i, c_base + i + 1, chain_cap);
    }
    push_e(c_base + chain_len - 1, y_base, chain_cap);
    for (int r = 0; r + 1 < k; ++r) {
      push_e(y_base + r, y_base + r + 1, chain_cap);
    }
    for (int r = 0; r < k; ++r) {
      for (int j = 0; j < p; ++j) {
        push_e(y_base + r, t, 1);
      }
    }
    for (int i = 0; i + 1 < extra_n; ++i) {
      push_e(y_base + k + i, y_base + k + i + 1, 1);
    }

    int ans = mf.flow(s, t);
    assert(ans == k * p);
    verify_flow_and_cut(n, s, t, added, mf, ans);
  }

  // Large capacities at INT_MAX / LLONG_MAX / ULLONG_MAX / __int128 limits.
  {
    MaxFlow<int> mf_i(3);
    mf_i.add_edge(0, 1, INT_MAX);
    mf_i.add_edge(1, 2, INT_MAX);
    assert(mf_i.flow(0, 2) == INT_MAX);

    MaxFlow<long long> mf_ll(3);
    mf_ll.add_edge(0, 1, LLONG_MAX);
    mf_ll.add_edge(1, 2, LLONG_MAX);
    assert(mf_ll.flow(0, 2) == LLONG_MAX);

    MaxFlow<unsigned long long> mf_ull(3);
    mf_ull.add_edge(0, 1, ULLONG_MAX);
    mf_ull.add_edge(1, 2, ULLONG_MAX);
    assert(mf_ull.flow(0, 2) == ULLONG_MAX);

    __int128 big = ((__int128)1 << 100) + 123456789;
    MaxFlow<__int128> mf_128(4);
    mf_128.add_edge(0, 1, big);
    mf_128.add_edge(1, 3, big);
    mf_128.add_edge(0, 2, big);
    mf_128.add_edge(2, 3, big);
    assert(mf_128.flow(0, 3) == 2 * big);

    unsigned __int128 ubig = ~(unsigned __int128)0;
    MaxFlow<unsigned __int128> mf_u128(3);
    mf_u128.add_edge(0, 1, ubig);
    mf_u128.add_edge(1, 2, ubig);
    assert(mf_u128.flow(0, 2) == ubig);
  }
}

void test_random_against_naive(std::mt19937_64& rng, int n, int m,
                               long long max_c) {
  MaxFlow<long long> mf(n);
  NaiveMaxFlow<long long> naive(n);
  std::vector<std::pair<std::pair<int, int>, long long>> added;
  added.reserve(m);

  std::uniform_int_distribution<int> vdist(0, n - 1);
  std::uniform_int_distribution<long long> cdist(0, max_c);
  for (int i = 0; i < m; ++i) {
    int u = vdist(rng);
    int v = vdist(rng);
    long long c = cdist(rng);
    assert(mf.add_edge(u, v, c) == naive.add_edge(u, v, c));
    added.push_back({{u, v}, c});
  }

  int s1 = vdist(rng);
  int t1 = vdist(rng);
  while (t1 == s1) t1 = vdist(rng);

  long long f1 = mf.flow(s1, t1);
  long long nf1 = naive.flow(s1, t1);
  assert(f1 == nf1);
  verify_flow_and_cut(n, s1, t1, added, mf, f1);

  // Query another pair on the same instance, then repeat.
  int s2 = vdist(rng);
  int t2 = vdist(rng);
  while (t2 == s2) t2 = vdist(rng);

  long long f2 = mf.flow(s2, t2);
  long long nf2 = naive.flow(s2, t2);
  assert(f2 == nf2);
  verify_flow_and_cut(n, s2, t2, added, mf, f2);
  assert(mf.flow(s2, t2) == f2);
}

void test_random_medium(std::mt19937_64& rng, int n, int m, long long max_c) {
  MaxFlow<long long> mf(n);
  std::vector<std::pair<std::pair<int, int>, long long>> added;
  added.reserve(m);
  std::uniform_int_distribution<int> vdist(0, n - 1);
  std::uniform_int_distribution<long long> cdist(0, max_c);
  for (int i = 0; i < m; ++i) {
    int u = vdist(rng);
    int v = vdist(rng);
    long long c = cdist(rng);
    mf.add_edge(u, v, c);
    added.push_back({{u, v}, c});
  }
  long long total = mf.flow(0, n - 1);
  verify_flow_and_cut(n, 0, n - 1, added, mf, total);
}

void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] {
    MaxFlow<int> mf(2);
    mf.add_edge(0, 1, 1);
    (void)mf.flow(0, 1);
    mf.add_edge(0, 1, 1);
  });
  expect_abort([] {
    MaxFlow<int> mf(2);
    mf.add_edge(0, 1, 1);
    (void)mf.min_cut(0, 1);
  });
  expect_abort([] {
    MaxFlow<int> mf(3);
    mf.add_edge(0, 1, 1);
    (void)mf.flow(0, 1);
    (void)mf.min_cut(0, 2);
  });
  expect_abort([] {
    MaxFlow<signed char> mf(2);
    for (int i = 0; i < 128; ++i) {
      mf.add_edge(0, 1, (signed char)1);
    }
    (void)mf.flow(0, 1);
  });
  expect_abort([] {
    MaxFlow<int> mf(4);
    mf.add_edge(0, 1, INT_MAX);
    mf.add_edge(1, 3, INT_MAX);
    mf.add_edge(0, 2, 2);
    mf.add_edge(2, 3, 2);
    (void)mf.flow(0, 3);
  });
#endif
}

}  // namespace

int main() {
  test_invalid_inputs();
  test_type_constraints();
  test_all_integer_types();
  test_empty_and_single();
  test_multiple_calls();
  test_special_and_boundary_cases();

  std::mt19937_64 rng(0x3f84d5b5b5470917ULL);
  for (int n : {2, 4, 8, 20, 40}) {
    for (int m_mult : {0, 1, 3, 6}) {
      for (long long max_c : {1LL, 10LL, 1000000000LL}) {
        for (int trial = 0; trial < 3; ++trial) {
          test_random_against_naive(rng, n, n * m_mult, max_c);
        }
      }
    }
  }

  for (int n : {100, 300}) {
    for (int trial = 0; trial < 5; ++trial) {
      test_random_medium(rng, n, n * 5, 1000000000LL);
    }
  }
  return 0;
}
