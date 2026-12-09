// Repository: Library3372
// File: tests/tree/heavy_light_decomposition_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/tree/heavy_light_decomposition_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/tree/heavy_light_decomposition.hpp"

#include <algorithm>
#include <cassert>
#include <queue>
#include <random>
#include <set>
#include <utility>
#include <vector>

#include "library3372/data_structure/fenwick_tree.hpp"
#include "library3372/data_structure/segment_tree.hpp"
#include "library3372/internal/test/death_test.hpp"

namespace {

using library3372::FenwickTree;
using library3372::HeavyLightDecomposition;
using library3372::SegmentTree;

struct Affine {
  unsigned int a;
  unsigned int b;
};

Affine op_affine(const Affine& x, const Affine& y) {
  return {x.a * y.a, x.b * y.a + y.b};
}

Affine e_affine() { return {1, 0}; }

struct BiAffine {
  Affine fwd;
  Affine bwd;
};

BiAffine op_bi(const BiAffine& x, const BiAffine& y) {
  return {op_affine(x.fwd, y.fwd), op_affine(y.bwd, x.bwd)};
}

BiAffine e_bi() { return {e_affine(), e_affine()}; }

struct NaiveGraph {
  int n;
  std::vector<std::pair<int, int>> edges;
  std::vector<std::vector<std::pair<int, int>>> adj;

  explicit NaiveGraph(int n_in) : n(n_in), adj(n_in) {}

  void add_edge(int u, int v) {
    int id = (int)edges.size();
    edges.emplace_back(u, v);
    adj[u].emplace_back(v, id);
    adj[v].emplace_back(u, id);
  }

  std::vector<int> component_of(int root) const {
    std::vector<signed char> vis(n, 0);
    std::vector<int> q = {root};
    vis[root] = 1;
    for (int i = 0; i < (int)q.size(); ++i) {
      int u = q[i];
      for (auto [v, id] : adj[u]) {
        if (vis[v] == 0) {
          vis[v] = 1;
          q.push_back(v);
        }
      }
    }
    return q;
  }

