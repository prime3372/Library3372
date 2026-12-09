// Repository: Library3372
// File: benchmarks/math/mod_inv/solutions/library3372_dynamic_modint.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/mod_inv/solutions/library3372_dynamic_modint.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/math/dynamic_modint.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int m, n, k;
  std::cin >> m >> n >> k;
  using Mint = library3372::DynamicModint<0>;
  Mint::set_mod(m);

  std::vector<Mint> a(n);
  std::vector<Mint> c(n);
  for (int i = 0; i < n; ++i) {
    int v;
    std::cin >> v;
    a[i] = Mint::raw(v);
  }
  for (int i = 0; i < n; ++i) {
    int v;
    std::cin >> v;
    c[i] = Mint::raw(v);
  }

  library3372::internal::Timer timer;
  for (int r = 0; r < k; ++r) {
    for (int i = 0; i < n; ++i) {
      a[i] = a[i].inv() + c[i];
      if (a[i].val() == 0) a[i] = Mint::raw(1);
    }
  }
  double run_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  for (int i = 0; i < n; ++i) {
    ans_hash = library3372::internal::hash_combine(
        ans_hash, (unsigned long long)a[i].val());
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}
