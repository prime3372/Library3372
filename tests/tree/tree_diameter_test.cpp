// Repository: Library3372
// File: tests/tree/tree_diameter_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/tree/tree_diameter_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/tree/tree_diameter.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <queue>
#include <random>
#include <utility>
#include <vector>

namespace {

using library3372::TreeDiameter;

struct RawEdge {
  int u;
  int v;
};

struct NaiveForest {
  int n;
  std::vector<RawEdge> edges;
  std::vector<std::vector<std::pair<int, int>>> adj;

  explicit NaiveForest(int n_in) : n(n_in), adj(n_in) {}

  int add_edge(int u, int v) {
    int id = (int)edges.size();
    edges.push_back({u, v});
    adj[u].emplace_back(v, id);
    adj[v].emplace_back(u, id);
    return id;
  }

  std::vector<int> bfs_dist(int s, std::vector<int>& out_comp) const {
    std::vector<int> dist(n, -1);
    std::queue<int> q;
    dist[s] = 0;
    q.push(s);
    out_comp.clear();
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      out_comp.push_back(u);
      for (auto [v, eid] : adj[u]) {
        (void)eid;
        if (dist[v] == -1) {
          dist[v] = dist[u] + 1;
          q.push(v);
        }
      }
    }
    return dist;
  }

