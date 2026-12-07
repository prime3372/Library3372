// Repository: Library3372
// File: tests/tree/lowest_common_ancestor_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/tree/lowest_common_ancestor_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/tree/lowest_common_ancestor.hpp"

#include <algorithm>
#include <cassert>
#include <queue>
#include <random>
#include <utility>
#include <vector>

#include "library3372/internal/test/death_test.hpp"

namespace {

using library3372::LowestCommonAncestor;

struct NaiveTree {
  int n;
  std::vector<std::vector<int>> adj;

  explicit NaiveTree(int n_in) : n(n_in), adj(n_in) {}

  void add_edge(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  std::vector<int> component_of(int root) const {
    std::vector<signed char> vis(n, 0);
    std::vector<int> q = {root};
    vis[root] = 1;
    for (int i = 0; i < (int)q.size(); ++i) {
      int u = q[i];
      for (int v : adj[u]) {
        if (vis[v] == 0) {
          vis[v] = 1;
          q.push_back(v);
        }
      }
    }
    return q;
  }

  struct RootedInfo {
    std::vector<int> parent;
    std::vector<int> depth;
    std::vector<int> verts;
  };

  RootedInfo root_at(int root) const {
    RootedInfo info;
    info.parent.assign(n, -1);
    info.depth.assign(n, -1);
    std::queue<int> q;
    info.depth[root] = 0;
    q.push(root);
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      info.verts.push_back(u);
      for (int v : adj[u]) {
        if (info.depth[v] == -1) {
          info.parent[v] = u;
          info.depth[v] = info.depth[u] + 1;
          q.push(v);
        }
      }
    }
    return info;
  }

  static int naive_lca(const RootedInfo& info, int u, int v) {
    while (info.depth[u] > info.depth[v]) u = info.parent[u];
    while (info.depth[v] > info.depth[u]) v = info.parent[v];
    while (u != v) {
      u = info.parent[u];
      v = info.parent[v];
    }
    return u;
  }

