// Repository: Library3372
// File: benchmarks/graph/dijkstra/generators/spfa_killer.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/dijkstra/generators/spfa_killer.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <cassert>
#include <cstdlib>
#include <iostream>

int main(int argc, char* argv[]) {
  assert(argc >= 2);
  int k = std::atoi(argv[1]);
  assert(k >= 2 && (long long)k * 2000LL <= 1000000000LL);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  // Hop-delayed ladder with heavy decoys z(i) so both FIFO and SLF/LLL SPFA
  // propagate along the bottom chain c(0..k-1) k times.
  int n = 5 * k - 3;
  long long m = 6LL * k - 5;
  auto a = [](int i) { return 4 * i; };
  auto d = [](int i) { return 4 * i + 1; };
  auto z = [](int i) { return 4 * i + 2; };
  auto b = [](int i) { return 4 * i + 3; };
  auto c = [k](int i) { return (4 * k - 3) + i; };

  std::cout << n << ' ' << m << " 0\n";
  for (int i = 0; i + 1 < k; ++i) {
    long long cross =
        (i == 0) ? (long long)k * 2000LL : (long long)(k - i) * 1500LL;
    std::cout << a(i) << ' ' << c(i) << ' ' << cross << '\n';
    std::cout << a(i) << ' ' << z(i) << " 1000000000\n";
    std::cout << a(i) << ' ' << d(i) << " 0\n";
    std::cout << a(i) << ' ' << b(i) << " 1\n";
    std::cout << b(i) << ' ' << a(i + 1) << " 1\n";
    std::cout << c(i) << ' ' << c(i + 1) << " 1000\n";
  }
  std::cout << a(k - 1) << ' ' << c(k - 1) << " 1500\n";
  return 0;
}
