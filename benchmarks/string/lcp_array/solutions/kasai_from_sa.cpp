// Repository: Library3372
// File: benchmarks/string/lcp_array/solutions/kasai_from_sa.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/lcp_array/solutions/kasai_from_sa.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/string/suffix_array.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;
  std::vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }

  std::vector<int> sa = library3372::suffix_array(a);

  library3372::internal::Timer timer;
  std::vector<int> lcp(n > 0 ? n - 1 : 0);
  if (n > 1) {
    std::vector<int> rnk(n);
    for (int i = 0; i < n; ++i) {
      rnk[sa[i]] = i;
    }
    int h = 0;
    for (int i = 0; i < n; ++i) {
      if (h > 0) --h;
      if (rnk[i] == 0) continue;
      int j = sa[rnk[i] - 1];
      while (i + h < n && j + h < n && a[i + h] == a[j + h]) {
        ++h;
      }
      lcp[rnk[i] - 1] = h;
    }
  }
  double lcp_sec = timer.elapsed();

  unsigned long long ans_hash = 0ULL;
  for (int x : lcp) {
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)x);
  }

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time total " << lcp_sec << "\n";
  return 0;
}