  static void fill_path(const RootedInfo& info, int u, int v, int w,
                        std::vector<int>& path, std::vector<int>& right) {
    path.clear();
    for (int cur = u; cur != w; cur = info.parent[cur]) {
      path.push_back(cur);
    }
    path.push_back(w);
    right.clear();
    for (int cur = v; cur != w; cur = info.parent[cur]) {
      right.push_back(cur);
    }
    for (int i = (int)right.size() - 1; i >= 0; --i) {
      path.push_back(right[i]);
    }
  }
};

void verify_component(const LowestCommonAncestor& lca, const NaiveTree& nt,
                      int root, bool check_reroot) {
  auto info = nt.root_at(root);
  const auto& vs = info.verts;
  int comp_sz = (int)vs.size();

  for (int v : vs) {
    assert(lca.depth(v) == info.depth[v]);
    assert(lca.parent(v) == info.parent[v]);
    int cur = v;
    for (int k = 0; k <= info.depth[v] + 2; ++k) {
      int exp_u = (k <= info.depth[v]) ? cur : -1;
      assert(lca.up(v, k) == exp_u);
      if (k < info.depth[v]) cur = info.parent[cur];
    }
  }

  std::vector<NaiveTree::RootedInfo> reroot_infos;
  if (check_reroot && comp_sz <= 16) {
    reroot_infos.resize(nt.n);
    for (int r : vs) {
      reroot_infos[r] = nt.root_at(r);
    }
  }

  std::vector<int> path;
  std::vector<int> right;
  std::vector<int> in_path(nt.n, 0);
  int stamp = 0;

  for (int i = 0; i < comp_sz; ++i) {
    int u = vs[i];
    for (int j = 0; j < comp_sz; ++j) {
      int v = vs[j];
      int exp_w = NaiveTree::naive_lca(info, u, v);
      assert(lca.lca(u, v) == exp_w);
      assert(lca.dist(u, v) ==
             info.depth[u] + info.depth[v] - 2 * info.depth[exp_w]);
      assert(lca.is_ancestor(u, v) == (exp_w == u));

      if (comp_sz <= 25) {
        NaiveTree::fill_path(info, u, v, exp_w, path, right);
        int plen = (int)path.size();
        for (int k = 0; k <= plen; ++k) {
          int exp_j = (k < plen) ? path[k] : -1;
          assert(lca.jump(u, v, k) == exp_j);
        }
        if (comp_sz <= 18) {
          ++stamp;
          for (int x : path) {
            in_path[x] = stamp;
          }
          for (int x : vs) {
            assert(lca.on_path(x, u, v) == (in_path[x] == stamp));
          }
        }
      } else if (((i + j) & 7) == 0 || i == j) {
        NaiveTree::fill_path(info, u, v, exp_w, path, right);
        int plen = (int)path.size();
        int d1 = info.depth[u] - info.depth[exp_w];
        int ks[] = {0, 1, d1, d1 + 1, plen - 1, plen};
        for (int k : ks) {
          if (k < 0) continue;
          int exp_j = (k < plen) ? path[k] : -1;
          assert(lca.jump(u, v, k) == exp_j);
        }
      }

      if (!reroot_infos.empty()) {
        for (int r : vs) {
          assert(lca.lca(u, v, r) ==
                 NaiveTree::naive_lca(reroot_infos[r], u, v));
        }
      }
    }
  }
}

void test_empty_and_single() {
  {
    LowestCommonAncestor lca_def;
    LowestCommonAncestor lca0(0);
    (void)lca_def;
    (void)lca0;
  }

  LowestCommonAncestor lca(1);
  lca.build(0);
  assert(lca.lca(0, 0) == 0);
  assert(lca.lca(0, 0, 0) == 0);
  assert(lca.dist(0, 0) == 0);
  assert(lca.depth(0) == 0);
  assert(lca.parent(0) == -1);
  assert(lca.is_ancestor(0, 0));
  assert(lca.on_path(0, 0, 0));
  assert(lca.up(0, 0) == 0);
  assert(lca.up(0, 1) == -1);
  assert(lca.jump(0, 0, 0) == 0);
  assert(lca.jump(0, 0, 1) == -1);

  // Re-building with the same root is idempotent
  lca.build(0);
  assert(lca.lca(0, 0) == 0);
}

void test_bit_boundaries() {
  std::mt19937_64 rng(0x123456789abcdef0ULL);
  const int sizes[] = {2,  3,  4,  7,  8,  15,  16,  17, 31,
                       32, 33, 63, 64, 65, 127, 128, 129};
  for (int n : sizes) {
    // Random tree
    {
      LowestCommonAncestor lca(n);
      NaiveTree nt(n);
      std::vector<int> perm(n);
      for (int i = 0; i < n; ++i) {
        perm[i] = i;
      }
      std::shuffle(perm.begin(), perm.end(), rng);
      for (int i = 1; i < n; ++i) {
        int p = perm[(int)(rng() % i)];
        int u = perm[i];
        if ((rng() & 1ULL) != 0) std::swap(p, u);
        lca.add_edge(p, u);
        nt.add_edge(p, u);
      }
      int root = (int)(rng() % n);
      lca.build(root);
      verify_component(lca, nt, root, true);
    }

    // Caterpillar / broom tree (deep spine + leaves)
    {
      LowestCommonAncestor lca(n);
      NaiveTree nt(n);
      for (int i = 1; i < n; ++i) {
        int p = (i < n / 2) ? (i - 1) : (int)(rng() % (n / 2));
        lca.add_edge(p, i);
        nt.add_edge(p, i);
      }
      int root = n / 4;
      lca.build(root);
      verify_component(lca, nt, root, true);
    }
  }
}

void test_random_trees_and_forests() {
  std::mt19937_64 rng(0x5a17c0ffee123456ULL);

  for (int iter = 0; iter < 60; ++iter) {
    int n = (iter % 24) + 1;
    int target_edges = (iter % 3 == 0) ? (n - 1) : (int)(rng() % n);

    std::vector<int> uf(n);
    for (int i = 0; i < n; ++i) {
      uf[i] = i;
    }
    auto find = [&](auto& self, int x) -> int {
      return uf[x] == x ? x : uf[x] = self(self, uf[x]);
    };

    LowestCommonAncestor lca(n);
    NaiveTree nt(n);
    int added = 0;
    while (added < target_edges) {
      int u = (int)(rng() % n);
      int v = (int)(rng() % n);
      int ru = find(find, u);
      int rv = find(find, v);
      if (ru == rv) continue;
      uf[ru] = rv;
      if ((rng() & 1ULL) != 0) std::swap(u, v);
      lca.add_edge(u, v);
      nt.add_edge(u, v);
      ++added;
    }

    std::vector<signed char> vis(n, 0);
    std::vector<int> roots;
    for (int v = 0; v < n; ++v) {
      if (vis[v] != 0) continue;
      auto comp = nt.component_of(v);
      for (int x : comp) {
        vis[x] = 1;
      }
      int r = comp[(int)(rng() % comp.size())];
      roots.push_back(r);
      lca.build(r);
    }

    for (int r : roots) {
      verify_component(lca, nt, r, true);
    }

    // Re-root one component and verify
    int new_root = (int)(rng() % n);
    lca.build(new_root);
    verify_component(lca, nt, new_root, true);
  }
}

void test_incremental_build_and_queries_after_add_edge() {
  std::mt19937_64 rng(0xdeadbeefcafebabeULL);
  int n = 45;
  LowestCommonAncestor lca(n);
  NaiveTree nt(n);

  for (int i = 1; i < 15; ++i) {
    int p = (int)(rng() % i);
    lca.add_edge(p, i);
    nt.add_edge(p, i);
  }
  for (int i = 16; i < 30; ++i) {
    int p = 15 + (int)(rng() % (i - 15));
    lca.add_edge(p, i);
    nt.add_edge(p, i);
  }

  lca.build(5);
  verify_component(lca, nt, 5, true);

  // Add edges to unvisited component, and query the already built component
  // before rebuilding
  NaiveTree nt_before = nt;
  for (int i = 31; i < n; ++i) {
    int p = 30 + (int)(rng() % (i - 30));
    lca.add_edge(p, i);
    nt.add_edge(p, i);
  }
  verify_component(lca, nt_before, 5, true);

  lca.build(20);
  verify_component(lca, nt, 5, true);
  verify_component(lca, nt, 20, true);

  // Connect built component (0..14) to unvisited vertex 30; component (15..29)
  // remains valid
  lca.add_edge(7, 30);
  verify_component(lca, nt_before, 20, true);

  nt.add_edge(7, 30);
  lca.build(35);
  verify_component(lca, nt, 20, true);
  verify_component(lca, nt, 35, true);

  // Connect two built components and rebuild via a previously built vertex
  lca.add_edge(3, 22);
  nt.add_edge(3, 22);
  lca.build(10);
  verify_component(lca, nt, 10, false);

  // Re-build same component with a different root
  lca.build(25);
  verify_component(lca, nt, 25, false);
}

void test_deep_line_and_star() {
  // Deep line graph (20,000 vertices)
  {
    int n = 20000;
    LowestCommonAncestor lca(n);
    for (int i = 0; i + 1 < n; ++i) {
      lca.add_edge(i, i + 1);
    }
    lca.build(0);
    for (int i = 0; i < n; ++i) {
      assert(lca.depth(i) == i);
      assert(lca.parent(i) == (i == 0 ? -1 : i - 1));
    }
    assert(lca.lca(n - 1, n - 2) == n - 2);
    assert(lca.lca(2345, 16789) == 2345);
    assert(lca.lca(2345, 16789, n - 1) == 16789);
    assert(lca.dist(10, n - 1) == n - 11);
    assert(lca.up(n - 1, 10000) == n - 1 - 10000);
    assert(lca.up(n - 1, n) == -1);
    assert(lca.jump(100, 19000, 12345) == 12445);
    assert(lca.jump(19000, 100, 12345) == 19000 - 12345);
    assert(lca.jump(0, n - 1, n) == -1);
    assert(lca.on_path(10000, 100, 19000));
    assert(!lca.on_path(50, 100, 19000));
    assert(lca.is_ancestor(123, 19999));
    assert(!lca.is_ancestor(19999, 123));

    // Middle root
    lca.build(10000);
    assert(lca.lca(0, n - 1) == 10000);
    assert(lca.dist(0, n - 1) == n - 1);
    assert(lca.up(0, 10000) == 10000);
    assert(lca.up(n - 1, n - 1 - 10000) == 10000);
    assert(lca.jump(0, n - 1, 12000) == 12000);
  }

  // Star graph (20,000 vertices)
  {
    int n = 20000;
    LowestCommonAncestor lca(n);
    for (int i = 1; i < n; ++i) {
      lca.add_edge(0, i);
    }
    lca.build(0);
    for (int i = 1; i < 1000; ++i) {
      assert(lca.lca(i, n - i) == 0);
      assert(lca.dist(i, n - i) == 2);
      assert(lca.jump(i, n - i, 1) == 0);
      assert(lca.jump(i, n - i, 2) == n - i);
      assert(lca.jump(i, n - i, 3) == -1);
      assert(lca.on_path(0, i, n - i));
    }
  }

  // Many small components built one-by-one via build(root)
  {
    int n = 10000;
    LowestCommonAncestor lca(n);
    for (int i = 0; i < 5000; i += 2) {
      lca.add_edge(i, i + 1);
    }
    for (int i = 0; i < 5000; i += 2) {
      lca.build(i);
    }
    for (int i = 5000; i < n; i += 2) {
      lca.add_edge(i, i + 1);
      lca.build(i + 1);
    }
    for (int i = 0; i < 5000; i += 2) {
      assert(lca.lca(i, i + 1) == i);
      assert(lca.parent(i + 1) == i);
      assert(lca.dist(i, i + 1) == 1);
    }
    for (int i = 5000; i < n; i += 2) {
      assert(lca.lca(i, i + 1) == i + 1);
      assert(lca.parent(i) == i + 1);
      assert(lca.dist(i, i + 1) == 1);
    }
  }
}

void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] { LowestCommonAncestor lca(-1); });
  expect_abort([] {
    LowestCommonAncestor lca(3);
    lca.add_edge(-1, 0);
  });
  expect_abort([] {
    LowestCommonAncestor lca(3);
    lca.add_edge(0, 3);
  });
  expect_abort([] {
    LowestCommonAncestor lca(3);
    lca.add_edge(1, 1);
  });
  expect_abort([] {
    LowestCommonAncestor lca(3);
    lca.build(-1);
  });
  expect_abort([] {
    LowestCommonAncestor lca(2);
    lca.add_edge(0, 1);
    lca.build(0);
    (void)lca.lca(-1, 0);
  });
  expect_abort([] {
    LowestCommonAncestor lca(2);
    lca.add_edge(0, 1);
    lca.build(0);
    (void)lca.up(0, -1);
  });
  expect_abort([] {
    LowestCommonAncestor lca(2);
    lca.add_edge(0, 1);
    lca.build(0);
    (void)lca.jump(0, 1, -1);
  });
