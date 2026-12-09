// Repository: Library3372
// File: tests/string/suffix_array_test_common.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/string/suffix_array_test_common.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_TESTS_STRING_SUFFIX_ARRAY_TEST_COMMON_HPP_
#define LIBRARY3372_TESTS_STRING_SUFFIX_ARRAY_TEST_COMMON_HPP_

#include <algorithm>
#include <bit>
#include <cassert>
#include <functional>
#include <limits>
#include <numeric>
#include <random>
#include <string>
#include <string_view>
#include <vector>

#include "library3372/internal/test/death_test.hpp"
#include "library3372/string/suffix_array.hpp"

namespace library3372_test {

template <typename T, typename Compare = std::less<>>
std::vector<int> naive_sa_vec(const std::vector<T>& s,
                              Compare compare = Compare{}) {
  int n = (int)s.size();
  std::vector<int> sa(n);
  std::iota(sa.begin(), sa.end(), 0);
  std::sort(sa.begin(), sa.end(), [&](int l, int r) {
    int limit = n - (l > r ? l : r);
    for (int k = 0; k < limit; ++k) {
      if (compare(s[l + k], s[r + k])) return true;
      if (compare(s[r + k], s[l + k])) return false;
    }
    return l > r;
  });
  return sa;
}

inline std::vector<int> naive_sa_str(std::string_view s) {
  int n = (int)s.size();
  std::vector<int> sa(n);
  std::iota(sa.begin(), sa.end(), 0);
  std::sort(sa.begin(), sa.end(),
            [&](int l, int r) { return s.substr(l) < s.substr(r); });
  return sa;
}

struct LessOnly {
  int a;
  int b;
  bool operator<(const LessOnly& other) const {
    if (a != other.a) return a < other.a;
    return b < other.b;
  }
};

struct NoOrder {
  int x;
  int y;
};

inline bool cmp_int_desc(int a, int b) { return a > b; }

template <typename T>
concept HasSaVec =
    requires(const std::vector<T>& v) { library3372::suffix_array(v); };

template <typename T, typename Cmp>
concept HasSaCmp = requires(const std::vector<T>& v, Cmp cmp) {
  library3372::suffix_array(v, cmp);
};

static_assert(HasSaVec<int>);
static_assert(HasSaVec<bool>);
static_assert(HasSaVec<__int128>);
static_assert(HasSaVec<unsigned __int128>);
static_assert(HasSaVec<LessOnly>);
static_assert(!HasSaVec<NoOrder>);
static_assert(HasSaCmp<NoOrder, bool (*)(const NoOrder&, const NoOrder&)>);
static_assert(!HasSaCmp<long long, int>);
static_assert(!HasSaCmp<int, const char*>);
static_assert(!HasSaCmp<int, void (*)(int, int)>);
static_assert(!HasSaCmp<NoOrder, void (*)(const NoOrder&, const NoOrder&)>);

inline void test_empty_and_tiny() {
  assert(library3372::suffix_array(std::string_view("")).empty());
  assert(library3372::suffix_array(std::string("")).empty());
  assert(library3372::suffix_array("").empty());
  assert(library3372::suffix_array(std::vector<int>{}, 0).empty());
  assert(library3372::suffix_array(std::vector<int>{}).empty());
  assert(library3372::suffix_array(std::vector<bool>{}).empty());
  assert(library3372::suffix_array(std::vector<long long>{}).empty());
  assert(library3372::suffix_array(std::vector<LessOnly>{}).empty());

  assert((library3372::suffix_array("a") == std::vector<int>{0}));
  assert(
      (library3372::suffix_array(std::vector<int>{42}) == std::vector<int>{0}));
  assert((library3372::suffix_array(std::vector<int>{0}, 0) ==
          std::vector<int>{0}));
  assert((library3372::suffix_array(std::vector<bool>{true}) ==
          std::vector<int>{0}));

  for (std::string_view sv : {"ab", "ba", "aa", "abracadabra", "mississippi"}) {
    assert(library3372::suffix_array(sv) == naive_sa_str(sv));
    assert(library3372::suffix_array(std::string(sv)) == naive_sa_str(sv));
  }
  std::vector<int> eq2 = {1, 1};
  assert(library3372::suffix_array(eq2, 1) == naive_sa_vec(eq2));
}

inline void test_signed_and_unsigned_bytes() {
  std::string raw;
  for (int i = 0; i < 256; ++i) {
    raw.push_back((char)(unsigned char)i);
  }
  for (int i = 255; i >= 0; --i) {
    raw.push_back((char)(unsigned char)i);
  }
  assert(library3372::suffix_array(raw) == naive_sa_str(raw));

  std::vector<char> vc(raw.begin(), raw.end());
  assert(library3372::suffix_array(vc) == naive_sa_vec(vc));

  std::vector<signed char> vsc(raw.begin(), raw.end());
  assert(library3372::suffix_array(vsc) == naive_sa_vec(vsc));

  std::vector<unsigned char> vuc(raw.begin(), raw.end());
  assert(library3372::suffix_array(vuc) == naive_sa_vec(vuc));
}

inline void test_threshold_and_exhaustive_small() {
  // Exhaustive binary strings up to length 10.
  for (int n = 1; n <= 10; ++n) {
    for (int mask = 0; mask < (1 << n); ++mask) {
      std::string s(n, 'a');
      std::vector<int> v(n);
      std::vector<bool> vb(n);
      for (int i = 0; i < n; ++i) {
        int bit = (mask >> i) & 1;
        s[i] = (char)('a' + bit);
        v[i] = bit;
        vb[i] = (bit != 0);
      }
      auto expected = naive_sa_str(s);
      assert(library3372::suffix_array(s) == expected);
      assert(library3372::suffix_array(v, 1) == expected);
      assert(library3372::suffix_array(v) == expected);
      assert(library3372::suffix_array(vb) == expected);
    }
  }

  // Lengths around threshold_naive (32) and AVX2 block boundaries (32, 64, 96).
  std::mt19937_64 rng(0x123456789abcdef0ULL);
  for (int n : {30, 31, 32, 33, 34, 35, 63, 64, 65, 66, 95, 96, 97}) {
    for (int trial = 0; trial < 12; ++trial) {
      std::string s(n, 'a');
      std::vector<int> v(n);
      for (int i = 0; i < n; ++i) {
        int x = (int)(rng() % 3);
        s[i] = (char)('a' + x);
        v[i] = x;
      }
      auto expected = naive_sa_str(s);
      assert(library3372::suffix_array(s) == expected);
      assert(library3372::suffix_array(v, 2) == expected);
      assert(library3372::suffix_array(v) == expected);
    }
  }
}

inline void test_special_patterns() {
  for (int n : {1, 2, 10, 33, 100, 300}) {
    std::string all_eq(n, 'x');
    assert(library3372::suffix_array(all_eq) == naive_sa_str(all_eq));

    std::vector<int> inc(n), dec(n);
    for (int i = 0; i < n; ++i) {
      inc[i] = i;
      dec[i] = n - 1 - i;
    }
    assert(library3372::suffix_array(inc, n - 1) == naive_sa_vec(inc));
    assert(library3372::suffix_array(inc) == naive_sa_vec(inc));
    assert(library3372::suffix_array(dec, n - 1) == naive_sa_vec(dec));
    assert(library3372::suffix_array(dec) == naive_sa_vec(dec));
  }

  // Fibonacci word (deep LMS recursion).
  {
    std::string a = "a", b = "b";
    while ((int)b.size() < 400) {
      std::string c = b + a;
      a = std::move(b);
      b = std::move(c);
    }
    assert(library3372::suffix_array(b) == naive_sa_str(b));
  }

  // Thue-Morse sequence.
  {
    int n = 400;
    std::string tm(n, 'a');
    for (int i = 0; i < n; ++i) {
      tm[i] = (std::popcount((unsigned int)i) & 1) != 0 ? 'b' : 'a';
    }
    assert(library3372::suffix_array(tm) == naive_sa_str(tm));
  }

  // Alternating / periodic with trailing sentinel-like tail: [1, 0, 1, 0, 1, 0].
  {
    std::vector<int> v{1, 0, 1, 0, 1, 0};
    assert(library3372::suffix_array(v, 1) == naive_sa_vec(v));
    std::vector<int> v2(200);
    for (int i = 0; i < 200; ++i) {
      v2[i] = (i & 1) != 0 ? 0 : 1;
    }
    assert(library3372::suffix_array(v2, 1) == naive_sa_vec(v2));
  }

  // Long LMS substrings around SIMD comparison boundaries (7, 8, 9, 15, 16, 17, 25).
  for (int period : {7, 8, 9, 15, 16, 17, 25}) {
    std::string s;
    std::vector<int> v;
    for (int rep = 0; rep < 6; ++rep) {
      s.push_back('c');
      v.push_back(300);
      for (int k = 0; k < period - 2; ++k) {
        char ch = (rep % 2 == 0 && k == period - 3) ? 'b' : 'a';
        int iv = (rep % 2 == 0 && k == period - 3) ? 1 : 0;
        s.push_back(ch);
        v.push_back(iv);
      }
      s.push_back('d');
      v.push_back(301);
    }
    assert(library3372::suffix_array(s) == naive_sa_str(s));
    assert(library3372::suffix_array(v, 301) == naive_sa_vec(v));
  }
}

template <typename T>
inline void verify_sa_independent(const std::vector<T>& s,
                                  const std::vector<int>& sa) {
  int n = (int)s.size();
  assert((int)sa.size() == n);
  std::vector<char> seen(n, 0);
  for (int x : sa) {
    assert(0 <= x && x < n);
    assert(seen[x] == 0);
    seen[x] = 1;
  }
  for (int i = 0; i + 1 < n; ++i) {
    int a = sa[i];
    int b = sa[i + 1];
    int lim = n - (a > b ? a : b);
    int k = 0;
    while (k < lim && s[a + k] == s[b + k]) ++k;
    if (k == lim) {
      assert(a > b);
    } else {
      assert(s[a + k] < s[b + k]);
    }
  }
}

inline void test_integer_types_and_radix_paths() {
  std::mt19937_64 rng(0x9e3779b97f4a7c15ULL);

  // All-equal integer sequence (range == 0 fast path in suffix_array_impl).
  {
    std::vector<int> eq_int(50, 42);
    assert(library3372::suffix_array(eq_int) == naive_sa_vec(eq_int));
    std::vector<long long> eq_ll(50, -1234567890123LL);
    assert(library3372::suffix_array(eq_ll) == naive_sa_vec(eq_ll));
  }

  // Sparse upper in suffix_array(s, upper) and threshold boundaries.
  {
    std::vector<int> s(150);
    for (int& x : s) {
      x = (int)(rng() % 50000);
    }
    assert(library3372::suffix_array(s, 50000) == naive_sa_vec(s));

    // Exact upper > 4096 density boundary: upper = 4097 with n = 512 (radix:
    // 4097 > 8 * 512) vs n = 513 (int SA-IS: 4097 <= 8 * 513).
    for (int n : {512, 513}) {
      std::vector<int> sd(n);
      for (int& x : sd) {
        x = (int)(rng() % 4098);
      }
      auto sa = library3372::suffix_array(sd, 4097);
      verify_sa_independent(sd, sa);
    }
  }

  // dup_count == 256 vs 257 boundary in suffix_array_radix (n >= 256 and
  // range > max(2 * n, 4096)).
  for (int dup_count : {256, 257}) {
    constexpr int n = 400;
    std::vector<int> s(n);
    int distinct = n - dup_count;
    for (int i = 0; i < distinct; ++i) {
      s[i] = i * 1000;
    }
    for (int i = distinct; i < n; ++i) {
      s[i] = (i % distinct) * 1000;
    }
    // Shuffle deterministically.
    for (int i = n - 1; i > 0; --i) {
      int j = (int)(rng() % (unsigned int)(i + 1));
      std::swap(s[i], s[j]);
    }
    auto sa = library3372::suffix_array(s);
    verify_sa_independent(s, sa);
  }

  // upper <= 255 vs 256 with n = 4095 vs 4096 boundaries (independent check).
  for (int n : {4095, 4096}) {
    for (int upper : {255, 256}) {
      std::vector<int> vec(n);
      for (int i = 0; i < n; ++i) {
        vec[i] = (int)(rng() % (unsigned int)(upper + 1));
      }
      auto sa_u = library3372::suffix_array(vec, upper);
      auto sa_g = library3372::suffix_array(vec);
      assert(sa_u == sa_g);
      verify_sa_independent(vec, sa_u);
    }
  }

  // n = 255 vs 256 radix vs compress_sort threshold (range > max(2n, 4096)).
  for (int n : {255, 256}) {
    std::vector<int> s(n);
    for (int i = 0; i < n; ++i) {
      s[i] = (int)((rng() % 100U) * 1000000U);
    }
    assert(library3372::suffix_array(s) == naive_sa_vec(s));
  }

  // Narrow-range (<= 255) and medium-range (256..4096) integer paths with
  // non-zero min_v and negative offsets.
  {
    auto test_narrow_and_medium = [&]<typename T>(T base_val) {
      for (int span : {200, 500}) {
        std::vector<T> v(120);
        for (int i = 0; i < 120; ++i) {
          v[i] = (T)(base_val + (T)(rng() % (unsigned int)span));
        }
        assert(library3372::suffix_array(v) == naive_sa_vec(v));
      }
    };
    test_narrow_and_medium((short)-10000);
    test_narrow_and_medium((unsigned short)40000);
    test_narrow_and_medium((unsigned int)1000000000U);
    test_narrow_and_medium(-1000000000000LL);
    test_narrow_and_medium(1000000000000ULL);
    test_narrow_and_medium(((__int128)1 << 100) * -1);
    test_narrow_and_medium(((unsigned __int128)1 << 100));
  }

  // upper <= 255 with n >= 4096 fast path and int-only path with upper >= 256.
  {
    int n = 5000;
    std::string str(n, 'a');
    std::vector<int> vec(n);
    for (int i = 0; i < n; ++i) {
      int c = (int)(rng() % 5);
      str[i] = (char)('a' + c);
      vec[i] = c;
    }
    auto sa_s = library3372::suffix_array(str);
    auto sa_v = library3372::suffix_array(vec, 4);
    auto sa_g = library3372::suffix_array(vec);
    assert(sa_s == sa_v);
    assert(sa_s == sa_g);
  }

  // Radix sort path with dup_count <= 256 (mostly distinct) and > 256.
  for (int mod : {200, 1000000000}) {
    std::vector<int> s(400);
    for (int& x : s) {
      x = (int)(rng() % (unsigned int)mod) - mod / 2;
    }
    assert(library3372::suffix_array(s) == naive_sa_vec(s));
  }
  {
    // n = 600 with 300 values repeated twice -> dup_count == 300 > 256.
    std::vector<int> s(600);
    for (int i = 0; i < 600; ++i) {
      s[i] = (i % 300) * 100000;
    }
    std::shuffle(s.begin(), s.end(), rng);
    assert(library3372::suffix_array(s) == naive_sa_vec(s));
  }

  // Extreme signed and unsigned integer bounds.
  {
    std::vector<short> vs{std::numeric_limits<short>::min(),
                          std::numeric_limits<short>::max(),
                          -1,
                          0,
                          1,
                          std::numeric_limits<short>::min()};
    vs.resize(300, 0);
    for (int i = 6; i < 300; ++i) {
      vs[i] = (short)(rng());
    }
    assert(library3372::suffix_array(vs) == naive_sa_vec(vs));

    std::vector<unsigned short> vus(300);
    for (int i = 0; i < 300; ++i) {
      vus[i] = (unsigned short)(rng());
    }
    vus[0] = 0;
    vus[1] = std::numeric_limits<unsigned short>::max();
    assert(library3372::suffix_array(vus) == naive_sa_vec(vus));

    std::vector<unsigned int> vui(300);
    for (int i = 0; i < 300; ++i) {
      vui[i] = (unsigned int)rng();
    }
    vui[0] = 0;
    vui[1] = std::numeric_limits<unsigned int>::max();
    assert(library3372::suffix_array(vui) == naive_sa_vec(vui));

    std::vector<long long> vll(300);
    for (int i = 0; i < 300; ++i) {
      vll[i] = (long long)rng();
    }
    vll[0] = std::numeric_limits<long long>::min();
    vll[1] = std::numeric_limits<long long>::max();
    assert(library3372::suffix_array(vll) == naive_sa_vec(vll));

    std::vector<unsigned long long> vull(300);
    for (int i = 0; i < 300; ++i) {
      vull[i] = rng();
    }
    vull[0] = 0;
    vull[1] = std::numeric_limits<unsigned long long>::max();
    assert(library3372::suffix_array(vull) == naive_sa_vec(vull));

    std::vector<__int128> vi128(300);
    for (int i = 0; i < 300; ++i) {
      vi128[i] = (((__int128)(long long)rng()) << 64) | rng();
    }
    const __int128 i128_min = (__int128)((unsigned __int128)1 << 127);
    vi128[0] = i128_min;
    vi128[1] = ~i128_min;
    assert(library3372::suffix_array(vi128) == naive_sa_vec(vi128));

    std::vector<unsigned __int128> vu128(300);
    for (int i = 0; i < 300; ++i) {
      vu128[i] = (((unsigned __int128)rng()) << 64) | rng();
    }
    vu128[0] = 0;
    vu128[1] = ~(unsigned __int128)0;
    assert(library3372::suffix_array(vu128) == naive_sa_vec(vu128));
  }
}

inline void test_non_integer_types() {
  std::mt19937_64 rng(0xfeedfacecafebeefULL);

  std::vector<double> vd(150);
  for (int i = 0; i < 150; ++i) {
    vd[i] = (double)(rng() % 10) * 0.25 - 1.0;
  }
  vd[0] = -0.0;
  vd[1] = 0.0;
  assert(library3372::suffix_array(vd) == naive_sa_vec(vd));

  std::vector<std::string> vstr(120);
  for (int i = 0; i < 120; ++i) {
    vstr[i] = std::string(1 + (rng() % 3), (char)('a' + (rng() % 3)));
  }
  assert(library3372::suffix_array(vstr) == naive_sa_vec(vstr));

  std::vector<LessOnly> vlo(120);
  for (int i = 0; i < 120; ++i) {
    vlo[i] = LessOnly{(int)(rng() % 4), (int)(rng() % 3)};
  }
  assert(library3372::suffix_array(vlo) == naive_sa_vec(vlo));
}

inline void test_random_medium() {
  std::mt19937_64 rng(0x243f6a8885a308d3ULL);
  for (int n : {50, 100, 250}) {
    for (int sigma : {2, 4, 26, 200, 300}) {
      std::string s(n, 'a');
      std::vector<int> v(n);
      for (int i = 0; i < n; ++i) {
        int c = (int)(rng() % (unsigned int)sigma);
        s[i] = (char)(unsigned char)c;
        v[i] = c;
      }
      assert(library3372::suffix_array(v, sigma - 1) == naive_sa_vec(v));
      assert(library3372::suffix_array(v) == naive_sa_vec(v));
      if (sigma <= 256) {
        assert(library3372::suffix_array(s) == naive_sa_str(s));
      }
    }
  }
}

inline void test_custom_compare() {
  std::mt19937_64 rng(0x517cc1b727220a95ULL);

  // Overload disambiguation with non-int upper (calls (1), not (3)).
  {
    std::vector<int> v{2, 0, 1, 2};
    auto expected = naive_sa_vec(v);
    assert(library3372::suffix_array(v, 2LL) == expected);
    assert(library3372::suffix_array(v, 2U) == expected);
    assert(library3372::suffix_array(v, (short)2) == expected);
  }

  // Empty, n = 1, n = 2, small (n <= 32), boundary, and medium with custom
  // comparators.
  for (int n : {0, 1, 2, 10, 32, 33, 64, 150}) {
    std::vector<int> v(n);
    for (int& x : v) {
      x = (int)(rng() % 50) - 25;
    }
    assert(library3372::suffix_array(v, std::less<>{}) == naive_sa_vec(v));
    assert(library3372::suffix_array(v, std::less<int>{}) == naive_sa_vec(v));
    assert(library3372::suffix_array(v, std::greater<>{}) ==
           naive_sa_vec(v, std::greater<>{}));
    assert(library3372::suffix_array(v, cmp_int_desc) ==
           naive_sa_vec(v, cmp_int_desc));

    auto mod_cmp = [](int a, int b) {
      int ma = ((a % 5) + 5) % 5;
      int mb = ((b % 5) + 5) % 5;
      return ma < mb;
    };
    assert(library3372::suffix_array(v, mod_cmp) == naive_sa_vec(v, mod_cmp));

    // All-equivalent under custom comparator.
    auto all_eq_cmp = [](int, int) { return false; };
    assert(library3372::suffix_array(v, all_eq_cmp) ==
           naive_sa_vec(v, all_eq_cmp));
  }

  // std::vector<bool> with SA-IS (n > 32, default less) and custom comparator.
  for (int n : {0, 1, 2, 10, 32, 33, 64, 65, 96, 97, 200}) {
    std::vector<bool> vb(n);
    for (int i = 0; i < n; ++i) {
      vb[i] = ((rng() & 1) != 0);
    }
    assert(library3372::suffix_array(vb) == naive_sa_vec(vb));
    assert(library3372::suffix_array(vb, std::less<>{}) == naive_sa_vec(vb));
    assert(library3372::suffix_array(vb, std::less<bool>{}) ==
           naive_sa_vec(vb));
    assert(library3372::suffix_array(vb, std::greater<>{}) ==
           naive_sa_vec(vb, std::greater<>{}));
  }

  // All-distinct elements with n > 32 exercising early return in
  // suffix_array_compress_sort (now == n - 1).
  for (int n : {33, 64, 150}) {
    std::vector<int> v_distinct(n);
    std::iota(v_distinct.begin(), v_distinct.end(), 0);
    std::shuffle(v_distinct.begin(), v_distinct.end(), rng);
    assert(library3372::suffix_array(v_distinct, std::greater<>{}) ==
           naive_sa_vec(v_distinct, std::greater<>{}));

    std::vector<double> d_distinct(n);
    for (int i = 0; i < n; ++i) {
      d_distinct[i] = (double)v_distinct[i] * 0.5;
    }
    assert(library3372::suffix_array(d_distinct) == naive_sa_vec(d_distinct));
  }

  // Type without operator< sorted via custom comparator.
  for (int n : {0, 1, 2, 20, 33, 120}) {
    std::vector<NoOrder> vn(n);
    for (auto& e : vn) {
      e = NoOrder{(int)(rng() % 4), (int)(rng() % 3)};
    }
    auto cmp_x_only = [](const NoOrder& a, const NoOrder& b) {
      return a.x < b.x;
    };
    auto cmp_rev = [](const NoOrder& a, const NoOrder& b) {
      if (a.x != b.x) return a.x > b.x;
      return a.y < b.y;
    };
    assert(library3372::suffix_array(vn, cmp_x_only) ==
           naive_sa_vec(vn, cmp_x_only));
    assert(library3372::suffix_array(vn, cmp_rev) == naive_sa_vec(vn, cmp_rev));
  }
}

inline void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] {
    std::vector<int> s{0, -1, 1};
    (void)library3372::suffix_array(s, 2);
  });
  expect_abort([] {
    std::vector<int> s{0, 3, 1};
    (void)library3372::suffix_array(s, 2);
  });
  expect_abort([] {
    std::vector<int> s{0, 1};
    (void)library3372::suffix_array(s, -1);
  });
#endif
}

inline void run_all_suffix_array_tests() {
  test_invalid_inputs();
  test_empty_and_tiny();
  test_signed_and_unsigned_bytes();
  test_threshold_and_exhaustive_small();
  test_special_patterns();
  test_integer_types_and_radix_paths();
  test_non_integer_types();
  test_random_medium();
  test_custom_compare();
}

}  // namespace library3372_test

#endif  // LIBRARY3372_TESTS_STRING_SUFFIX_ARRAY_TEST_COMMON_HPP_
