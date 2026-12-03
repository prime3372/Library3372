// Repository: Library3372
// File: benchmarks/string/z_algorithm/solutions/standard_z.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/z_algorithm/solutions/standard_z.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;
  std::vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }

  library3372::internal::Timer timer;
  std::vector<int> z(n, 0);
  if (n > 0) {
    z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
      if (i < r) z[i] = z[i - l] < r - i ? z[i - l] : r - i;
      while (i + z[i] < n && a[z[i]] == a[i + z[i]]) ++z[i];
      if (i + z[i] > r) {
        l = i;
        r = i + z[i];
      }
    }
  }
  double build_sec = timer.elapsed();

  unsigned long long ans_hash = 0ULL;
  for (int x : z) {
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)x);
  }

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  return 0;
}
