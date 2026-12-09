// Repository: Library3372
// File: benchmarks/math/convolution_64bit_mod/solutions/naive.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/convolution_64bit_mod/solutions/naive.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t;
  std::cin >> t;
  std::vector<std::vector<unsigned long long>> as(t), bs(t);
  long long total_work = 0;
  for (int tc = 0; tc < t; ++tc) {
    int n, m;
    std::cin >> n >> m;
    total_work += (long long)n * m;
    if (total_work > 100000000LL) {
      std::cout << "skip sum(N * M) > 10^8\n";
      return 0;
    }
    as[tc].resize(n);
    for (int i = 0; i < n; ++i) std::cin >> as[tc][i];
    bs[tc].resize(m);
    for (int i = 0; i < m; ++i) std::cin >> bs[tc][i];
  }

  library3372::internal::Timer timer;
  constexpr unsigned __int128 mod = 1261007895663738881ULL;
  std::vector<std::vector<unsigned long long>> cs(t);
  for (int tc = 0; tc < t; ++tc) {
    int n = (int)as[tc].size();
    int m = (int)bs[tc].size();
    std::vector<unsigned long long> c(n + m - 1);
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < m; ++j) {
        c[i + j] = (unsigned long long)((c[i + j] +
                                         (unsigned __int128)as[tc][i] *
                                             bs[tc][j]) %
                                        mod);
      }
    }
    cs[tc] = std::move(c);
  }
  double run_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  for (const auto& c : cs) {
    for (unsigned long long x : c) {
      ans_hash = library3372::internal::hash_combine(ans_hash, x);
    }
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}
