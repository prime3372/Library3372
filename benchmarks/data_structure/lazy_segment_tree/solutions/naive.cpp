// Repository: Library3372
// File: benchmarks/data_structure/lazy_segment_tree/solutions/naive.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/lazy_segment_tree/solutions/naive.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

constexpr unsigned long long mod = 998244353ULL;

struct Query {
  int type;
  int a;
  int b;
  unsigned int c;
  unsigned int d;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  std::cin >> n >> q;

  std::vector<unsigned int> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }

  std::vector<Query> queries(q);
  long long work = 0;
  for (int i = 0; i < q; ++i) {
    std::cin >> queries[i].type >> queries[i].a;
    if (queries[i].type == 0) {
      std::cin >> queries[i].b >> queries[i].c >> queries[i].d;
      work += queries[i].b - queries[i].a + 1;
    } else if (queries[i].type == 1) {
      std::cin >> queries[i].c;
      work += 1;
    } else if (queries[i].type == 3) {
      std::cin >> queries[i].b;
      work += queries[i].b - queries[i].a + 1;
    } else {
      work += 1;
    }
  }
  if (work > 100000000LL) {
    std::cout << "skip work > 10^8\n";
    return 0;
  }

  library3372::internal::Timer timer;
  unsigned long long ans_hash = 0;
  for (const auto& qry : queries) {
    if (qry.type == 0) {
      for (int i = qry.a; i < qry.b; ++i) {
        a[i] = (unsigned int)(((unsigned long long)qry.c * a[i] + qry.d) % mod);
      }
    } else if (qry.type == 1) {
      a[qry.a] = qry.c;
    } else if (qry.type == 2) {
      ans_hash = library3372::internal::hash_combine(ans_hash, a[qry.a]);
    } else {
      unsigned long long s = 0;
      for (int i = qry.a; i < qry.b; ++i) {
        s += a[i];
      }
      ans_hash = library3372::internal::hash_combine(ans_hash, s % mod);
    }
  }
  double queries_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time queries " << queries_sec << "\n";
  return 0;
}