  std::vector<int> verify_component(const TreeDiameter& td, int r) const {
    std::vector<int> comp;
    bfs_dist(r, comp);
    int k = (int)comp.size();
    std::vector<std::vector<int>> all_dist(k);
    std::vector<int> ecc(k, 0);
    int true_diam = 0;
    int true_rad = n;
    std::vector<int> dummy_comp;
    for (int i = 0; i < k; ++i) {
      all_dist[i] = bfs_dist(comp[i], dummy_comp);
      for (int j = 0; j < k; ++j) {
        int d = all_dist[i][comp[j]];
        ecc[i] = std::max(ecc[i], d);
      }
      true_diam = std::max(true_diam, ecc[i]);
      true_rad = std::min(true_rad, ecc[i]);
    }

    std::vector<int> true_centers;
    for (int i = 0; i < k; ++i) {
      if (ecc[i] == true_rad) true_centers.push_back(comp[i]);
    }
    std::sort(true_centers.begin(), true_centers.end());
    assert((int)true_centers.size() == ((true_diam & 1) != 0 ? 2 : 1));

    auto base_ep = td.endpoints(r);
    auto base_pv = td.path_vertex(r);
    auto base_pe = td.path_edge(r);
    auto base_centers = td.centers(r);
    auto base_groups = td.endpoint_groups(r);

    assert(td.diameter(r) == true_diam);
    assert((int)base_pv.size() == true_diam + 1);
    assert((int)base_pe.size() == true_diam);
    assert(base_pv.front() == base_ep.first);
    assert(base_pv.back() == base_ep.second);

    std::vector<int> comp_sorted = comp;
    std::sort(comp_sorted.begin(), comp_sorted.end());
    assert(std::binary_search(comp_sorted.begin(), comp_sorted.end(),
                              base_ep.first));
    assert(std::binary_search(comp_sorted.begin(), comp_sorted.end(),
                              base_ep.second));
    {
      std::vector<int> d_from_a = bfs_dist(base_ep.first, dummy_comp);
      assert(d_from_a[base_ep.second] == true_diam);
    }

    std::vector<int> pv_sorted = base_pv;
    std::sort(pv_sorted.begin(), pv_sorted.end());
    assert(std::unique(pv_sorted.begin(), pv_sorted.end()) == pv_sorted.end());
    for (int v : base_pv) {
      assert(std::binary_search(comp_sorted.begin(), comp_sorted.end(), v));
    }

    for (int i = 0; i < true_diam; ++i) {
      int u = base_pv[i];
      int v = base_pv[i + 1];
      int eid = base_pe[i];
      assert(0 <= eid && eid < (int)edges.size());
      RawEdge e = edges[eid];
      assert((e.u == u && e.v == v) || (e.u == v && e.v == u));
    }

    std::vector<int> centers_sorted = base_centers;
    std::sort(centers_sorted.begin(), centers_sorted.end());
    assert(centers_sorted == true_centers);
    if ((true_diam & 1) == 0) {
      assert((int)base_centers.size() == 1);
      assert(base_centers[0] == base_pv[true_diam / 2]);
    } else {
      assert((int)base_centers.size() == 2);
      assert(base_centers[0] == base_pv[true_diam / 2]);
      assert(base_centers[1] == base_pv[true_diam / 2 + 1]);
    }

    if (true_diam == 0) {
      assert((base_groups == std::vector<std::vector<int>>{{r}}));
    } else {
      assert((int)base_groups.size() >= 2);
      if ((true_diam & 1) != 0) assert((int)base_groups.size() == 2);
      std::vector<int> seen_verts;
      for (const auto& g : base_groups) {
        assert(!g.empty());
        for (int v : g) {
          assert(std::binary_search(comp_sorted.begin(), comp_sorted.end(), v));
          seen_verts.push_back(v);
        }
      }
      std::sort(seen_verts.begin(), seen_verts.end());
      assert(std::unique(seen_verts.begin(), seen_verts.end()) ==
             seen_verts.end());

      std::vector<std::pair<int, int>> true_pairs;
      for (int i = 0; i < k; ++i) {
        for (int j = i + 1; j < k; ++j) {
          if (all_dist[i][comp[j]] == true_diam) {
            int u = comp[i];
            int w = comp[j];
            if (u > w) std::swap(u, w);
            true_pairs.emplace_back(u, w);
          }
        }
      }
      std::sort(true_pairs.begin(), true_pairs.end());

      std::vector<std::pair<int, int>> got_pairs;
      for (int gi = 0; gi < (int)base_groups.size(); ++gi) {
        for (int gj = gi + 1; gj < (int)base_groups.size(); ++gj) {
          for (int u : base_groups[gi]) {
            for (int w : base_groups[gj]) {
              int a = u;
              int b = w;
              if (a > b) std::swap(a, b);
              got_pairs.emplace_back(a, b);
            }
          }
        }
      }
      std::sort(got_pairs.begin(), got_pairs.end());
      assert(got_pairs == true_pairs);
    }

    for (int i = 0; i < k; ++i) {
      int v = comp[i];
      assert(td.diameter(v) == true_diam);
      assert(td.endpoints(v) == base_ep);
      assert(td.path_vertex(v) == base_pv);
      assert(td.path_edge(v) == base_pe);
      assert(td.centers(v) == base_centers);
      assert(td.endpoint_groups(v) == base_groups);
      assert(td.eccentricity(v) == ecc[i]);
      int f = td.farthest(v);
      assert(std::binary_search(comp_sorted.begin(), comp_sorted.end(), f));
      assert(all_dist[i][f] == ecc[i]);
    }
    return comp;
  }

  void verify(const TreeDiameter& td) const {
    std::vector<signed char> vis(n, 0);
    for (int r = 0; r < n; ++r) {
      if (vis[r] != 0) continue;
      std::vector<int> comp = verify_component(td, r);
      for (int v : comp) vis[v] = 1;
    }
  }
};

void test_edge_cases() {
  {
    TreeDiameter td;
    td.build();
    td.build();
  }
  {
    TreeDiameter td(0);
    td.build();
    td.build();
  }
  {
    TreeDiameter td(1);
    td.build(0);
    td.build(0);
    td.build();
    assert(td.diameter(0) == 0);
    assert((td.endpoints(0) == std::pair<int, int>{0, 0}));
    assert((td.path_vertex(0) == std::vector<int>{0}));
    assert(td.path_edge(0).empty());
    assert(td.eccentricity(0) == 0);
    assert(td.farthest(0) == 0);
    assert((td.centers(0) == std::vector<int>{0}));
    assert((td.endpoint_groups(0) == std::vector<std::vector<int>>{{0}}));
  }
  {
    int n = 7;
    TreeDiameter td(n);
    NaiveForest nf(n);
    td.build();
    nf.verify(td);
  }
}

