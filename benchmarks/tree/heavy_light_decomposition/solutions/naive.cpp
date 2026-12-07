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

constexpr unsigned long long mod = 998244353ULL;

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

  int n, q;
  std::cin >> n >> q;
  if (n > 2000 || q > 5000) {
    std::cout << "skip N > 2000 or Q > 5000\n";
    return 0;
  }

  int m = n - 1;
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
    } else {
      std::cin >> qry.a >> qry.b >> qry.c;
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
  std::vector<int> stk = {0};
  depth[0] = 0;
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
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const Query& qry : queries) {
    if (qry.type == 0) {
      val_v[qry.a] = {qry.c, qry.d};
    } else if (qry.type == 1) {
      val_e[qry.a] = {qry.c, qry.d};
    } else {
      int u = qry.a;
      int v = qry.b;
      unsigned int x = (unsigned int)(qry.c % mod);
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
      auto apply_fn = [&](const Affine& fn, unsigned int cur) {
        return (unsigned int)(((unsigned long long)fn.a * cur + fn.b) % mod);
      };
      if (qry.type == 2) {
        for (int w : up_vs) {
          x = apply_fn(val_v[w], x);
        }
        x = apply_fn(val_v[u], x);
        for (int i = (int)down_vs.size() - 1; i >= 0; --i) {
          x = apply_fn(val_v[down_vs[i]], x);
        }
      } else {
        for (int eid : up_es) {
          x = apply_fn(val_e[eid], x);
        }
        for (int i = (int)down_es.size() - 1; i >= 0; --i) {
          x = apply_fn(val_e[down_es[i]], x);
        }
      }
      ans_hash =
          library3372::internal::hash_combine(ans_hash, (unsigned long long)x);
    }
  }
  double queries_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time queries " << queries_sec << "\n";
  return 0;
}
