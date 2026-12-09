// Repository: Library3372
// File: benchmarks/tree/level_ancestor/solutions/naive.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/level_ancestor/solutions/naive.cpp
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
  while (k > 0) {
    v = parent[v];
    --k;
  }
  return v;
}

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  std::cin >> n >> q;
  if ((long long)n * q > 20000000LL) {
    std::cout << "skip N * Q > 2e7\n";
    return 0;
  }
  int m = n - 1;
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
    if (qry.type == 0) {
      std::cin >> qry.a >> qry.b;
    } else {
      std::cin >> qry.a >> qry.b >> qry.c;
    }
  }

  library3372::internal::Timer timer;
  std::vector<int> parent(n, -1);
  std::vector<int> depth(n, 0);
  std::queue<int> que;
  que.push(0);
  while (!que.empty()) {
    int v = que.front();
    que.pop();
    for (int to : adj[v]) {
      if (to == parent[v]) continue;
      parent[to] = v;
      depth[to] = depth[v] + 1;
      que.push(to);
    }
  }
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const Query& qry : queries) {
    int res = 0;
    if (qry.type == 0) {
      res = naive_up(parent, depth, qry.a, qry.b);
    } else {
      int x = naive_lca(parent, depth, qry.a, qry.b);
      int d1 = depth[qry.a] - depth[x];
      int d2 = depth[qry.b] - depth[x];
      if (qry.c <= d1) {
        res = naive_up(parent, depth, qry.a, qry.c);
      } else {
        res = naive_up(parent, depth, qry.b, d1 + d2 - qry.c);
      }
    }
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)res);
  }
  double queries_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time queries " << queries_sec << "\n";
  return 0;
}