#ifdef LIBRARY3372_DEBUG
  expect_abort([] {
    LowestCommonAncestor lca(4);
    lca.add_edge(0, 1);
    lca.add_edge(1, 0);
  });
  expect_abort([] {
    LowestCommonAncestor lca(5);
    lca.add_edge(0, 1);
    lca.add_edge(1, 2);
    lca.add_edge(2, 0);
  });
  expect_abort([] {
    LowestCommonAncestor lca(3);
    (void)lca.lca(0, 0);
  });
  expect_abort([] {
    LowestCommonAncestor lca(3);
    (void)lca.parent(0);
  });
  expect_abort([] {
    LowestCommonAncestor lca(3);
    (void)lca.depth(0);
  });
  expect_abort([] {
    LowestCommonAncestor lca(4);
    lca.add_edge(0, 1);
    lca.add_edge(2, 3);
    lca.build(0);
    lca.build(2);
    (void)lca.lca(0, 2);
  });
  expect_abort([] {
    LowestCommonAncestor lca(4);
    lca.add_edge(0, 1);
    lca.add_edge(2, 3);
    lca.build(0);
    lca.build(2);
    (void)lca.lca(0, 1, 2);
  });
  expect_abort([] {
    LowestCommonAncestor lca(4);
    lca.add_edge(0, 1);
    lca.add_edge(2, 3);
    lca.build(0);
    lca.build(2);
    (void)lca.jump(0, 2, 1);
  });
  expect_abort([] {
    LowestCommonAncestor lca(4);
    lca.add_edge(0, 1);
    lca.add_edge(2, 3);
    lca.build(0);
    lca.build(2);
    (void)lca.is_ancestor(0, 2);
  });
  expect_abort([] {
    LowestCommonAncestor lca(4);
    lca.add_edge(0, 1);
    lca.add_edge(2, 3);
    lca.build(0);
    lca.build(2);
    (void)lca.on_path(2, 0, 1);
  });
  expect_abort([] {
    LowestCommonAncestor lca(3);
    lca.add_edge(0, 1);
    lca.build(0);
    lca.add_edge(1, 2);
    (void)lca.lca(0, 1);
  });
#endif
#endif
}

}  // namespace

int main() {
  test_invalid_inputs();
  test_empty_and_single();
  test_bit_boundaries();
  test_random_trees_and_forests();
  test_incremental_build_and_queries_after_add_edge();
  test_deep_line_and_star();
  return 0;
}
