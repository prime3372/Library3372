// Repository: Library3372
// File: benchmarks/math/mod_inv/solutions/extgcd.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/mod_inv/solutions/extgcd.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/internal/math/modint_common.hpp"
#include "library3372/math/static_modint.hpp"

namespace {

template <int m>
unsigned long long solve(int n, int k, const std::vector<int>& init_a,
                         const std::vector<int>& init_c, double& run_sec) {
  using Mint = library3372::StaticModint<m>;
  std::vector<Mint> a(n);
  std::vector<Mint> c(n);
  for (int i = 0; i < n; ++i) {
    a[i] = Mint::raw(init_a[i]);
    c[i] = Mint::raw(init_c[i]);
  }

  library3372::internal::Timer timer;
  for (int r = 0; r < k; ++r) {
    for (int i = 0; i < n; ++i) {
      a[i] = library3372::internal::modint_inv<Mint>(a[i].val(), m) + c[i];
      if (a[i].val() == 0) a[i] = Mint::raw(1);
    }
  }
  run_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  for (int i = 0; i < n; ++i) {
    ans_hash = library3372::internal::hash_combine(
        ans_hash, (unsigned long long)a[i].val());
  }
  return ans_hash;
}

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int m, n, k;
  std::cin >> m >> n >> k;
  if (m != 998244353 && m != 1000000007 && m != 2147483647) {
    std::cout << "skip unsupported M\n";
    return 0;
  }
  std::vector<int> init_a(n);
  std::vector<int> init_c(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> init_a[i];
  }
  for (int i = 0; i < n; ++i) {
    std::cin >> init_c[i];
  }

  double run_sec = 0.0;
  unsigned long long ans_hash = 0;
  if (m == 998244353) {
    ans_hash = solve<998244353>(n, k, init_a, init_c, run_sec);
  } else if (m == 1000000007) {
    ans_hash = solve<1000000007>(n, k, init_a, init_c, run_sec);
  } else {
    ans_hash = solve<2147483647>(n, k, init_a, init_c, run_sec);
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}
