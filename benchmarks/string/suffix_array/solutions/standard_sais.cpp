// Repository: Library3372
// File: benchmarks/string/suffix_array/solutions/standard_sais.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/suffix_array/solutions/standard_sais.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

std::vector<int> sais_standard(const std::vector<int>& s, int upper) {
  int n = (int)s.size();
  if (n == 0) return {};
  if (n == 1) return {0};
  if (n == 2) {
    if (s[0] < s[1]) return {0, 1};
    return {1, 0};
  }

  std::vector<int> sa(n);
  std::vector<bool> ls(n);
  ls[n - 1] = false;
  for (int i = n - 2; i >= 0; --i) {
    ls[i] = (s[i] == s[i + 1]) ? ls[i + 1] : (s[i] < s[i + 1]);
  }

  std::vector<int> sum_l(upper + 1, 0);
  std::vector<int> sum_s(upper + 1, 0);
  for (int i = 0; i < n; ++i) {
    if (!ls[i]) {
      ++sum_s[s[i]];
    } else {
      ++sum_l[s[i] + 1];
    }
  }
  for (int i = 0; i <= upper; ++i) {
    sum_s[i] += sum_l[i];
    if (i < upper) sum_l[i + 1] += sum_s[i];
  }

  auto induce = [&](const std::vector<int>& lms) {
    std::fill(sa.begin(), sa.end(), -1);
    std::vector<int> buf(upper + 1);
    std::copy(sum_s.begin(), sum_s.end(), buf.begin());
    for (int d : lms) {
      if (d == n) continue;
      sa[buf[s[d]]++] = d;
    }
    std::copy(sum_l.begin(), sum_l.end(), buf.begin());
    sa[buf[s[n - 1]]++] = n - 1;
    for (int i = 0; i < n; ++i) {
      int v = sa[i];
      if (v >= 1 && !ls[v - 1]) {
        sa[buf[s[v - 1]]++] = v - 1;
      }
    }
    std::copy(sum_l.begin(), sum_l.end(), buf.begin());
    for (int i = n - 1; i >= 0; --i) {
      int v = sa[i];
      if (v >= 1 && ls[v - 1]) {
        sa[--buf[s[v - 1] + 1]] = v - 1;
      }
    }
  };

  std::vector<int> lms_map(n + 1, -1);
  int m = 0;
  for (int i = 1; i < n; ++i) {
    if (!ls[i - 1] && ls[i]) {
      lms_map[i] = m++;
    }
  }
  std::vector<int> lms;
  lms.reserve(m);
  for (int i = 1; i < n; ++i) {
    if (!ls[i - 1] && ls[i]) {
      lms.push_back(i);
    }
  }

  induce(lms);

  if (m > 0) {
    std::vector<int> sorted_lms;
    sorted_lms.reserve(m);
    for (int v : sa) {
      if (lms_map[v] != -1) sorted_lms.push_back(v);
    }
    std::vector<int> rec_s(m);
    int rec_upper = 0;
    rec_s[lms_map[sorted_lms[0]]] = 0;
    for (int i = 1; i < m; ++i) {
      int l = sorted_lms[i - 1];
      int r = sorted_lms[i];
      int end_l = (lms_map[l] + 1 < m) ? lms[lms_map[l] + 1] : n;
      int end_r = (lms_map[r] + 1 < m) ? lms[lms_map[r] + 1] : n;
      bool same = true;
      if (end_l - l != end_r - r) {
        same = false;
      } else {
        while (l < end_l) {
          if (s[l] != s[r]) break;
          ++l;
          ++r;
        }
        if (l == n || s[l] != s[r]) same = false;
      }
      if (!same) ++rec_upper;
      rec_s[lms_map[sorted_lms[i]]] = rec_upper;
    }

    auto rec_sa = sais_standard(rec_s, rec_upper);
    for (int i = 0; i < m; ++i) {
      sorted_lms[i] = lms[rec_sa[i]];
    }
    induce(sorted_lms);
  }
  return sa;
}

std::vector<int> suffix_array_standard(const std::vector<int>& a) {
  int n = (int)a.size();
  if (n == 0) return {};
  std::vector<int> idx(n);
  std::iota(idx.begin(), idx.end(), 0);
  std::sort(idx.begin(), idx.end(), [&](int l, int r) { return a[l] < a[r]; });
  std::vector<int> s2(n);
  int now = 0;
  for (int i = 0; i < n; ++i) {
    if (i > 0 && a[idx[i - 1]] != a[idx[i]]) ++now;
    s2[idx[i]] = now;
  }
  return sais_standard(s2, now);
}

}  // namespace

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
    sas[tc] = suffix_array_standard(as[tc]);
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
