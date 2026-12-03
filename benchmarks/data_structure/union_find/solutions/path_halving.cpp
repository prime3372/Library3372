// Repository: Library3372
// File: benchmarks/data_structure/union_find/solutions/path_halving.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/union_find/solutions/path_halving.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <optional>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

struct Query {
  int type;
  int u;
  int v;
};

class PathHalvingDsu {
 public:
  explicit PathHalvingDsu(int n) : p_(n, -1), count_groups_(n) {}

  int find(int x) {
    while (p_[x] >= 0) {
      int p = p_[x];
      if (p_[p] < 0) return p;
      p_[x] = p_[p];
      x = p;
    }
    return x;
  }

  std::optional<std::pair<int, int>> unite(int x, int y) {
    x = find(x);
    y = find(y);
    if (x == y) return std::nullopt;
    if (p_[x] > p_[y]) std::swap(x, y);
    p_[x] += p_[y];
    p_[y] = x;
    --count_groups_;
    return std::pair<int, int>{x, y};
  }

  bool same(int x, int y) { return find(x) == find(y); }

  int size(int x) { return -p_[find(x)]; }

  int count_groups() const { return count_groups_; }

  std::vector<std::vector<int>> groups() {
    int n = (int)p_.size();
    std::vector<int> group_id(n, -1);
    std::vector<std::vector<int>> result(count_groups_);
    int next_id = 0;
    for (int i = 0; i < n; ++i) {
      int r = find(i);
      int id = group_id[r];
      if (id == -1) {
        id = group_id[r] = next_id++;
        result[id].reserve(-p_[r]);
      }
      result[id].push_back(i);
    }
    return result;
  }

 private:
  std::vector<int> p_;
  int count_groups_;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  std::cin >> n >> q;
  std::vector<Query> queries(q);
  for (int i = 0; i < q; ++i) {
    int t;
    std::cin >> t;
    queries[i].type = t;
    if (t == 0 || t == 1) {
      std::cin >> queries[i].u >> queries[i].v;
    } else if (t == 2 || t == 3) {
      std::cin >> queries[i].u;
    }
  }

  library3372::internal::Timer timer;
  PathHalvingDsu uf(n);
  double init_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const auto& qry : queries) {
    if (qry.type == 0) {
      auto res = uf.unite(qry.u, qry.v);
      if (res.has_value()) {
        ans_hash = library3372::internal::hash_combine(
            ans_hash, (unsigned long long)res->first);
        ans_hash = library3372::internal::hash_combine(
            ans_hash, (unsigned long long)res->second);
      } else {
        ans_hash = library3372::internal::hash_combine(ans_hash, 0ULL);
      }
    } else if (qry.type == 1) {
      ans_hash = library3372::internal::hash_combine(
          ans_hash, (unsigned long long)uf.same(qry.u, qry.v));
    } else if (qry.type == 2) {
      ans_hash = library3372::internal::hash_combine(
          ans_hash, (unsigned long long)uf.size(qry.u));
    } else if (qry.type == 3) {
      ans_hash = library3372::internal::hash_combine(
          ans_hash, (unsigned long long)uf.find(qry.u));
    } else {
      ans_hash = library3372::internal::hash_combine(
          ans_hash, (unsigned long long)uf.count_groups());
    }
  }
  double queries_sec = timer.elapsed();

  timer.reset();
  auto gs = uf.groups();
  double groups_sec = timer.elapsed();

  unsigned long long groups_hash = 0;
  for (const auto& g : gs) {
    unsigned long long gh = (unsigned long long)g.size();
    for (int v : g) {
      gh = library3372::internal::hash_combine(gh, (unsigned long long)v);
    }
    groups_hash += gh;
  }
  ans_hash = library3372::internal::hash_combine(ans_hash, groups_hash);

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time init " << init_sec << "\n";
  std::cout << "time queries " << queries_sec << "\n";
  std::cout << "time groups " << groups_sec << "\n";
  return 0;
}
