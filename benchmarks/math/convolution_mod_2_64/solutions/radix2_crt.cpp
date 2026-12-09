// Repository: Library3372
// File: benchmarks/math/convolution_mod_2_64/solutions/radix2_crt.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/convolution_mod_2_64/solutions/radix2_crt.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <bit>
#include <iostream>
#include <utility>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

unsigned int mod_pow(unsigned int base, unsigned int exp, unsigned int mod) {
  unsigned long long res = 1;
  unsigned long long b = base;
  while (exp > 0) {
    if (exp & 1U) res = res * b % mod;
    b = b * b % mod;
    exp >>= 1;
  }
  return (unsigned int)res;
}

unsigned int find_primitive_root(unsigned int m) {
  unsigned int divs[16] = {};
  int cnt = 0;
  unsigned int x = m - 1;
  for (unsigned int i = 2; i * i <= x; ++i) {
    if (x % i != 0) continue;
    divs[cnt++] = i;
    while (x % i == 0) x /= i;
  }
  if (x > 1) divs[cnt++] = x;
  for (unsigned int g = 2;; ++g) {
    bool ok = true;
    for (int i = 0; i < cnt && ok; ++i) {
      ok = mod_pow(g, (m - 1) / divs[i], m) != 1;
    }
    if (ok) return g;
  }
}

void ntt_radix2(std::vector<unsigned int>& a, bool invert, unsigned int mod,
                unsigned int root) {
  int n = (int)a.size();
  for (int i = 1, j = 0; i < n; ++i) {
    int bit = n >> 1;
    for (; (j & bit) != 0; bit >>= 1) {
      j ^= bit;
    }
    j ^= bit;
    if (i < j) std::swap(a[i], a[j]);
  }

  unsigned int g = invert ? mod_pow(root, mod - 2, mod) : root;
  for (int len = 2; len <= n; len <<= 1) {
    unsigned int wlen = mod_pow(g, (mod - 1) / (unsigned int)len, mod);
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
    unsigned int inv_n = mod_pow((unsigned int)n, mod - 2, mod);
    for (int i = 0; i < n; ++i) {
      a[i] = (unsigned int)((unsigned long long)a[i] * inv_n % mod);
    }
  }
}

std::vector<unsigned int> conv_prime(const std::vector<unsigned long long>& a,
                                     const std::vector<unsigned long long>& b,
                                     int z, int s, unsigned int mod) {
  unsigned int root = find_primitive_root(mod);
  std::vector<unsigned int> fa(z, 0), fb(z, 0);
  for (int i = 0; i < (int)a.size(); ++i) {
    fa[i] = (unsigned int)(a[i] % mod);
  }
  for (int i = 0; i < (int)b.size(); ++i) {
    fb[i] = (unsigned int)(b[i] % mod);
  }
  ntt_radix2(fa, false, mod, root);
  ntt_radix2(fb, false, mod, root);
  for (int i = 0; i < z; ++i) {
    fa[i] = (unsigned int)((unsigned long long)fa[i] * fb[i] % mod);
  }
  ntt_radix2(fa, true, mod, root);
  fa.resize(s);
  return fa;
}

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int t;
  std::cin >> t;
  std::vector<std::vector<unsigned long long>> as(t), bs(t);
  for (int tc = 0; tc < t; ++tc) {
    int n, m;
    std::cin >> n >> m;
    as[tc].resize(n);
    for (int i = 0; i < n; ++i) std::cin >> as[tc][i];
    bs[tc].resize(m);
    for (int i = 0; i < m; ++i) std::cin >> bs[tc][i];
  }

  library3372::internal::Timer timer;
  constexpr unsigned int m0 = 2130706433U;
  constexpr unsigned int m1 = 2113929217U;
  constexpr unsigned int m2 = 2013265921U;
  constexpr unsigned int m3 = 1811939329U;
  constexpr unsigned int m4 = 1711276033U;
  constexpr unsigned long long m0_u64 = m0;
  constexpr unsigned long long m01_u64 = m0_u64 * m1;
  constexpr unsigned long long m012_u64 = m01_u64 * m2;
  constexpr unsigned long long m0123_u64 = m012_u64 * m3;

  unsigned int inv01 = mod_pow(m0 % m1, m1 - 2, m1);
  unsigned int inv012 = mod_pow((unsigned int)(m01_u64 % m2), m2 - 2, m2);
  unsigned long long m01_m3 = m01_u64 % m3;
  unsigned long long m012_m3 = m01_m3 * m2 % m3;
  unsigned int inv0123 = mod_pow((unsigned int)m012_m3, m3 - 2, m3);
  unsigned long long m01_m4 = m01_u64 % m4;
  unsigned long long m012_m4 = m01_m4 * m2 % m4;
  unsigned long long m0123_m4 = m012_m4 * m3 % m4;
  unsigned int inv01234 = mod_pow((unsigned int)m0123_m4, m4 - 2, m4);

  std::vector<std::vector<unsigned long long>> cs(t);
  for (int tc = 0; tc < t; ++tc) {
    int n = (int)as[tc].size();
    int m = (int)bs[tc].size();
    int s = n + m - 1;
    int z = (int)std::bit_ceil((unsigned int)s);
    std::vector<unsigned int> c0 = conv_prime(as[tc], bs[tc], z, s, m0);
    std::vector<unsigned int> c1 = conv_prime(as[tc], bs[tc], z, s, m1);
    std::vector<unsigned int> c2 = conv_prime(as[tc], bs[tc], z, s, m2);
    std::vector<unsigned int> c3 = conv_prime(as[tc], bs[tc], z, s, m3);
    std::vector<unsigned int> c4 = conv_prime(as[tc], bs[tc], z, s, m4);
    std::vector<unsigned long long> c(s);
    for (int i = 0; i < s; ++i) {
      unsigned int x0 = c0[i];
      unsigned int r1 = x0 % m1;
      unsigned int x1 =
          (unsigned int)((unsigned long long)(c1[i] >= r1 ? c1[i] - r1
                                                          : c1[i] + m1 - r1) *
                         inv01 % m1);
      unsigned long long v01 = x0 + m0_u64 * x1;
      unsigned int r2 = (unsigned int)(v01 % m2);
      unsigned int x2 =
          (unsigned int)((unsigned long long)(c2[i] >= r2 ? c2[i] - r2
                                                          : c2[i] + m2 - r2) *
                         inv012 % m2);
      unsigned int r3 = (unsigned int)((v01 % m3 + m01_m3 * x2) % m3);
      unsigned int x3 =
          (unsigned int)((unsigned long long)(c3[i] >= r3 ? c3[i] - r3
                                                          : c3[i] + m3 - r3) *
                         inv0123 % m3);
      unsigned int r4 =
          (unsigned int)((v01 % m4 + m01_m4 * x2 + m012_m4 * x3) % m4);
      unsigned int x4 =
          (unsigned int)((unsigned long long)(c4[i] >= r4 ? c4[i] - r4
                                                          : c4[i] + m4 - r4) *
                         inv01234 % m4);
      c[i] = x0 + m0_u64 * x1 + m01_u64 * x2 + m012_u64 * x3 + m0123_u64 * x4;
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
