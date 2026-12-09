// Repository: Library3372
// File: benchmarks/tree/level_ancestor/solutions/binary_lifting.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/level_ancestor/solutions/binary_lifting.cpp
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

class BinaryLifting {
 public:
  BinaryLifting(int n, const std::vector<std::vector<int>>& adj)
      : n_(n), log_(1), depth_(n, 0) {
    while ((1 << log_) <= n_) ++log_;
    up_.assign(log_, std::vector<int>(n_, -1));

    std::queue<int> que;
    que.push(0);
    while (!que.empty()) {
      int v = que.front();
      que.pop();
      for (int to : adj[v]) {
        if (to == up_[0][v]) continue;
        up_[0][to] = v;
        depth_[to] = depth_[v] + 1;
        que.push(to);
      }
    }
    for (int k = 0; k + 1 < log_; ++k) {
      for (int v = 0; v < n_; ++v) {
        int p = up_[k][v];
        up_[k + 1][v] = (p == -1) ? -1 : up_[k][p];
      }
    }
  }

  int up(int v, int k) const {
    if (k > depth_[v]) return -1;
    for (int b = 0; k > 0; ++b, k >>= 1) {
      if ((k & 1) != 0) v = up_[b][v];
    }
    return v;
  }

  int lca(int u, int v) const {
    if (depth_[u] < depth_[v]) std::swap(u, v);
    u = up(u, depth_[u] - depth_[v]);
    if (u == v) return u;
    for (int k = log_ - 1; k >= 0; --k) {
      if (up_[k][u] != up_[k][v]) {
        u = up_[k][u];
        v = up_[k][v];
      }
    }
    return up_[0][u];
  }

  int jump(int u, int v, int k) const {
    int w = lca(u, v);
    int d1 = depth_[u] - depth_[w];
    if (k <= d1) return up(u, k);
    int d = d1 + depth_[v] - depth_[w];
    if (k > d) return -1;
    return up(v, d - k);
  }

 private:
  int n_;
  int log_;
  std::vector<int> depth_;
  std::vector<std::vector<int>> up_;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  std::cin >> n >> q;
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
  BinaryLifting solver(n, adj);
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const Query& qry : queries) {
    int res = 0;
    if (qry.type == 0) {
      res = solver.up(qry.a, qry.b);
    } else {
      res = solver.jump(qry.a, qry.b, qry.c);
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
