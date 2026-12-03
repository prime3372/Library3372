// Repository: Library3372
// File: benchmarks/data_structure/union_find/generators/adversarial.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/data_structure/union_find/generators/adversarial.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>

int main(int argc, char* argv[]) {
  assert(argc >= 3);
  int n = std::atoi(argv[1]);
  int q = std::atoi(argv[2]);
  assert(n >= 1 && q >= 1);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0x510e527fade682d1ULL ^ ((unsigned long long)n << 32) ^
                      (unsigned long long)q);
  std::uniform_int_distribution<int> vdist(0, n - 1);

  std::cout << n << ' ' << q << '\n';
  int emitted = 0;

  // Merge skewed chains / subtrees in reverse order before querying leaves.
  std::vector<int> roots;
  int block = 1;
  while (block < n && emitted < q) {
    for (int i = 0; i + block < n && emitted < q; i += 2 * block) {
      int u = i;
      int v = i + block;
      std::cout << "0 " << v << ' ' << u << '\n';
      ++emitted;
    }
    block <<= 1;
  }

  for (int i = n - 1; i >= 0 && emitted < q; --i) {
    std::cout << "1 " << i << ' ' << (n - 1 - i) << '\n';
    ++emitted;
  }

  while (emitted < q) {
    int r = (int)(rng() % 10);
    if (r < 2) {
      std::cout << "0 " << vdist(rng) << ' ' << vdist(rng) << '\n';
    } else if (r < 5) {
      std::cout << "1 " << vdist(rng) << ' ' << vdist(rng) << '\n';
    } else if (r < 7) {
      std::cout << "2 " << vdist(rng) << '\n';
    } else if (r < 9) {
      std::cout << "3 " << vdist(rng) << '\n';
    } else {
      std::cout << "4\n";
    }
    ++emitted;
  }
  return 0;
}
