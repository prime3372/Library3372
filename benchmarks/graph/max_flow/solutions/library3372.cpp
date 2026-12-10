// Repository: Library3372
// File: benchmarks/graph/max_flow/solutions/library3372.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/max_flow/solutions/library3372.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/graph/max_flow.hpp"
#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

struct RawEdge {
  int u;
  int v;
  long long c;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m, s, t;
  std::cin >> n >> m >> s >> t;
  std::vector<RawEdge> raw_edges(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> raw_edges[i].u >> raw_edges[i].v >> raw_edges[i].c;
  }

  library3372::internal::Timer timer;
  library3372::MaxFlow<long long> mf(n);
  for (const auto& e : raw_edges) {
    mf.add_edge(e.u, e.v, e.c);
  }
  double build_sec = timer.elapsed();

  timer.reset();
  long long flow_val = mf.flow(s, t);
  double flow_sec = timer.elapsed();

  timer.reset();
  auto es = mf.edges();
  auto cut = mf.min_cut(s, t);
  double post_sec = timer.elapsed();

  if ((int)es.size() != m || (int)cut.size() != n) return 1;
  if (!cut[s] || (s != t && cut[t])) return 1;
  std::vector<long long> net(n, 0);
  std::vector<std::vector<int>> res_adj(n);
  long long cut_cap = 0;
  for (int i = 0; i < m; ++i) {
    const auto& e = es[i];
    if (e.from != raw_edges[i].u || e.to != raw_edges[i].v ||
        e.cap != raw_edges[i].c) {
      return 1;
    }
    if (e.flow < 0 || e.flow > e.cap) return 1;
    if (e.from != e.to) {
      net[e.from] += e.flow;
      net[e.to] -= e.flow;
      if (e.flow < e.cap) res_adj[e.from].push_back(e.to);
      if (e.flow > 0) res_adj[e.to].push_back(e.from);
    }
    if (cut[e.from] && !cut[e.to]) {
      if (e.flow != e.cap) return 1;
      cut_cap += e.cap;
    }
    if (!cut[e.from] && cut[e.to] && e.flow != 0) return 1;
  }
  if (net[s] != flow_val || net[t] != -flow_val || cut_cap != flow_val) {
    return 1;
  }
  for (int v = 0; v < n; ++v) {
    if (v != s && v != t && net[v] != 0) return 1;
  }
  std::vector<bool> reachable(n, false);
  std::vector<int> que;
  que.reserve(n);
  reachable[s] = true;
  que.push_back(s);
  for (int head = 0; head < (int)que.size(); ++head) {
    int u = que[head];
    for (int v : res_adj[u]) {
      if (!reachable[v]) {
        reachable[v] = true;
        que.push_back(v);
      }
    }
  }
  if (reachable != cut) return 1;

  long long out_s = net[s];

  unsigned long long ans_hash = (unsigned long long)flow_val;
  ans_hash =
      library3372::internal::hash_combine(ans_hash, (unsigned long long)out_s);
  for (bool in_s : cut) {
    ans_hash =
        library3372::internal::hash_combine(ans_hash, in_s ? 1ULL : 0ULL);
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time build " << build_sec << '\n';
  std::cout << "time flow " << flow_sec << '\n';
  std::cout << "time post " << post_sec << '\n';
  return 0;
}
