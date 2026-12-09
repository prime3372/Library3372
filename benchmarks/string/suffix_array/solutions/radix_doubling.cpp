// Repository: Library3372
// File: benchmarks/string/suffix_array/solutions/radix_doubling.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/suffix_array/solutions/radix_doubling.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t;
  std::cin >> t;
  std::vector<std::vector<int>> as(t);
  for (int tc = 0; tc < t; ++tc) {
    int n;
    std::cin >> n;
    as[tc].resize(n);
    for (int i = 0; i < n; ++i) std::cin >> as[tc][i];
  }

  library3372::internal::Timer timer;
  std::vector<std::vector<int>> sas(t);
  for (int tc = 0; tc < t; ++tc) {
    const auto& a = as[tc];
    int n = (int)a.size();
    std::vector<int> sa(n);
    if (n > 0) {
      std::iota(sa.begin(), sa.end(), 0);
      std::sort(sa.begin(), sa.end(), [&](int x, int y) {
        return a[x] != a[y] ? a[x] < a[y] : x < y;
      });
      std::vector<int> rnk(n);
      std::vector<int> tmp(n);
      std::vector<int> sa2(n);
      std::vector<int> cnt(n);
      rnk[sa[0]] = 0;
      for (int i = 1; i < n; ++i) {
        rnk[sa[i]] = rnk[sa[i - 1]] + (a[sa[i]] != a[sa[i - 1]] ? 1 : 0);
      }
      int classes = rnk[sa[n - 1]] + 1;
      for (int k = 1; k < n && classes < n; k <<= 1) {
        int p = 0;
        for (int i = n - k; i < n; ++i) sa2[p++] = i;
        for (int i = 0; i < n; ++i) {
          if (sa[i] >= k) sa2[p++] = sa[i] - k;
        }
        std::fill(cnt.begin(), cnt.begin() + classes, 0);
        for (int i = 0; i < n; ++i) ++cnt[rnk[sa2[i]]];
        for (int i = 1; i < classes; ++i) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; --i) {
          int x = sa2[i];
          sa[--cnt[rnk[x]]] = x;
        }
        tmp[sa[0]] = 0;
        classes = 1;
        for (int i = 1; i < n; ++i) {
          int cur = sa[i];
          int prev = sa[i - 1];
          int cur2 = cur + k < n ? rnk[cur + k] : -1;
          int prev2 = prev + k < n ? rnk[prev + k] : -1;
          if (rnk[cur] != rnk[prev] || cur2 != prev2) ++classes;
          tmp[cur] = classes - 1;
        }
        std::swap(tmp, rnk);
      }
    }
    sas[tc] = std::move(sa);
  }
  double build_sec = timer.elapsed();

  unsigned long long ans_hash = 0ULL;
  for (const auto& sa : sas) {
    for (int x : sa) {
      ans_hash =
          library3372::internal::hash_combine(ans_hash, (unsigned long long)x);
    }
  }

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time total " << build_sec << "\n";
  return 0;
}
