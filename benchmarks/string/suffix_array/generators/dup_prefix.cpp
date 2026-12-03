// Repository: Library3372
// File: benchmarks/string/suffix_array/generators/dup_prefix.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/suffix_array/generators/dup_prefix.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cassert>
#include <cstdlib>
#include <iostream>

int main(int argc, char* argv[]) {
  assert(argc >= 3);
  int n = std::atoi(argv[1]);
  int copies = std::atoi(argv[2]);
  assert(n >= 100 && copies >= 2 && copies <= 256);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  // Trigger suffix_array_radix (range > max(2n, 4096)) with <= 256 duplicates
  // that share long common prefixes.
  int block_len = (n - 1) / copies;
  std::cout << n << "\n";
  for (int i = 0; i < n - 1; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << ((i % block_len) == block_len - 1 ? 1 : 0);
  }
  std::cout << " 1000000000\n";
  return 0;
}
