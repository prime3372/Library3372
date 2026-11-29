// Repository: Library3372
// File: benchmarks/string/z_algorithm/solutions/library3372_string.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/z_algorithm/solutions/library3372_string.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/string/z_algorithm.hpp"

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

  library3372::internal::Timer timer;
  std::vector<int> z = library3372::z_algorithm(s);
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
