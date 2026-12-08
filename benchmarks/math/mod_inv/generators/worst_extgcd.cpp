// Repository: Library3372
// File: benchmarks/math/mod_inv/generators/worst_extgcd.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/math/mod_inv/generators/worst_extgcd.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

#include "library3372/internal/hash/hash_combine.hpp"

namespace {

int gcd_steps(int a, int b) {
  int steps = 0;
  while (b != 0) {
    a %= b;
    std::swap(a, b);
    ++steps;
  }
  return steps;
}

int mod_inv(int val, int m) {
  int s = m;
  int t = val;
  int m0 = 0;
  int m1 = 1;
  while (t != 0) {
    int u = s / t;
    s -= t * u;
    m0 -= m1 * u;
    std::swap(s, t);
    std::swap(m0, m1);
  }
  if (m0 < 0) m0 += m;
  return m0;
}

}  // namespace

int main(int, char* argv[]) {
  int m = std::atoi(argv[1]);
  int n = std::atoi(argv[2]);
  int k = std::atoi(argv[3]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  // Search around m / phi where Euclidean algorithm has maximum steps.
  const long double phi = 1.6180339887498948482L;
  int center = (int)((long double)m / phi);
  int radius = 50000;
  int lo = std::max(1, center - radius);
  int hi = std::min(m - 1, center + radius);

  int max_steps = 0;
  std::vector<int> worst_vals;
  for (int x = lo; x <= hi; ++x) {
    int steps = gcd_steps(m, x);
    if (steps > max_steps) {
      max_steps = steps;
      worst_vals.clear();
      worst_vals.push_back(x);
    } else if (steps == max_steps) {
      worst_vals.push_back(x);
    }
  }

  unsigned long long seed = 0x3c6ef372fe94f82aULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)k);
  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<int> idx_dist(0, (int)worst_vals.size() - 1);

  std::vector<int> a(n);
  std::vector<int> c(n);
  for (int i = 0; i < n; ++i) {
    int w = worst_vals[idx_dist(rng)];
    a[i] = w;
    int inv_w = mod_inv(w, m);
    int diff = w - inv_w;
    if (diff < 0) diff += m;
    c[i] = diff;
  }

  std::cout << m << ' ' << n << ' ' << k << '\n';
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << a[i];
  }
  std::cout << '\n';
  for (int i = 0; i < n; ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << c[i];
  }
  std::cout << '\n';
  return 0;
}
