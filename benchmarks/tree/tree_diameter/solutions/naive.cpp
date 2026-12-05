// Repository: Library3372
// File: benchmarks/tree/tree_diameter/solutions/naive.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/tree_diameter/solutions/naive.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;
  std::vector<std::pair<int, int>> edges(n - 1);
  for (int i = 0; i < n - 1; ++i) {
    std::cin >> edges[i].first >> edges[i].second;
  }

  if (n > 2000) {
    std::cout << "skip N > 2000\n";
    return 0;
  }

  library3372::internal::Timer timer;
  std::vector<std::vector<int>> adj(n);
  for (const auto& [u, v] : edges) {
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  std::vector<int> dist(n * n, -1);
  std::vector<int> ecc(n, 0);
  std::vector<int> q;
  q.reserve(n);
  for (int s = 0; s < n; ++s) {
    int* ds = dist.data() + s * n;
    ds[s] = 0;
    q.clear();
    q.push_back(s);
    for (int i = 0; i < (int)q.size(); ++i) {
      int u = q[i];
      if (ds[u] > ecc[s]) ecc[s] = ds[u];
      for (int v : adj[u]) {
        if (ds[v] == -1) {
          ds[v] = ds[u] + 1;
          q.push_back(v);
        }
      }
    }
  }
  double build_sec = timer.elapsed();

  timer.reset();
  int diam = 0;
  int min_ecc = n;
  for (int v = 0; v < n; ++v) {
    diam = std::max(diam, ecc[v]);
    min_ecc = std::min(min_ecc, ecc[v]);
  }

  std::vector<int> cs;
  for (int v = 0; v < n; ++v) {
    if (ecc[v] == min_ecc) cs.push_back(v);
  }

  std::vector<std::vector<int>> gs;
  if (diam == 0) {
    gs.push_back({0});
  } else {
    std::vector<signed char> used(n, 0);
    for (int u = 0; u < n; ++u) {
      if (ecc[u] != diam || used[u] != 0) continue;
      std::vector<int> g;
      for (int v = u; v < n; ++v) {
        if (ecc[v] == diam && dist[u * n + v] < diam) {
          used[v] = 1;
          g.push_back(v);
        }
      }
      gs.push_back(std::move(g));
    }
  }

  unsigned long long ans_hash = 0;
  ans_hash = library3372::internal::hash_combine(
      ans_hash, (unsigned long long)(diam + 1));
  ans_hash = library3372::internal::hash_combine(
      ans_hash, (unsigned long long)((int)cs.size() + 1));
  for (int c : cs) {
    ans_hash = library3372::internal::hash_combine(ans_hash,
                                                   (unsigned long long)(c + 1));
  }
  for (int v = 0; v < n; ++v) {
    ans_hash = library3372::internal::hash_combine(
        ans_hash, (unsigned long long)(ecc[v] + 1));
  }
  ans_hash = library3372::internal::hash_combine(
      ans_hash, (unsigned long long)((int)gs.size() + 1));
  for (const std::vector<int>& g : gs) {
    ans_hash = library3372::internal::hash_combine(
        ans_hash, (unsigned long long)((int)g.size() + 1));
    for (int u : g) {
      ans_hash = library3372::internal::hash_combine(
          ans_hash, (unsigned long long)(u + 1));
    }
  }
  double query_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time query " << query_sec << "\n";
  return 0;
}
