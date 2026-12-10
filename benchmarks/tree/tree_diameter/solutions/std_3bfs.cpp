// Repository: Library3372
// File: benchmarks/tree/tree_diameter/solutions/std_3bfs.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/tree_diameter/solutions/std_3bfs.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

class Std3BfsDiameter {
 public:
  explicit Std3BfsDiameter(int n)
      : n_(n),
        adj_(n),
        parent_a_(n, -1),
        dist_a_(n, -1),
        dist_b_(n, -1),
        diam_(0),
        c1_(0),
        c2_(-1) {}

  void add_edge(int u, int v) {
    adj_[u].push_back(v);
    adj_[v].push_back(u);
  }

  void build() {
    std::vector<int> vis(n_, -1);
    std::queue<int> q;

    vis[0] = 0;
    q.push(0);
    int a = 0;
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      a = u;
      for (int v : adj_[u]) {
        if (vis[v] == -1) {
          vis[v] = vis[u] + 1;
          q.push(v);
        }
      }
    }

    dist_a_[a] = 0;
    q.push(a);
    int b = a;
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      b = u;
      for (int v : adj_[u]) {
        if (dist_a_[v] == -1) {
          dist_a_[v] = dist_a_[u] + 1;
          parent_a_[v] = u;
          q.push(v);
        }
      }
    }

    dist_b_[b] = 0;
    q.push(b);
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      for (int v : adj_[u]) {
        if (dist_b_[v] == -1) {
          dist_b_[v] = dist_b_[u] + 1;
          q.push(v);
        }
      }
    }

    diam_ = dist_a_[b];
    int half = diam_ >> 1;
    int mid = (diam_ + 1) >> 1;
    for (int cur = b, step = 0; cur != -1; cur = parent_a_[cur], ++step) {
      if (step == mid) c1_ = cur;
      if ((diam_ & 1) != 0 && step == half) c2_ = cur;
    }
  }

  int diameter() const { return diam_; }

  int eccentricity(int v) const { return std::max(dist_a_[v], dist_b_[v]); }

  std::vector<int> centers() const {
    if (c2_ == -1) return {c1_};
    return {c1_, c2_};
  }

  std::vector<std::vector<int>> endpoint_groups() const {
    if (diam_ == 0) return {{c1_}};
    std::vector<std::vector<int>> groups;
    if ((diam_ & 1) == 0) {
      int target = (diam_ >> 1) - 1;
      for (int nxt : adj_[c1_]) {
        std::vector<int> g = collect_at_depth(nxt, c1_, target);
        if (!g.empty()) groups.push_back(std::move(g));
      }
    } else {
      int target = diam_ >> 1;
      groups.push_back(collect_at_depth(c1_, c2_, target));
      groups.push_back(collect_at_depth(c2_, c1_, target));
    }
    return groups;
  }

 private:
  struct BfsItem {
    int u;
    int p;
    int d;
  };

  std::vector<int> collect_at_depth(int start, int forbidden_parent,
                                    int target_dist) const {
    if (target_dist == 0) return {start};
    std::vector<int> res;
    std::vector<BfsItem> q;
    q.push_back({start, forbidden_parent, 0});
    for (int i = 0; i < (int)q.size(); ++i) {
      auto [u, p, d] = q[i];
      int nd = d + 1;
      for (int nxt : adj_[u]) {
        if (nxt == p) continue;
        if (nd == target_dist) {
          res.push_back(nxt);
        } else {
          q.push_back({nxt, u, nd});
        }
      }
    }
    return res;
  }

  int n_;
  std::vector<std::vector<int>> adj_;
  std::vector<int> parent_a_;
  std::vector<int> dist_a_;
  std::vector<int> dist_b_;
  int diam_;
  int c1_;
  int c2_;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;
  std::vector<std::pair<int, int>> edges(n - 1);
  for (int i = 0; i < n - 1; ++i) {
    std::cin >> edges[i].first >> edges[i].second;
  }

  library3372::internal::Timer timer;
  Std3BfsDiameter td(n);
  for (const auto& [u, v] : edges) {
    td.add_edge(u, v);
  }
  td.build();
  double build_sec = timer.elapsed();

  timer.reset();
  int diam = td.diameter();
  std::vector<int> cs = td.centers();
  std::vector<int> ecc(n);
  for (int v = 0; v < n; ++v) {
    ecc[v] = td.eccentricity(v);
  }
  std::vector<std::vector<int>> gs = td.endpoint_groups();
  double query_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  ans_hash = library3372::internal::hash_combine(
      ans_hash, (unsigned long long)(diam + 1));
  if (cs.size() == 2 && cs[0] > cs[1]) std::swap(cs[0], cs[1]);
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
  for (std::vector<int>& g : gs) {
    std::sort(g.begin(), g.end());
  }
  std::sort(gs.begin(), gs.end(),
            [](const std::vector<int>& a, const std::vector<int>& b) {
              return a[0] < b[0];
            });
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

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time query " << query_sec << "\n";
  return 0;
}
