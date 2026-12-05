// Repository: Library3372
// File: benchmarks/string/rolling_hash/solutions/plain.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/string/rolling_hash/solutions/plain.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <iostream>
#include <random>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"

namespace {

using U64 = unsigned long long;
using U128 = unsigned __int128;

constexpr U64 mod = (1ULL << 61) - 1ULL;

struct Query {
  int t;
  int l1;
  int r1;
  int l2;
  int r2;
};

U64 mul_mod(U64 a, U64 b) {
  U128 t = (U128)a * b;
  U64 res = (U64)(t >> 61) + ((U64)t & mod);
  if (res >= mod) res -= mod;
  return res;
}

// Textbook polynomial rolling hash modulo 2^61 - 1 with a random base.
class PlainRollingHash {
 public:
  explicit PlainRollingHash(const std::vector<long long>& a) {
    std::mt19937_64 rng(std::random_device{}());
    U64 base = rng() % (mod - 2ULL) + 2ULL;
    int n = (int)a.size();
    prefix_.assign(n + 1, 0ULL);
    pow_.assign(n + 1, 1ULL);
    for (int i = 0; i < n; ++i) {
      // Shift values into [1, 2 * 10^18 + 1], which is below the modulus.
      U64 v = (U64)(a[i] + 1000000000000000001LL);
      U64 h = mul_mod(prefix_[i], base) + v;
      if (h >= mod) h -= mod;
      prefix_[i + 1] = h;
      pow_[i + 1] = mul_mod(pow_[i], base);
    }
  }

  U64 get(int l, int r) const {
    U64 sub = mul_mod(prefix_[l], pow_[r - l]);
    U64 res = prefix_[r] + mod - sub;
    if (res >= mod) res -= mod;
    return res;
  }

  bool same(int l1, int r1, int l2, int r2) const {
    if (r1 - l1 != r2 - l2) return false;
    return get(l1, r1) == get(l2, r2);
  }

  int lcp(int l1, int r1, int l2, int r2) const {
    int lo = 0;
    int hi = std::min(r1 - l1, r2 - l2) + 1;
    while (hi - lo > 1) {
      int mid = (lo + hi) / 2;
      if (get(l1, l1 + mid) == get(l2, l2 + mid)) {
        lo = mid;
      } else {
        hi = mid;
      }
    }
    return lo;
  }

 private:
  std::vector<U64> prefix_;
  std::vector<U64> pow_;
};

// Keep the query loop out of main so that its code generation does not
// depend on the surrounding input handling.
__attribute__((noinline)) unsigned long long run_queries(
    const PlainRollingHash& rh, const std::vector<Query>& queries) {
  unsigned long long ans_hash = 0ULL;
  for (const Query& qry : queries) {
    int res = 0;
    if (qry.t == 0) {
      res = (int)rh.same(qry.l1, qry.r1, qry.l2, qry.r2);
    } else {
      res = rh.lcp(qry.l1, qry.r1, qry.l2, qry.r2);
    }
    ans_hash =
        library3372::internal::hash_combine(ans_hash, (unsigned long long)res);
  }
  return ans_hash;
}

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  std::cin >> n >> q;
  std::vector<long long> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }
  std::vector<Query> queries(q);
  for (int i = 0; i < q; ++i) {
    std::cin >> queries[i].t >> queries[i].l1 >> queries[i].r1 >>
        queries[i].l2 >> queries[i].r2;
  }

  library3372::internal::Timer timer;
  PlainRollingHash rh(a);
  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = run_queries(rh, queries);
  double query_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time query " << query_sec << "\n";
  return 0;
}