  std::pair<std::vector<int>, std::vector<int>> path_between(int u,
                                                             int v) const {
    if (u == v) return {{u}, {}};
    std::vector<int> prev_v(n, -1);
    std::vector<int> prev_e(n, -1);
    std::queue<int> q;
    prev_v[u] = u;
    q.push(u);
    while (!q.empty()) {
      int cur = q.front();
      q.pop();
      if (cur == v) break;
      for (auto [nxt, eid] : adj[cur]) {
        if (prev_v[nxt] == -1) {
          prev_v[nxt] = cur;
          prev_e[nxt] = eid;
          q.push(nxt);
        }
      }
    }
    assert(prev_v[v] != -1);
    std::vector<int> vs;
    std::vector<int> es;
    for (int cur = v; cur != u; cur = prev_v[cur]) {
      vs.push_back(cur);
      es.push_back(prev_e[cur]);
    }
    vs.push_back(u);
    std::reverse(vs.begin(), vs.end());
    std::reverse(es.begin(), es.end());
    return {std::move(vs), std::move(es)};
  }
};

void verify_structure(const HeavyLightDecomposition& hld, const NaiveGraph& ng,
                      const std::vector<int>& roots) {
  int n = ng.n;

  std::vector<int> expected_parent(n, -1);
  std::vector<int> expected_subsize(n, 0);
  std::vector<std::vector<int>> expected_sub_vs(n);
  std::vector<std::vector<int>> expected_sub_es(n);
  std::vector<int> visited_verts;

  for (int root : roots) {
    std::vector<int> order = {root};
    expected_subsize[root] = 1;
    for (int i = 0; i < (int)order.size(); ++i) {
      int u = order[i];
      visited_verts.push_back(u);
      for (auto [v, eid] : ng.adj[u]) {
        if (v == expected_parent[u]) continue;
        assert(expected_subsize[v] == 0);
        expected_parent[v] = u;
        expected_subsize[v] = 1;
        order.push_back(v);
      }
    }
    for (int i = (int)order.size() - 1; i >= 1; --i) {
      int u = order[i];
      expected_subsize[expected_parent[u]] += expected_subsize[u];
    }
    for (int u : order) {
      std::vector<int> q = {u};
      for (int i = 0; i < (int)q.size(); ++i) {
        int cur = q[i];
        expected_sub_vs[u].push_back(cur);
        for (auto [nxt, eid] : ng.adj[cur]) {
          if (nxt == expected_parent[cur]) continue;
          expected_sub_es[u].push_back(eid);
          q.push_back(nxt);
        }
      }
      std::sort(expected_sub_vs[u].begin(), expected_sub_vs[u].end());
      std::sort(expected_sub_es[u].begin(), expected_sub_es[u].end());
    }
  }

  int built_size = (int)visited_verts.size();
  std::vector<signed char> seen_idx(built_size, 0);
  for (int v : visited_verts) {
    int id = hld.id(v);
    assert(0 <= id && id < built_size);
    assert(seen_idx[id] == 0);
    seen_idx[id] = 1;
    assert(hld.vertex(id) == v);
    assert(hld.parent(v) == expected_parent[v]);

    int h = hld.head(v);
    assert(0 <= h && h < n);
    assert(hld.head(h) == h);
    assert(hld.climb(v) == expected_parent[h]);
    assert(hld.id(h) <= id);
    for (int k = hld.id(h); k < id; ++k) {
      assert(hld.head(hld.vertex(k)) == h);
    }

    auto [sl, sr] = hld.subtree(v);
    assert(sl == id);
    assert(sr - sl == expected_subsize[v]);
    std::vector<int> got_sub_vs;
    for (int k = sl; k < sr; ++k) {
      got_sub_vs.push_back(hld.vertex(k));
    }
    std::sort(got_sub_vs.begin(), got_sub_vs.end());
    assert(got_sub_vs == expected_sub_vs[v]);

    std::set<int> got_edge_indices;
    for (int k = sl + 1; k < sr; ++k) {
      got_edge_indices.insert(k);
    }
    std::set<int> exp_edge_indices;
    for (int eid : expected_sub_es[v]) {
      exp_edge_indices.insert(hld.edge_id(eid));
    }
    assert(got_edge_indices == exp_edge_indices);
  }
  for (int i = 0; i < built_size; ++i) {
    assert(seen_idx[i] == 1);
  }

  for (int v : visited_verts) {
    int max_child_sz = 0;
    int heavy_cnt = 0;
    int heavy_child = -1;
    for (auto [c, eid] : ng.adj[v]) {
      if (c == expected_parent[v]) continue;
      if (expected_subsize[c] > max_child_sz) {
        max_child_sz = expected_subsize[c];
      }
      if (hld.head(c) == hld.head(v)) {
        ++heavy_cnt;
        heavy_child = c;
      }
    }
    if (max_child_sz > 0) {
      assert(heavy_cnt == 1);
      assert(expected_subsize[heavy_child] == max_child_sz);
      assert(hld.id(heavy_child) == hld.id(v) + 1);
    } else {
      assert(heavy_cnt == 0);
    }
  }
}

void verify_all_paths(const HeavyLightDecomposition& hld, const NaiveGraph& ng,
                      const std::vector<int>& comp_verts) {
  for (int u : comp_verts) {
    for (int v : comp_verts) {
      auto [exp_vs, exp_es] = ng.path_between(u, v);

      std::vector<int> got_vs;
      int seg_cnt = 0;
      hld.path_vertex(u, v, [&](int l, int r, bool rev) {
        assert(0 <= l && l < r && r <= ng.n);
        ++seg_cnt;
        if (rev) {
          for (int i = r - 1; i >= l; --i) {
            got_vs.push_back(hld.vertex(i));
          }
        } else {
          for (int i = l; i < r; ++i) {
            got_vs.push_back(hld.vertex(i));
          }
        }
      });
      assert(got_vs == exp_vs);
      assert(seg_cnt <= 2 * 32);

      std::vector<int> got_vs_2arg;
      hld.path_vertex(u, v, [&](int l, int r) {
        assert(0 <= l && l < r && r <= ng.n);
        for (int i = l; i < r; ++i) {
          got_vs_2arg.push_back(hld.vertex(i));
        }
      });
      std::vector<int> sorted_exp = exp_vs;
      std::sort(got_vs_2arg.begin(), got_vs_2arg.end());
      std::sort(sorted_exp.begin(), sorted_exp.end());
      assert(got_vs_2arg == sorted_exp);

      std::vector<int> got_edge_idxs;
      hld.path_edge(u, v, [&](int l, int r, bool rev) {
        assert(0 <= l && l < r && r <= ng.n);
        if (rev) {
          for (int i = r - 1; i >= l; --i) {
            got_edge_idxs.push_back(i);
          }
        } else {
          for (int i = l; i < r; ++i) {
            got_edge_idxs.push_back(i);
          }
        }
      });
      std::vector<int> exp_edge_idxs;
      exp_edge_idxs.reserve(exp_es.size());
      for (int eid : exp_es) {
        exp_edge_idxs.push_back(hld.edge_id(eid));
      }
      assert(got_edge_idxs == exp_edge_idxs);

      std::vector<int> got_edge_idxs_2arg;
      hld.path_edge(u, v, [&](int l, int r) {
        assert(0 <= l && l < r && r <= ng.n);
        for (int i = l; i < r; ++i) {
          got_edge_idxs_2arg.push_back(i);
        }
      });
      std::sort(got_edge_idxs_2arg.begin(), got_edge_idxs_2arg.end());
      std::sort(exp_edge_idxs.begin(), exp_edge_idxs.end());
      assert(got_edge_idxs_2arg == exp_edge_idxs);
    }
  }
}

std::vector<int> actual_forest_roots(const HeavyLightDecomposition& hld,
                                     const NaiveGraph& ng) {
  std::vector<signed char> vis(ng.n, 0);
  std::vector<int> roots;
  for (int v = 0; v < ng.n; ++v) {
    if (vis[v] != 0) continue;
    int root = -1;
    for (int u : ng.component_of(v)) {
      vis[u] = 1;
      if (hld.parent(u) == -1) {
        assert(root == -1);
        root = u;
      }
    }
    assert(root != -1);
    roots.push_back(root);
  }
  return roots;
}

std::vector<std::vector<int>> components_of(const NaiveGraph& ng) {
  std::vector<signed char> vis(ng.n, 0);
  std::vector<std::vector<int>> comps;
  for (int r = 0; r < ng.n; ++r) {
    if (vis[r] != 0) continue;
    auto comp = ng.component_of(r);
    for (int v : comp) {
      vis[v] = 1;
    }
    comps.push_back(std::move(comp));
  }
  return comps;
}

int g_sum = 0;
void fn_ptr_2arg(int l, int r) { g_sum += r - l; }
void fn_ptr_3arg(int l, int r, bool rev) { g_sum += (rev ? -1 : 1) * (r - l); }

void test_empty_and_single() {
  {
    HeavyLightDecomposition hld_def;
    hld_def.build();

    HeavyLightDecomposition hld0(0);
    hld0.build();
  }

  for (bool use_root : {false, true}) {
    HeavyLightDecomposition hld(1);
    if (use_root) {
      hld.build(0);
    } else {
      hld.build();
    }
    assert(hld.id(0) == 0);
    assert(hld.vertex(0) == 0);
    assert(hld.parent(0) == -1);
    assert(hld.head(0) == 0);
    assert(hld.climb(0) == -1);
    assert((hld.subtree(0) == std::pair<int, int>{0, 1}));

    int cnt = 0;
    hld.path_vertex(0, 0, [&](int l, int r, bool rev) {
      assert(l == 0 && r == 1 && !rev);
      ++cnt;
    });
    assert(cnt == 1);

    int edge_cnt = 0;
    hld.path_edge(0, 0, [&](int, int, bool) { ++edge_cnt; });
    assert(edge_cnt == 0);
  }
}

template <typename F>
concept CanPathVertex =
    requires(const HeavyLightDecomposition& hld, int u, int v, F&& f) {
      hld.path_vertex(u, v, std::forward<F>(f));
    };

template <typename F>
concept CanPathEdge =
    requires(const HeavyLightDecomposition& hld, int u, int v, F&& f) {
      hld.path_edge(u, v, std::forward<F>(f));
    };

static_assert(CanPathVertex<void (*)(int, int)>);
static_assert(CanPathVertex<void (*)(int, int, bool)>);
static_assert(CanPathEdge<void (*)(int, int)>);
static_assert(CanPathEdge<void (*)(int, int, bool)>);
static_assert(!CanPathVertex<void (*)()>);
static_assert(!CanPathVertex<void (*)(int)>);
static_assert(!CanPathVertex<void (*)(int, int, bool, int)>);
static_assert(!CanPathVertex<void (*)(int*, int*)>);
static_assert(!CanPathVertex<int>);
static_assert(!CanPathEdge<void (*)()>);
static_assert(!CanPathEdge<void (*)(int)>);
static_assert(!CanPathEdge<void (*)(int, int, bool, int)>);
static_assert(!CanPathEdge<void (*)(int*, int*)>);
static_assert(!CanPathEdge<int>);

void test_callables() {
  HeavyLightDecomposition hld(5);
  NaiveGraph ng(5);
  assert(hld.add_edge(0, 1) == 0);
  ng.add_edge(0, 1);
  assert(hld.add_edge(1, 2) == 1);
  ng.add_edge(1, 2);
  assert(hld.add_edge(1, 3) == 2);
  ng.add_edge(1, 3);
  assert(hld.add_edge(3, 4) == 3);
  ng.add_edge(3, 4);
  hld.build(0);

  auto [exp_vs, exp_es] = ng.path_between(2, 4);
  g_sum = 0;
  hld.path_vertex(2, 4, fn_ptr_2arg);
  assert(g_sum == (int)exp_vs.size());
  hld.path_edge(2, 4, fn_ptr_2arg);
  assert(g_sum == (int)exp_vs.size() + (int)exp_es.size());
  hld.path_vertex(2, 4, fn_ptr_3arg);
  hld.path_edge(2, 4, fn_ptr_3arg);

  hld.path_vertex(2, 4, [](auto l, auto r) { assert(l < r); });
  hld.path_vertex(2, 4, [](auto l, auto r, auto rev) {
    assert(l < r);
    (void)rev;
  });
}

void test_random_trees_and_forests() {
  std::mt19937_64 rng(0x5a17c0ffee123456ULL);

  for (int iter = 0; iter < 120; ++iter) {
    int n = (iter % 25) + 1;
    int target_edges = (iter % 3 == 0) ? (n - 1) : (int)(rng() % n);

    std::vector<int> perm(n);
    for (int i = 0; i < n; ++i) {
      perm[i] = i;
    }
    std::shuffle(perm.begin(), perm.end(), rng);

    std::vector<int> uf(n);
    for (int i = 0; i < n; ++i) {
      uf[i] = i;
    }
    auto find = [&](auto& self, int x) -> int {
      return uf[x] == x ? x : uf[x] = self(self, uf[x]);
    };

    HeavyLightDecomposition hld(n);
    NaiveGraph ng(n);
    int added = 0;
    while (added < target_edges) {
      int u = (int)(rng() % n);
      int v = (int)(rng() % n);
      int ru = find(find, u);
      int rv = find(find, v);
      if (ru == rv) continue;
      uf[ru] = rv;
      if ((rng() & 1ULL) != 0) std::swap(u, v);
      int eid = hld.add_edge(u, v);
      assert(eid == added);
      ng.add_edge(u, v);
      ++added;
    }

    HeavyLightDecomposition hld_inc = hld;

    hld.build();
    verify_structure(hld, ng, actual_forest_roots(hld, ng));
    for (const auto& comp : components_of(ng)) {
      verify_all_paths(hld, ng, comp);
    }
    // Calling build() again when fully built is a no-op
    hld.build();
    verify_structure(hld, ng, actual_forest_roots(hld, ng));

    // Incremental build(root) across components with unique indices in [0, n)
    auto comps = components_of(ng);
    std::vector<int> chosen_roots;
    int expected_built = 0;
    for (const auto& comp : comps) {
      int r = comp[(int)(rng() % comp.size())];
      hld_inc.build(r);
      chosen_roots.push_back(r);
      expected_built += (int)comp.size();
      for (int i = 0; i < expected_built; ++i) {
        assert(hld_inc.id(hld_inc.vertex(i)) == i);
      }
    }
    verify_structure(hld_inc, ng, chosen_roots);
    for (const auto& comp : comps) {
      verify_all_paths(hld_inc, ng, comp);
    }
  }
}

void test_incremental_build_and_queries() {
  std::mt19937_64 rng(0xdeadbeefcafebabeULL);
  int n = 40;
  HeavyLightDecomposition hld(n);
  NaiveGraph ng(n);

  for (int i = 1; i < 15; ++i) {
    int p = (int)(rng() % i);
    hld.add_edge(p, i);
    ng.add_edge(p, i);
  }
  for (int i = 16; i < 30; ++i) {
    int p = 15 + (int)(rng() % (i - 15));
    hld.add_edge(p, i);
    ng.add_edge(p, i);
  }
  hld.build(5);
  verify_structure(hld, ng, {5});

  // Adding edges between unvisited vertices after build(5) is allowed
  for (int i = 31; i < n; ++i) {
    int p = 30 + (int)(rng() % (i - 30));
    hld.add_edge(p, i);
    ng.add_edge(p, i);
  }
  verify_structure(hld, ng, {5});

  hld.build(20);
  verify_structure(hld, ng, {5, 20});

  hld.build();
  int root3 = -1;
  for (int v = 30; v < n; ++v) {
    if (hld.parent(v) == -1) root3 = v;
  }
  assert(root3 != -1);
  verify_structure(hld, ng, {5, 20, root3});

  // Non-commutative path query & subtree query integration
  std::vector<Affine> val_v(n);
  std::vector<Affine> val_e(ng.edges.size());
  for (int i = 0; i < n; ++i) {
    val_v[i] = {(unsigned int)(rng() | 1ULL), (unsigned int)rng()};
  }
  for (int i = 0; i < (int)ng.edges.size(); ++i) {
    val_e[i] = {(unsigned int)(rng() | 1ULL), (unsigned int)rng()};
  }

  SegmentTree<BiAffine, op_bi, e_bi> seg_v(n);
  SegmentTree<BiAffine, op_bi, e_bi> seg_e(n);
  FenwickTree<unsigned long long> ft_v(n);
  FenwickTree<unsigned long long> ft_e(n);
  for (int i = 0; i < n; ++i) {
    seg_v.set(hld.id(i), {val_v[i], val_v[i]});
    ft_v.add(hld.id(i), val_v[i].b);
  }
  for (int eid = 0; eid < (int)ng.edges.size(); ++eid) {
    seg_e.set(hld.edge_id(eid), {val_e[eid], val_e[eid]});
    ft_e.add(hld.edge_id(eid), val_e[eid].b);
  }

  auto comps = components_of(ng);
  for (int q = 0; q < 200; ++q) {
    const auto& comp = comps[(int)(rng() % comps.size())];
    int u = comp[(int)(rng() % comp.size())];
    int v = comp[(int)(rng() % comp.size())];
    auto [pvs, pes] = ng.path_between(u, v);

    Affine exp_v = e_affine();
    for (int w : pvs) {
      exp_v = op_affine(exp_v, val_v[w]);
    }
    Affine got_v = e_affine();
    hld.path_vertex(u, v, [&](int l, int r, bool rev) {
      BiAffine prod = seg_v.prod(l, r);
      got_v = op_affine(got_v, rev ? prod.bwd : prod.fwd);
    });
    assert(got_v.a == exp_v.a && got_v.b == exp_v.b);

    Affine exp_e = e_affine();
    for (int eid : pes) {
      exp_e = op_affine(exp_e, val_e[eid]);
    }
    Affine got_e = e_affine();
    hld.path_edge(u, v, [&](int l, int r, bool rev) {
      BiAffine prod = seg_e.prod(l, r);
      got_e = op_affine(got_e, rev ? prod.bwd : prod.fwd);
    });
    assert(got_e.a == exp_e.a && got_e.b == exp_e.b);

    auto [sl, sr] = hld.subtree(u);
    unsigned long long got_sub_v = ft_v.sum(sl, sr);
    unsigned long long got_sub_e = ft_e.sum(sl + 1, sr);

    unsigned long long exp_sub_v = 0;
    unsigned long long exp_sub_e = 0;
    std::vector<int> sq = {u};
    for (int i = 0; i < (int)sq.size(); ++i) {
      int cur = sq[i];
      exp_sub_v += val_v[cur].b;
      for (auto [nxt, eid] : ng.adj[cur]) {
        if (nxt == hld.parent(cur)) continue;
        exp_sub_e += val_e[eid].b;
        sq.push_back(nxt);
      }
    }
    assert(got_sub_v == exp_sub_v);
    assert(got_sub_e == exp_sub_e);
  }
}

void test_deep_line_and_star() {
  // Deep line graph (100,000 vertices) to verify no stack overflow
  {
    int n = 100000;
    HeavyLightDecomposition hld(n);
    for (int i = 0; i + 1 < n; ++i) {
      hld.add_edge(i, i + 1);
    }
    hld.build(0);
    for (int i = 0; i < n; ++i) {
      assert(hld.id(i) == i);
      assert(hld.vertex(i) == i);
      assert(hld.head(i) == 0);
      assert(hld.climb(i) == -1);
    }
    int cnt = 0;
    hld.path_vertex(n - 1, 0, [&](int l, int r, bool rev) {
      assert(l == 0 && r == n && rev);
      ++cnt;
    });
    assert(cnt == 1);
  }

  // Star graph (100,000 vertices)
  {
    int n = 100000;
    HeavyLightDecomposition hld(n);
    for (int i = 1; i < n; ++i) {
      hld.add_edge(0, i);
    }
    hld.build(0);
    assert(hld.id(0) == 0);
    assert((hld.subtree(0) == std::pair<int, int>{0, n}));

    int seg_cnt = 0;
    int total_len = 0;
    hld.path_vertex(1, n - 1, [&](int l, int r, bool) {
      ++seg_cnt;
      total_len += r - l;
    });
    assert(total_len == 3);
    assert(seg_cnt <= 3);
  }

  // Many small components built one-by-one via build(root)
  {
    int n = 40000;
    HeavyLightDecomposition hld(n);
    for (int i = 0; i < 20000; i += 2) {
      hld.add_edge(i, i + 1);
    }
    for (int i = 0; i < 20000; i += 2) {
      hld.build(i);
    }
    for (int i = 20000; i < n; i += 2) {
      hld.add_edge(i, i + 1);
      hld.build(i + 1);
    }
    for (int i = 0; i < n; ++i) {
      assert(hld.vertex(hld.id(i)) == i);
    }
    assert(hld.id(20000) == 20001);
    assert(hld.id(20001) == 20000);
  }
}

void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] { HeavyLightDecomposition hld(-1); });
  expect_abort([] {
    HeavyLightDecomposition hld(3);
    hld.add_edge(-1, 0);
  });
  expect_abort([] {
    HeavyLightDecomposition hld(3);
    hld.add_edge(0, 3);
  });
  expect_abort([] {
    HeavyLightDecomposition hld(3);
    hld.add_edge(1, 1);
  });
  expect_abort([] {
    HeavyLightDecomposition hld(2);
    hld.add_edge(0, 1);
    hld.add_edge(0, 1);
  });
  expect_abort([] {
    HeavyLightDecomposition hld(3);
    hld.add_edge(0, 1);
    hld.build(0);
    hld.add_edge(1, 2);
  });
  expect_abort([] {
    HeavyLightDecomposition hld(2);
    (void)hld.id(0);
  });
  expect_abort([] {
    HeavyLightDecomposition hld(4);
    hld.add_edge(0, 1);
    hld.add_edge(2, 3);
    hld.build();
    hld.path_vertex(0, 2, [](int, int) {});
  });
#ifdef LIBRARY3372_DEBUG
  expect_abort([] {
    HeavyLightDecomposition hld(4);
    hld.add_edge(0, 1);
    hld.add_edge(1, 0);
  });
  expect_abort([] {
    HeavyLightDecomposition hld(5);
    hld.add_edge(0, 1);
    hld.add_edge(1, 2);
    hld.add_edge(2, 0);
  });
#endif
#endif
}

}  // namespace

int main() {
  test_invalid_inputs();
  test_empty_and_single();
  test_callables();
  test_random_trees_and_forests();
  test_incremental_build_and_queries();
  test_deep_line_and_star();
  return 0;
}
