// Repository: Library3372
// File: benchmarks/math/convolution/solutions/radix2_ntt.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/convolution/solutions/radix2_ntt.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <bit>
#include <iostream>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

constexpr unsigned int mod = 998244353U;
constexpr unsigned int root = 3U;

unsigned int mod_pow(unsigned int base, unsigned int exp) {
  unsigned long long res = 1;
  unsigned long long b = base;
  while (exp > 0) {
    if (exp & 1U) res = res * b % mod;
    b = b * b % mod;
    exp >>= 1;
  }
  return (unsigned int)res;
}

void ntt_radix2(std::vector<unsigned int>& a, bool invert) {
  int n = (int)a.size();
  for (int i = 1, j = 0; i < n; ++i) {
    int bit = n >> 1;
    for (; (j & bit) != 0; bit >>= 1) {
      j ^= bit;
    }
    j ^= bit;
    if (i < j) std::swap(a[i], a[j]);
  }

  unsigned int g = invert ? mod_pow(root, mod - 2) : root;
  for (int len = 2; len <= n; len <<= 1) {
    unsigned int wlen = mod_pow(g, (mod - 1) / (unsigned int)len);
    int half = len >> 1;
    for (int i = 0; i < n; i += len) {
      unsigned int w = 1;
      for (int j = 0; j < half; ++j) {
        unsigned int u = a[i + j];
        unsigned int v =
            (unsigned int)((unsigned long long)a[i + j + half] * w % mod);
        unsigned int s = u + v;
        a[i + j] = s >= mod ? s - mod : s;
        a[i + j + half] = u >= v ? u - v : u + mod - v;
        w = (unsigned int)((unsigned long long)w * wlen % mod);
      }
    }
  }

  if (invert) {
    unsigned int inv_n = mod_pow((unsigned int)n, mod - 2);
    for (int i = 0; i < n; ++i) {
      a[i] = (unsigned int)((unsigned long long)a[i] * inv_n % mod);
    }
  }
}

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t;
  std::cin >> t;
  std::vector<std::vector<unsigned int>> as(t), bs(t);
  for (int tc = 0; tc < t; ++tc) {
    int n, m;
    std::cin >> n >> m;
    as[tc].resize(n);
    for (int i = 0; i < n; ++i) std::cin >> as[tc][i];
    bs[tc].resize(m);
    for (int i = 0; i < m; ++i) std::cin >> bs[tc][i];
  }

  library3372::internal::Timer timer;
  std::vector<std::vector<unsigned int>> cs(t);
  for (int tc = 0; tc < t; ++tc) {
    int n = (int)as[tc].size();
    int m = (int)bs[tc].size();
    int s = n + m - 1;
    int z = (int)std::bit_ceil((unsigned int)s);
    std::vector<unsigned int> a(z, 0), b(z, 0);
    for (int i = 0; i < n; ++i) a[i] = as[tc][i];
    for (int i = 0; i < m; ++i) b[i] = bs[tc][i];
    ntt_radix2(a, false);
    ntt_radix2(b, false);
    for (int i = 0; i < z; ++i) {
      a[i] = (unsigned int)((unsigned long long)a[i] * b[i] % mod);
    }
    ntt_radix2(a, true);
    a.resize(s);
    cs[tc] = std::move(a);
  }
  double run_sec = timer.elapsed();

  unsigned long long ans_hash = 0;
  for (const auto& c : cs) {
    for (unsigned int x : c) {
      ans_hash =
          library3372::internal::hash_combine(ans_hash, (unsigned long long)x);
    }
  }

  std::cout << "hash " << ans_hash << '\n';
  std::cout << "time total " << run_sec << '\n';
  return 0;
}
