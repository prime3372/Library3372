// Repository: Library3372
// File: benchmarks/string/z_algorithm/solutions/naive.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/z_algorithm/solutions/naive.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  std::cin >> n;
  std::vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }

  if (n > 3000) {
    std::cout << "skip N > 3000\n";
    return 0;
  }

  library3372::internal::Timer timer;
  std::vector<int> z(n);
  z[0] = n;
  for (int i = 1; i < n; ++i) {
    int h = 0;
    while (i + h < n && a[h] == a[i + h]) {
      ++h;
    }
    z[i] = h;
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
