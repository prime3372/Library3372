// Repository: Library3372
// File: benchmarks/tree/heavy_light_decomposition/solutions/naive.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/heavy_light_decomposition/solutions/naive.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

struct Affine {
  unsigned int a;
  unsigned int b;
};

struct Query {
  int type;
  int a;
  int b;
  unsigned int c;
  unsigned int d;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m, q, root;
  std::cin >> n >> m >> q >> root;
  if (n > 2000 || q > 5000) {
    std::cout << "skip N > 2000 or Q > 5000\n";
    return 0;
  }

  std::vector<std::pair<int, int>> raw_edges(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> raw_edges[i].first >> raw_edges[i].second;
  }
  std::vector<Affine> val_v(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> val_v[i].a >> val_v[i].b;
  }
  std::vector<Affine> val_e(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> val_e[i].a >> val_e[i].b;
  }

  std::vector<Query> queries(q);
  for (int i = 0; i < q; ++i) {
    Query& qry = queries[i];
    std::cin >> qry.type;
    if (qry.type == 0 || qry.type == 1) {
      std::cin >> qry.a >> qry.c >> qry.d;
    } else if (qry.type == 2 || qry.type == 3) {
      std::cin >> qry.a >> qry.b >> qry.c;
    } else {
      std::cin >> qry.a;
    }
  }

  library3372::internal::Timer timer;
  std::vector<std::vector<std::pair<int, int>>> adj(n);
  for (int i = 0; i < m; ++i) {
    auto [u, v] = raw_edges[i];
    adj[u].emplace_back(v, i);
    adj[v].emplace_back(u, i);
  }
  std::vector<int> parent(n, -1);
  std::vector<int> parent_edge(n, -1);
  std::vector<int> depth(n, -1);
  auto root_comp = [&](int r) {
    std::vector<int> stk = {r};
    depth[r] = 0;
    while (!stk.empty()) {
      int u = stk.back();
      stk.pop_back();
      for (auto [v, eid] : adj[u]) {
        if (v == parent[u]) continue;
        parent[v] = u;
        parent_edge[v] = eid;
        depth[v] = depth[u] + 1;
        stk.push_back(v);
      }
    }
  };
  if (root == -1) {
    for (int r = 0; r < n; ++r) {
      if (depth[r] == -1) root_comp(r);
    }
  } else {
    root_comp(root);
  }
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const Query& qry : queries) {
    if (qry.type == 0) {
      val_v[qry.a] = {qry.c, qry.d};
    } else if (qry.type == 1) {
      val_e[qry.a] = {qry.c, qry.d};
    } else if (qry.type == 2 || qry.type == 3) {
      int u = qry.a;
      int v = qry.b;
      unsigned int x = qry.c;
      std::vector<int> up_vs, down_vs, up_es, down_es;
      while (depth[u] > depth[v]) {
        up_vs.push_back(u);
        up_es.push_back(parent_edge[u]);
        u = parent[u];
      }
      while (depth[v] > depth[u]) {
        down_vs.push_back(v);
        down_es.push_back(parent_edge[v]);
        v = parent[v];
      }
      while (u != v) {
        up_vs.push_back(u);
        up_es.push_back(parent_edge[u]);
        u = parent[u];
        down_vs.push_back(v);
        down_es.push_back(parent_edge[v]);
        v = parent[v];
      }
      if (qry.type == 2) {
        for (int w : up_vs) {
          x = val_v[w].a * x + val_v[w].b;
        }
        x = val_v[u].a * x + val_v[u].b;
        for (int i = (int)down_vs.size() - 1; i >= 0; --i) {
          int w = down_vs[i];
          x = val_v[w].a * x + val_v[w].b;
        }
      } else {
        for (int eid : up_es) {
          x = val_e[eid].a * x + val_e[eid].b;
        }
        for (int i = (int)down_es.size() - 1; i >= 0; --i) {
          int eid = down_es[i];
          x = val_e[eid].a * x + val_e[eid].b;
        }
      }
      ans_hash =
          library3372::internal::hash_combine(ans_hash, (unsigned long long)x);
    } else {
      unsigned long long sum = 0;
      std::vector<int> stk = {qry.a};
      while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        if (qry.type == 4) sum += val_v[u].b;
        for (auto [v, eid] : adj[u]) {
          if (v == parent[u]) continue;
          if (qry.type == 5) sum += val_e[eid].b;
          stk.push_back(v);
        }
      }
      ans_hash = library3372::internal::hash_combine(ans_hash, sum);
    }
  }
  double queries_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time queries " << queries_sec << "\n";
  return 0;
}
