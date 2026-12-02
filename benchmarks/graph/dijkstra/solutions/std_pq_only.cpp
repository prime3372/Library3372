// Repository: Library3372
// File: benchmarks/graph/dijkstra/solutions/std_pq_only.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/dijkstra/solutions/std_pq_only.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <functional>
#include <iostream>
#include <queue>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

struct RawEdge {
  int u;
  int v;
  long long c;
};

struct Edge {
  int to;
  long long c;
};

struct Node {
  long long d;
  int v;
  bool operator>(const Node& rhs) const { return d > rhs.d; }
};

constexpr long long kInf = 4000000000000000000LL;

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m, s;
  std::cin >> n >> m >> s;
  std::vector<RawEdge> raw_edges(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> raw_edges[i].u >> raw_edges[i].v >> raw_edges[i].c;
  }

  library3372::internal::Timer timer;
  std::vector<RawEdge> edges;
  for (const auto& e : raw_edges) {
    edges.push_back(e);
  }
  double build_sec = timer.elapsed();

  timer.reset();
  std::vector<int> start(n + 1, 0);
  for (const auto& e : edges) {
    if (e.u != e.v) ++start[e.u + 1];
  }
  for (int i = 0; i < n; ++i) {
    start[i + 1] += start[i];
  }
  std::vector<Edge> elist(start[n]);
  std::vector<int> cur = start;
  for (const auto& e : edges) {
    if (e.u != e.v) elist[cur[e.u]++] = {e.v, e.c};
  }

  std::vector<long long> dist(n, kInf);
  std::vector<int> prev(n, -1);
  std::vector<Node> buf;
  buf.reserve(n);
  std::priority_queue<Node, std::vector<Node>, std::greater<>> pq(
      std::greater<>{}, std::move(buf));
  dist[s] = 0;
  pq.push({0, s});
  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();
    if (d != dist[u]) continue;
    for (int i = start[u], end = start[u + 1]; i < end; ++i) {
      const Edge& e = elist[i];
      long long nd = d + e.c;
      if (nd < dist[e.to]) {
        dist[e.to] = nd;
        prev[e.to] = u;
        pq.push({nd, e.to});
      }
    }
  }
  double solve_sec = timer.elapsed();

  unsigned long long ans_hash = 0ULL;
  for (int v = 0; v < n; ++v) {
    unsigned long long val =
        (dist[v] == kInf) ? ~0ULL : (unsigned long long)dist[v];
    ans_hash = library3372::internal::hash_combine(ans_hash, val);
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time build " << build_sec << '\n';
  std::cout << "time solve " << solve_sec << '\n';
  return 0;
}
