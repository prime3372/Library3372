// Repository: Library3372
// File: benchmarks/math/convolution_mod_1000000007/solutions/scalar.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/convolution_mod_1000000007/solutions/scalar.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#pragma GCC push_options
#pragma GCC target("no-avx2")
#undef __AVX2__

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/math/convolution_arbitrary_mod.hpp"
#include "library3372/math/static_modint.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t;
  std::cin >> t;
  using Mint = library3372::StaticModint<1000000007>;
  std::vector<std::vector<Mint>> as(t), bs(t);
  for (int tc = 0; tc < t; ++tc) {
    int n, m;
    std::cin >> n >> m;
      as[tc].resize(n);
      for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        as[tc][i] = Mint::raw(x);
      }
      bs[tc].resize(m);
      for (int i = 0; i < m; ++i) {
        int x;
        std::cin >> x;
        bs[tc][i] = Mint::raw(x);
      }
  }

  library3372::internal::Timer timer;
  std::vector<std::vector<Mint>> cs(t);
  for (int tc = 0; tc < t; ++tc) {
    cs[tc] = library3372::convolution_arbitrary_mod(as[tc], bs[tc]);
  }
  double run_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  for (int tc = 0; tc < t; ++tc) {
    for (const auto& x : cs[tc]) {
      ans_hash = library3372::internal::hash_combine(ans_hash, (unsigned long long)x.val());
    }
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}

#pragma GCC pop_options