void test_standard_shapes() {
  for (int n : {2, 3, 4, 5, 10, 15}) {
    // Path graph
    {
      TreeDiameter td(n);
      NaiveForest nf(n);
      for (int i = 0; i + 1 < n; ++i) {
        int e1 = td.add_edge(i, i + 1);
        int e2 = nf.add_edge(i, i + 1);
        assert(e1 == e2);
      }
      td.build();
      nf.verify(td);
    }
    // Star graph
    {
      TreeDiameter td(n);
      NaiveForest nf(n);
      for (int i = 1; i < n; ++i) {
        td.add_edge(0, i);
        nf.add_edge(0, i);
      }
      td.build();
      nf.verify(td);
    }
    // Binary tree
    {
      TreeDiameter td(n);
      NaiveForest nf(n);
      for (int i = 1; i < n; ++i) {
        td.add_edge((i - 1) / 2, i);
        nf.add_edge((i - 1) / 2, i);
      }
      td.build();
      nf.verify(td);
    }
  }
}

void test_partial_and_incremental_build() {
  int n = 12;
  TreeDiameter td(n);
  NaiveForest nf(n);

  // Component A: 0-1-2, Component B: 3-4, Component C: 5-6-7-8, Isolated: 9..11
  std::vector<RawEdge> initial = {{0, 1}, {1, 2}, {3, 4},
                                  {5, 6}, {6, 7}, {7, 8}};
  for (auto [u, v] : initial) {
    int e1 = td.add_edge(u, v);
    int e2 = nf.add_edge(u, v);
    assert(e1 == e2);
  }

  // Build only Component A and isolated vertex 9
  td.build(1);
  nf.verify_component(td, 0);
  // Idempotent rebuild on another vertex of the same component
  td.build(2);
  nf.verify_component(td, 1);

  td.build(9);
  nf.verify_component(td, 9);

  // Add edges to unbuilt components; built components A and {9} stay valid
  assert(td.add_edge(10, 11) == nf.add_edge(10, 11));
  nf.verify_component(td, 2);
  nf.verify_component(td, 9);

  // Merge Component A (built) and Component C (unbuilt)
  assert(td.add_edge(2, 5) == nf.add_edge(2, 5));
  // Component {9} is unaffected
  nf.verify_component(td, 9);

  // Rebuild merged component from a vertex in C
  td.build(8);
  nf.verify_component(td, 0);
  nf.verify_component(td, 9);

  // Build remaining components with build()
  td.build();
  td.build();
  nf.verify(td);

  // Merge Component B and merged A+C, then rebuild only that via build(3)
  assert(td.add_edge(4, 0) == nf.add_edge(4, 0));
  nf.verify_component(td, 9);
  nf.verify_component(td, 10);
  td.build(3);
  nf.verify(td);
}

void test_random_forests() {
  std::mt19937_64 rng(0x3a91c4e82f1b7d05ULL);
  for (int trial = 0; trial < 400; ++trial) {
    int n = (int)(rng() % 50ULL) + 1;
    std::vector<int> perm(n);
    std::iota(perm.begin(), perm.end(), 0);
    std::shuffle(perm.begin(), perm.end(), rng);

    std::vector<int> parent(n);
    std::iota(parent.begin(), parent.end(), 0);
    auto find_root = [&](auto& self, int x) -> int {
      return parent[x] == x ? x : parent[x] = self(self, parent[x]);
    };

    int target_edges = (n == 1) ? 0 : (int)(rng() % (unsigned long long)n);
    std::vector<RawEdge> extra_edges;
    TreeDiameter td(n);
    NaiveForest nf(n);

    int added = 0;
    for (int attempt = 0; attempt < n * 4 && added < target_edges; ++attempt) {
      int u = (int)(rng() % (unsigned long long)n);
      int v = (int)(rng() % (unsigned long long)n);
      int ru = find_root(find_root, u);
      int rv = find_root(find_root, v);
      if (ru == rv) continue;
      parent[ru] = rv;
      int pu = perm[u];
      int pv = perm[v];
      if ((rng() & 1ULL) != 0ULL) std::swap(pu, pv);
      if (added >= target_edges * 3 / 4) {
        extra_edges.push_back({pu, pv});
      } else {
        int e1 = td.add_edge(pu, pv);
        int e2 = nf.add_edge(pu, pv);
        assert(e1 == e2);
      }
      ++added;
    }

    int probes = std::min(n, 5);
    for (int p = 0; p < probes; ++p) {
      int v = (int)(rng() % (unsigned long long)n);
      td.build(v);
      nf.verify_component(td, v);
    }

    for (auto [u, v] : extra_edges) {
      int e1 = td.add_edge(u, v);
      int e2 = nf.add_edge(u, v);
      assert(e1 == e2);
    }
    if (!extra_edges.empty()) {
      int v = extra_edges[0].u;
      td.build(v);
      nf.verify_component(td, v);
    }

    td.build();
    nf.verify(td);
  }
}

