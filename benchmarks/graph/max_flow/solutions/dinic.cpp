// Repository: Library3372
// File: benchmarks/graph/max_flow/solutions/dinic.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/max_flow/solutions/dinic.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

struct RawEdge {
  int u;
  int v;
  long long c;
};

class StandardDinic {
 public:
  struct Edge {
    int from;
    int to;
    long long cap;
    long long flow;
  };

  explicit StandardDinic(int n) : g_(n) {}

  void add_edge(int from, int to, long long cap) {
    int from_id = (int)g_[from].size();
    int to_id = (int)g_[to].size();
    if (from == to) ++to_id;
    pos_.emplace_back(from, from_id);
    g_[from].push_back({to, to_id, cap});
    g_[to].push_back({from, from_id, 0});
  }

  std::vector<Edge> edges() const {
    int m = (int)pos_.size();
    std::vector<Edge> result;
    result.reserve(m);
    for (int i = 0; i < m; ++i) {
      const InternalEdge& e = g_[pos_[i].first][pos_[i].second];
      const InternalEdge& re = g_[e.to][e.rev];
      result.push_back({pos_[i].first, e.to, e.cap + re.cap, re.cap});
    }
    return result;
  }

  long long flow(int s, int t) {
    int n = (int)g_.size();
    std::vector<int> level(n);
    std::vector<int> iter(n);
    std::vector<int> que(n);

    auto bfs = [&]() {
      std::fill(level.begin(), level.end(), -1);
      level[s] = 0;
      int qh = 0;
      int qt = 0;
      que[qt++] = s;
      while (qh < qt) {
        int v = que[qh++];
        for (const InternalEdge& e : g_[v]) {
          if (e.cap == 0 || level[e.to] >= 0) continue;
          level[e.to] = level[v] + 1;
          if (e.to == t) return;
          que[qt++] = e.to;
        }
      }
    };

    auto dfs = [&](auto& self, int v, long long up) -> long long {
      if (v == s) return up;
      long long res = 0;
      int lv = level[v];
      for (int& i = iter[v]; i < (int)g_[v].size(); ++i) {
        InternalEdge& e = g_[v][i];
        if (lv <= level[e.to] || g_[e.to][e.rev].cap == 0) continue;
        long long d = self(self, e.to, std::min(up - res, g_[e.to][e.rev].cap));
        if (d <= 0) continue;
        g_[v][i].cap += d;
        g_[e.to][e.rev].cap -= d;
        res += d;
        if (res == up) return res;
      }
      level[v] = n;
      return res;
    };

    long long total = 0;
    long long inf = std::numeric_limits<long long>::max();
    while (true) {
      bfs();
      if (level[t] == -1) break;
      std::fill(iter.begin(), iter.end(), 0);
      long long f = dfs(dfs, t, inf);
      if (f == 0) break;
      total += f;
    }
    return total;
  }

  std::vector<bool> min_cut(int s) const {
    int n = (int)g_.size();
    std::vector<bool> visited(n, false);
    std::vector<int> que;
    visited[s] = true;
    que.push_back(s);
    for (int head = 0; head < (int)que.size(); ++head) {
      int v = que[head];
      for (const InternalEdge& e : g_[v]) {
        if (e.cap > 0 && !visited[e.to]) {
          visited[e.to] = true;
          que.push_back(e.to);
        }
      }
    }
    return visited;
  }

 private:
  struct InternalEdge {
    int to;
    int rev;
    long long cap;
  };

  std::vector<std::pair<int, int>> pos_;
  std::vector<std::vector<InternalEdge>> g_;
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
  StandardDinic mf(n);
  for (const auto& e : raw_edges) {
    mf.add_edge(e.u, e.v, e.c);
  }
  double build_sec = timer.elapsed();

  timer.reset();
  long long flow_val = mf.flow(s, t);
  double flow_sec = timer.elapsed();

  timer.reset();
  auto es = mf.edges();
  auto cut = mf.min_cut(s);
  double post_sec = timer.elapsed();

  long long out_s = 0;
  for (const auto& e : es) {
    if (e.from == e.to) continue;
    if (e.from == s) out_s += e.flow;
    if (e.to == s) out_s -= e.flow;
  }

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
