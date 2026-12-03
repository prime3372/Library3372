// Repository: Library3372
// File: benchmarks/graph/two_sat/solutions/kosaraju.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/two_sat/solutions/kosaraju.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"

namespace {

struct Clause {
  int i;
  bool f;
  int j;
  bool g;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m;
  std::cin >> n >> m;
  std::vector<Clause> clauses(m);
  for (int k = 0; k < m; ++k) {
    int f, g;
    std::cin >> clauses[k].i >> f >> clauses[k].j >> g;
    clauses[k].f = f != 0;
    clauses[k].g = g != 0;
  }

  library3372::internal::Timer timer;
  int vn = 2 * n;
  std::vector<std::vector<int>> adj(vn);
  std::vector<std::vector<int>> radj(vn);
  for (const auto& c : clauses) {
    int u1 = 2 * c.i + (c.f ? 0 : 1);
    int v1 = 2 * c.j + (c.g ? 1 : 0);
    int u2 = 2 * c.j + (c.g ? 0 : 1);
    int v2 = 2 * c.i + (c.f ? 1 : 0);
    adj[u1].push_back(v1);
    radj[v1].push_back(u1);
    adj[u2].push_back(v2);
    radj[v2].push_back(u2);
  }
  double add_sec = timer.elapsed();

  timer.reset();
  std::vector<signed char> vis(vn, 0);
  std::vector<int> order;
  order.reserve(vn);
  std::vector<std::pair<int, int>> stack;
  stack.reserve(vn);
  for (int s = 0; s < vn; ++s) {
    if (vis[s] != 0) continue;
    vis[s] = 1;
    stack.emplace_back(s, 0);
    while (!stack.empty()) {
      auto& [u, idx] = stack.back();
      if (idx < (int)adj[u].size()) {
        int v = adj[u][idx++];
        if (vis[v] == 0) {
          vis[v] = 1;
          stack.emplace_back(v, 0);
        }
      } else {
        order.push_back(u);
        stack.pop_back();
      }
    }
  }

  std::vector<int> comp(vn, -1);
  int cid = 0;
  std::vector<int> dfs_stk;
  dfs_stk.reserve(vn);
  for (int i = vn - 1; i >= 0; --i) {
    int s = order[i];
    if (comp[s] != -1) continue;
    comp[s] = cid;
    dfs_stk.push_back(s);
    while (!dfs_stk.empty()) {
      int u = dfs_stk.back();
      dfs_stk.pop_back();
      for (int v : radj[u]) {
        if (comp[v] == -1) {
          comp[v] = cid;
          dfs_stk.push_back(v);
        }
      }
    }
    ++cid;
  }

  bool sat = true;
  std::vector<bool> ans(n, false);
  for (int i = 0; i < n; ++i) {
    if (comp[2 * i] == comp[2 * i + 1]) {
      sat = false;
      break;
    }
    ans[i] = comp[2 * i] < comp[2 * i + 1];
  }
  double solve_sec = timer.elapsed();

  if (sat) {
    for (const auto& c : clauses) {
      if (ans[c.i] != c.f && ans[c.j] != c.g) return 1;
    }
  }

  std::cout << "hash " << (sat ? 1ULL : 0ULL) << "\n";
  std::cout << "time add " << add_sec << "\n";
  std::cout << "time solve " << solve_sec << "\n";
  return 0;
}
