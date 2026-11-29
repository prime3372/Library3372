// Repository: Library3372
// File: benchmarks/string/lcp_array/solutions/from_sa_string.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/lcp_array/solutions/from_sa_string.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/string/lcp_array.hpp"
#include "library3372/string/suffix_array.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  std::cin >> n;
  std::vector<int> a(n);
  int max_v = 0;
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
    max_v = std::max(max_v, a[i]);
  }
  if (max_v > 255) {
    std::cout << "skip max_v > 255\n";
    return 0;
  }

  std::string s(n, '\0');
  for (int i = 0; i < n; ++i) {
    s[i] = (char)(unsigned char)a[i];
  }

  std::vector<int> sa = library3372::suffix_array(s);

  library3372::internal::Timer timer;
  std::vector<int> lcp = library3372::lcp_array_from_sa(s, sa);
  double build_sec = timer.elapsed();

  unsigned long long ans_hash = 0ULL;
  for (int x : lcp) {
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)x);
  }

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  return 0;
}
