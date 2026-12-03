// Repository: Library3372
// File: benchmarks/tree/lowest_common_ancestor/solutions/naive.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/lowest_common_ancestor/solutions/naive.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <queue>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

struct Query {
  int type;
  int a;
  int b;
  int c;
};

int naive_lca(const std::vector<int>& parent, const std::vector<int>& depth,
              int u, int v) {
  while (depth[u] > depth[v]) u = parent[u];
  while (depth[v] > depth[u]) v = parent[v];
  while (u != v) {
    u = parent[u];
    v = parent[v];
  }
  return u;
}

int naive_up(const std::vector<int>& parent, const std::vector<int>& depth,
             int v, int k) {
  if (k > depth[v]) return -1;
  for (int i = 0; i < k; ++i) {
    v = parent[v];
  }
  return v;
}

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m, q, root;
  std::cin >> n >> m >> q >> root;
  if (n > 5000 || q > 5000) {
    std::cout << "skip N > 5000 or Q > 5000\n";
    return 0;
  }

  std::vector<std::vector<int>> adj(n);
  for (int i = 0; i < m; ++i) {
    int u, v;
    std::cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  std::vector<Query> queries(q);
  for (int i = 0; i < q; ++i) {
    Query& qry = queries[i];
    std::cin >> qry.type;
    if (qry.type == 0 || qry.type == 2 || qry.type == 4) {
      std::cin >> qry.a >> qry.b;
    } else {
      std::cin >> qry.a >> qry.b >> qry.c;
    }
  }

  library3372::internal::Timer timer;
  std::vector<int> parent(n, -1);
  std::vector<int> depth(n, -1);
  std::queue<int> que;
  depth[root] = 0;
  que.push(root);
  while (!que.empty()) {
    int u = que.front();
    que.pop();
    for (int v : adj[u]) {
      if (depth[v] == -1) {
        parent[v] = u;
        depth[v] = depth[u] + 1;
        que.push(v);
      }
    }
  }
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const Query& qry : queries) {
    int res = 0;
    if (qry.type == 0) {
      res = naive_lca(parent, depth, qry.a, qry.b);
    } else if (qry.type == 1) {
      res = naive_lca(parent, depth, qry.a, qry.b) ^
            naive_lca(parent, depth, qry.a, qry.c) ^
            naive_lca(parent, depth, qry.b, qry.c);
    } else if (qry.type == 2) {
      int w = naive_lca(parent, depth, qry.a, qry.b);
      res = depth[qry.a] + depth[qry.b] - 2 * depth[w];
    } else if (qry.type == 3) {
      int w1 = naive_lca(parent, depth, qry.b, qry.c);
      int d_vw = depth[qry.b] + depth[qry.c] - 2 * depth[w1];
      int w2 = naive_lca(parent, depth, qry.a, qry.b);
      int d_uv = depth[qry.a] + depth[qry.b] - 2 * depth[w2];
      int w3 = naive_lca(parent, depth, qry.a, qry.c);
      int d_uw = depth[qry.a] + depth[qry.c] - 2 * depth[w3];
      res = (d_uv + d_uw == d_vw) ? 1 : 0;
    } else if (qry.type == 4) {
      res = naive_up(parent, depth, qry.a, qry.b);
    } else {
      int w = naive_lca(parent, depth, qry.a, qry.b);
      int d1 = depth[qry.a] - depth[w];
      int d2 = depth[qry.b] - depth[w];
      if (qry.c > d1 + d2) {
        res = -1;
      } else if (qry.c <= d1) {
        res = naive_up(parent, depth, qry.a, qry.c);
      } else {
        res = naive_up(parent, depth, qry.b, d1 + d2 - qry.c);
      }
    }
    ans_hash = library3372::internal::hash_combine(
        ans_hash, (unsigned long long)(res + 1));
  }
  double queries_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time queries " << queries_sec << "\n";
  return 0;
}
