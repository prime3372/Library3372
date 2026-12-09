// Repository: Library3372
// File: benchmarks/string/lcp_array/generators/thue_morse.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/lcp_array/generators/thue_morse.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <bit>
#include <cstdlib>
#include <iostream>
#include <vector>

#include "library3372/string/suffix_array.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    a[i] = std::popcount((unsigned int)i) & 1;
  }
  std::vector<int> sa = library3372::suffix_array(a);

  std::cout << n << "\n";
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << a[i];
  }
  std::cout << "\n";
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << sa[i];
  }
  std::cout << "\n";
  return 0;
}
