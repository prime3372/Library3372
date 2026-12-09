// Repository: Library3372
// File: benchmarks/string/lcp_array/solutions/naive.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/lcp_array/solutions/naive.cpp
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

  if (n > 3000) {
    std::cout << "skip N > 3000\n";
    return 0;
  }

  std::vector<int> sa = library3372::suffix_array(a);

  library3372::internal::Timer timer;
  std::vector<int> lcp(n > 0 ? n - 1 : 0);
  for (int i = 0; i < n - 1; ++i) {
    int l = sa[i];
    int r = sa[i + 1];
    int h = 0;
    while (l + h < n && r + h < n && a[l + h] == a[r + h]) ++h;
    lcp[i] = h;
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
