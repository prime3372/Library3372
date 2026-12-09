// Repository: Library3372
// File: benchmarks/string/lcp_array/generators/fibonacci.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/lcp_array/generators/fibonacci.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cstdlib>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "library3372/string/suffix_array.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::string a = "0";
  std::string b = "1";
  while ((int)b.size() < n) {
    std::string c = b + a;
    a = std::move(b);
    b = std::move(c);
  }

  std::vector<int> s(n);
  for (int i = 0; i < n; ++i) {
    s[i] = b[i] - '0';
  }
  std::vector<int> sa = library3372::suffix_array(s);

  std::cout << n << "\n";
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << s[i];
  }
  std::cout << "\n";
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << sa[i];
  }
  std::cout << "\n";
  return 0;
}