void test_copy_and_move() {
  TreeDiameter orig(5);
  orig.add_edge(0, 1);
  orig.add_edge(1, 2);
  orig.add_edge(2, 3);
  orig.build(0);

  TreeDiameter copy_ctor(orig);
  TreeDiameter copy_assign;
  copy_assign = copy_ctor;
  copy_assign = *&copy_assign;

  TreeDiameter chain1;
  TreeDiameter chain2;
  chain1 = chain2 = orig;

  assert(copy_ctor.diameter(0) == 3);
  copy_assign.build(4);
  assert(copy_assign.diameter(4) == 0);
  assert(chain1.diameter(2) == 3);
  assert(chain2.diameter(2) == 3);

  TreeDiameter moved_ctor(std::move(copy_ctor));
  assert(moved_ctor.diameter(1) == 3);

  // Reassign moved-from object and verify it works normally
  copy_ctor = chain1;
  assert(copy_ctor.diameter(3) == 3);
  copy_ctor.add_edge(3, 4);
  copy_ctor.build(4);
  assert(copy_ctor.diameter(0) == 4);

  TreeDiameter moved_assign;
  moved_assign = std::move(chain2);
  assert(moved_assign.diameter(0) == 3);
  chain2 = moved_assign;
  assert(chain2.centers(0) == orig.centers(0));
  assert(chain2.centers(0).size() == 2);
}

void test_large_tree_and_many_small_components() {
  {
    int n = 100000;
    TreeDiameter td(n);
    for (int i = 0; i + 1 < n; ++i) {
      td.add_edge(i, i + 1);
    }
    td.build(0);
    assert(td.diameter(0) == n - 1);
    assert(td.eccentricity(0) == n - 1);
    assert(td.eccentricity(n - 1) == n - 1);
    assert(td.eccentricity(n / 2) == n / 2);
    assert((int)td.path_vertex(0).size() == n);
    assert((int)td.path_edge(0).size() == n - 1);
    auto groups = td.endpoint_groups(0);
    assert((int)groups.size() == 2);
  }
  {
    int n = 100000;
    TreeDiameter td(n);
    for (int i = 1; i < n; ++i) {
      td.add_edge(0, i);
    }
    td.build(0);
    assert(td.diameter(0) == 2);
    auto groups = td.endpoint_groups(0);
    assert((int)groups.size() == n - 1);
  }
  {
    int n = 100000;
    TreeDiameter td(n);
    for (int i = 0; i + 1 < n; i += 2) {
      td.add_edge(i, i + 1);
    }
    for (int i = 0; i < n; i += 2) {
      td.build(i);
      assert(td.diameter(i) == 1);
      assert(td.diameter(i + 1) == 1);
      assert((int)td.endpoint_groups(i).size() == 2);
    }
  }
}

}  // namespace

int main() {
  test_edge_cases();
  test_standard_shapes();
  test_partial_and_incremental_build();
  test_random_forests();
  test_copy_and_move();
  test_large_tree_and_many_small_components();
  return 0;
}
