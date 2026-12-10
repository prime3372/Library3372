// Repository: Library3372
// File: tests/string/rolling_hash_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/string/rolling_hash_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/string/rolling_hash.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <concepts>
#include <limits>
#include <random>
#include <set>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include "library3372/internal/test/death_test.hpp"

namespace {

constexpr unsigned long long hash_mod = (1ULL << 61) - 1ULL;

template <typename Seq1, typename Seq2>
int naive_lcp(const Seq1& a, int l1, int r1, const Seq2& b, int l2, int r2) {
  int lim = std::min(r1 - l1, r2 - l2);
  int res = 0;
  while (res < lim && a[l1 + res] == b[l2 + res]) ++res;
  return res;
}

template <typename T>
concept CanConstructRH =
    requires(const std::vector<T>& v) { library3372::RollingHash(v); };

template <typename T>
concept CanConstructWithBase =
    requires(const std::vector<T>& v) { library3372::RollingHash(v, 1ULL); };

struct Dummy {};

static_assert(CanConstructRH<bool>);
static_assert(CanConstructRH<char>);
static_assert(CanConstructRH<signed char>);
static_assert(CanConstructRH<unsigned char>);
static_assert(CanConstructRH<short>);
static_assert(CanConstructRH<unsigned short>);
static_assert(CanConstructRH<int>);
static_assert(CanConstructRH<unsigned int>);
static_assert(CanConstructRH<long long>);
static_assert(CanConstructRH<unsigned long long>);
static_assert(CanConstructRH<__int128>);
static_assert(CanConstructRH<unsigned __int128>);
static_assert(!CanConstructRH<double>);
static_assert(!CanConstructRH<std::string>);
static_assert(!CanConstructRH<Dummy>);
static_assert(!CanConstructWithBase<int>);

template <typename T>
concept CanStaticHash = requires(const std::vector<T>& v) {
  { library3372::RollingHash::hash(v) } -> std::same_as<unsigned long long>;
};

static_assert(CanStaticHash<bool>);
static_assert(CanStaticHash<char>);
static_assert(CanStaticHash<int>);
static_assert(CanStaticHash<__int128>);
static_assert(CanStaticHash<unsigned __int128>);
static_assert(!CanStaticHash<double>);
static_assert(!CanStaticHash<std::string>);
static_assert(!CanStaticHash<Dummy>);

template <typename RH>
concept HasLcp4 = requires(const RH& rh) { rh.lcp(0, 0, 0, 0); };
template <typename RH>
concept HasLcp5 = requires(const RH& rh) { rh.lcp(rh, 0, 0, 0, 0); };
template <typename RH>
concept HasLcp2 = requires(const RH& rh) { rh.lcp(0, 0); };
template <typename RH>
concept HasLcp3Other = requires(const RH& rh) { rh.lcp(rh, 0, 0); };
template <typename RH>
concept HasLcp5OtherMid = requires(const RH& rh) { rh.lcp(0, 0, rh, 0, 0); };

static_assert(HasLcp4<library3372::RollingHash>);
static_assert(HasLcp5<library3372::RollingHash>);
static_assert(!HasLcp2<library3372::RollingHash>);
static_assert(!HasLcp3Other<library3372::RollingHash>);
static_assert(!HasLcp5OtherMid<library3372::RollingHash>);

template <typename RH>
concept HasSame4 = requires(const RH& rh) {
  { rh.same(0, 0, 0, 0) } -> std::same_as<bool>;
};
template <typename RH>
concept HasSame5 = requires(const RH& rh) {
  { rh.same(rh, 0, 0, 0, 0) } -> std::same_as<bool>;
};
template <typename RH>
concept HasSame2 = requires(const RH& rh) { rh.same(0, 0); };

static_assert(HasSame4<library3372::RollingHash>);
static_assert(HasSame5<library3372::RollingHash>);
static_assert(!HasSame2<library3372::RollingHash>);

void test_empty_and_tiny() {
  library3372::RollingHash empty_def;
  assert(empty_def.size() == 0);
  assert(empty_def.get(0, 0) == 0ULL);
  assert(empty_def.lcp(0, 0, 0, 0) == 0);
  assert(empty_def.same(0, 0, 0, 0));

  library3372::RollingHash empty_sv("");
  assert(empty_sv.size() == 0);
  assert(empty_sv.get(0, 0) == 0ULL);
  assert(empty_def.lcp(empty_sv, 0, 0, 0, 0) == 0);
  assert(empty_def.same(empty_sv, 0, 0, 0, 0));

  library3372::RollingHash empty_vec(std::vector<int>{});
  assert(empty_vec.size() == 0);
  assert(empty_vec.get(0, 0) == 0ULL);

  library3372::RollingHash single("a");
  assert(single.size() == 1);
  assert(single.get(0, 0) == 0ULL);
  assert(single.get(1, 1) == 0ULL);
  assert(single.get(0, 1) != 0ULL);
  assert(single.lcp(0, 1, 0, 1) == 1);
  assert(single.lcp(0, 1, 1, 1) == 0);
  assert(single.lcp(empty_def, 0, 1, 0, 0) == 0);
  assert(empty_def.lcp(single, 0, 0, 0, 1) == 0);
  assert(single.same(0, 1, 0, 1));
  assert(!single.same(0, 1, 1, 1));
  assert(!single.same(empty_def, 0, 1, 0, 0));
  assert(!empty_def.same(single, 0, 0, 0, 1));
}

void test_substrings_and_lcp_exhaustive() {
  const std::vector<std::string> samples = {
      "a",       "aa",          "ab",          "aba",
      "abacaba", "abracadabra", "mississippi", "aaabaabaaabaaacaaabaaab",
  };
  for (const std::string& s : samples) {
    library3372::RollingHash rh(s);
    int n = (int)s.size();
    assert(rh.size() == n);

    for (int l1 = 0; l1 <= n; ++l1) {
      for (int r1 = l1; r1 <= n; ++r1) {
        if (l1 == r1) {
          assert(rh.get(l1, r1) == 0ULL);
        } else {
          assert(rh.get(l1, r1) < hash_mod);
        }
        for (int l2 = 0; l2 <= n; ++l2) {
          for (int r2 = l2; r2 <= n; ++r2) {
            bool same = (s.substr(l1, r1 - l1) == s.substr(l2, r2 - l2));
            assert((rh.get(l1, r1) == rh.get(l2, r2)) == same);
            assert(rh.same(l1, r1, l2, r2) == same);
            assert(rh.lcp(l1, r1, l2, r2) == naive_lcp(s, l1, r1, s, l2, r2));
          }
        }
      }
    }
  }
}

void test_cross_instance() {
  std::string s = "abracadabra";
  std::string t = "cadabraabra";
  library3372::RollingHash rhs(s);
  library3372::RollingHash rht(t);

  int ns = (int)s.size();
  int nt = (int)t.size();
  for (int l1 = 0; l1 <= ns; ++l1) {
    for (int r1 = l1; r1 <= ns; ++r1) {
      for (int l2 = 0; l2 <= nt; ++l2) {
        for (int r2 = l2; r2 <= nt; ++r2) {
          bool same = (s.substr(l1, r1 - l1) == t.substr(l2, r2 - l2));
          assert((rhs.get(l1, r1) == rht.get(l2, r2)) == same);
          assert(rhs.same(rht, l1, r1, l2, r2) == same);
          assert(rhs.lcp(rht, l1, r1, l2, r2) ==
                 naive_lcp(s, l1, r1, t, l2, r2));
        }
      }
    }
  }
}

void test_zero_and_boundary_integers() {
  // Leading zeros must not collide
  {
    library3372::RollingHash z0(std::vector<int>{0});
    library3372::RollingHash z00(std::vector<int>{0, 0});
    library3372::RollingHash z01(std::vector<int>{0, 1});
    library3372::RollingHash z1(std::vector<int>{1});
    assert(z0.get(0, 1) != 0ULL);
    assert(z0.get(0, 1) != z00.get(0, 2));
    assert(z01.get(0, 2) != z1.get(0, 1));
  }

  // String and vector<int> ASCII compatibility
  {
    std::string s = "Hello, World!\x00\xff";
    s.push_back('\0');
    s.push_back('\xff');
    std::vector<int> v;
    for (char c : s) {
      v.push_back((int)c);
    }
    library3372::RollingHash rhs(s);
    library3372::RollingHash rhv(v);
    assert(rhs.get(0, rhs.size()) == rhv.get(0, rhv.size()));
    assert(rhs.lcp(rhv, 0, rhs.size(), 0, rhv.size()) == rhs.size());
  }

  // Consistency across signed/unsigned types for identical mathematical values
  {
    library3372::RollingHash ri(std::vector<int>{-1, 0, 1, 100});
    library3372::RollingHash rll(std::vector<long long>{-1, 0, 1, 100});
    library3372::RollingHash ri128(std::vector<__int128>{-1, 0, 1, 100});
    assert(ri.get(0, 4) == rll.get(0, 4));
    assert(ri.get(0, 4) == ri128.get(0, 4));

    // -1 vs unsigned int max (2^32 - 1) must differ
    library3372::RollingHash r_neg1(std::vector<int>{-1});
    library3372::RollingHash r_u32max(
        std::vector<unsigned int>{std::numeric_limits<unsigned int>::max()});
    assert(r_neg1.get(0, 1) != r_u32max.get(0, 1));
  }

  // Boundary values around 2^60, 2^61 - 1, min/max of integer types
  {
    std::vector<__int128> vals = {
        std::numeric_limits<__int128>::min(),
        (__int128)std::numeric_limits<long long>::min(),
        (__int128)std::numeric_limits<int>::min(),
        -((__int128)1 << 59) - 1,
        -((__int128)1 << 59),
        -((__int128)1 << 59) + 1,
        -1,
        0,
        1,
        ((__int128)1 << 59) - 1,
        (__int128)1 << 59,
        ((__int128)1 << 59) + 1,
        ((__int128)1 << 60) - 1,
        (__int128)1 << 60,
        ((__int128)1 << 61) - 2,
        (__int128)hash_mod,
        (__int128)hash_mod + 1,
        (__int128)std::numeric_limits<long long>::max(),
        (__int128)std::numeric_limits<unsigned long long>::max(),
        ((__int128)1 << 120),
        std::numeric_limits<__int128>::max(),
    };
    library3372::RollingHash rh(vals);
    int n = (int)vals.size();
    std::set<unsigned long long> hashes;
    for (int i = 0; i < n; ++i) {
      unsigned long long h = rh.get(i, i + 1);
      assert(h > 0ULL && h < hash_mod);
      hashes.insert(h);
    }
    assert((int)hashes.size() == n);
  }

  // Consistency across types at the boundaries of the directly encoded range
  {
    constexpr long long h = 1LL << 59;
    std::vector<long long> vll = {-h - 1, -h,    -h + 1, -1,   0,
                                  1,      h - 1, h,      h + 1};
    std::vector<__int128> v128(vll.begin(), vll.end());
    library3372::RollingHash r_ll(vll);
    library3372::RollingHash r_128(v128);
    assert(r_ll.get(0, (int)vll.size()) == r_128.get(0, (int)vll.size()));

    std::vector<long long> nonneg = {0, 1, h - 1, h, h + 1, (1LL << 60) - 1};
    std::vector<unsigned long long> unsigned_nonneg(nonneg.begin(),
                                                    nonneg.end());
    std::vector<unsigned __int128> u128(nonneg.begin(), nonneg.end());
    library3372::RollingHash r_s(nonneg);
    library3372::RollingHash r_u(unsigned_nonneg);
    library3372::RollingHash r_u128(u128);
    int m = (int)nonneg.size();
    assert(r_s.get(0, m) == r_u.get(0, m));
    assert(r_s.get(0, m) == r_u128.get(0, m));
    for (int i = 0; i < m; ++i) {
      assert(r_s.get(i, i + 1) == r_u.get(i, i + 1));
    }
  }
}

void test_integer_types() {
  std::mt19937_64 rng(0x9e3779b97f4a7c15ULL);

  // Bytes
  {
    std::string raw;
    for (int i = 0; i < 256; ++i) {
      raw.push_back((char)(unsigned char)i);
    }
    std::vector<char> vc(raw.begin(), raw.end());
    std::vector<signed char> vsc(raw.begin(), raw.end());
    std::vector<unsigned char> vuc(raw.begin(), raw.end());
    std::vector<int> vi(raw.begin(), raw.end());
    library3372::RollingHash r_str(raw);
    library3372::RollingHash r_c(vc);
    library3372::RollingHash r_sc(vsc);
    library3372::RollingHash r_uc(vuc);
    library3372::RollingHash r_vi(vi);
    assert(r_str.get(0, 256) == r_c.get(0, 256));
    assert(r_str.get(0, 256) == r_vi.get(0, 256));
    assert(r_str.get(0, 128) == r_sc.get(0, 128));
    assert(r_str.get(0, 128) == r_uc.get(0, 128));
    if constexpr (std::is_signed_v<char>) {
      assert(r_str.get(0, 256) == r_sc.get(0, 256));
      assert(r_str.get(128, 256) != r_uc.get(128, 256));
    } else {
      assert(r_str.get(0, 256) == r_uc.get(0, 256));
      assert(r_str.get(128, 256) != r_sc.get(128, 256));
    }

    library3372::RollingHash r_c255(std::string("\xff"));
    library3372::RollingHash r_c255_int(std::vector<int>{(int)'\xff'});
    assert(r_c255.get(0, 1) == r_c255_int.get(0, 1));
  }

  // bool
  {
    std::vector<bool> vb(100);
    std::vector<int> vi(100);
    for (int i = 0; i < 100; ++i) {
      int b = (int)(rng() & 1ULL);
      vb[i] = (b != 0);
      vi[i] = b;
    }
    library3372::RollingHash rh_b(vb);
    library3372::RollingHash rh_i(vi);
    assert(rh_b.get(0, 100) == rh_i.get(0, 100));
    assert(rh_b.get(17, 63) == rh_i.get(17, 63));
  }

  // 16 / 32 / 64 / 128 bit types
  {
    std::vector<short> vs(80);
    std::vector<unsigned short> vus(80);
    std::vector<unsigned int> vui(80);
    std::vector<long long> vll(80);
    std::vector<unsigned long long> vull(80);
    std::vector<unsigned __int128> vu128(80);
    for (int i = 0; i < 80; ++i) {
      vs[i] = (short)((int)(rng() % 5) - 2);
      vus[i] = (unsigned short)(rng() % 5);
      vui[i] = (unsigned int)rng();
      vll[i] = (long long)rng();
      vull[i] = rng();
      vu128[i] = (((unsigned __int128)rng()) << 64) | rng();
    }
    vs[10] = vs[0];
    vs[11] = vs[1];
    library3372::RollingHash r_s(vs);
    library3372::RollingHash r_us(vus);
    library3372::RollingHash r_ui(vui);
    library3372::RollingHash r_ll(vll);
    library3372::RollingHash r_ull(vull);
    library3372::RollingHash r_u128(vu128);
    assert(r_s.get(0, 2) == r_s.get(10, 12));
    assert(r_us.size() == 80);
    assert(r_ui.size() == 80);
    assert(r_ll.size() == 80);
    assert(r_ull.size() == 80);
    assert(r_u128.size() == 80);
  }
}

void test_special_patterns_and_random() {
  std::mt19937_64 rng(0x517cc1b727220a95ULL);

  // Thue-Morse
  {
    int n = 256;
    std::string tm(n, 'a');
    for (int i = 0; i < n; ++i) {
      tm[i] = (std::popcount((unsigned int)i) & 1) != 0 ? 'b' : 'a';
    }
    library3372::RollingHash rh(tm);
    for (int q = 0; q < 200; ++q) {
      int l1 = (int)(rng() % (unsigned int)n);
      int l2 = (int)(rng() % (unsigned int)n);
      assert(rh.lcp(l1, n, l2, n) == naive_lcp(tm, l1, n, tm, l2, n));
    }
  }

  // Random LCP queries on periodic / biased strings
  {
    int n = 1000;
    std::string s(n, 'a');
    for (int i = 0; i < n; ++i) {
      if (rng() % 50 == 0) s[i] = 'b';
    }
    library3372::RollingHash rh(s);
    for (int q = 0; q < 500; ++q) {
      int l1 = (int)(rng() % (unsigned int)n);
      int r1 = l1 + (int)(rng() % (unsigned int)(n - l1 + 1));
      int l2 = (int)(rng() % (unsigned int)n);
      int r2 = l2 + (int)(rng() % (unsigned int)(n - l2 + 1));
      assert(rh.lcp(l1, r1, l2, r2) == naive_lcp(s, l1, r1, s, l2, r2));
      bool same = (s.substr(l1, r1 - l1) == s.substr(l2, r2 - l2));
      assert((rh.get(l1, r1) == rh.get(l2, r2)) == same);
      assert(rh.same(l1, r1, l2, r2) == same);
    }
  }
}

void test_large() {
  int n = 200000;
  std::string s(n, 'a');
  for (int i = 0; i < n; ++i) {
    s[i] = (char)('a' + (i % 7));
  }
  library3372::RollingHash rh(s);
  assert(rh.size() == n);
  assert(rh.get(0, n - 7) == rh.get(7, n));
  assert(rh.same(0, n - 7, 7, n));
  assert(!rh.same(0, n - 7, 6, n));
  assert(rh.lcp(0, n, 7, n) == n - 7);
  assert(rh.lcp(0, n, 1, n) == 0);

  // Shorter instance after longer one: default_pow_table must stay valid
  library3372::RollingHash rh_short("abcdefg");
  assert(rh_short.get(0, 7) != 0ULL);
  assert(rh.get(0, 7) == rh_short.get(0, 7));
  library3372::RollingHash rh_diff("bcdefgh");
  assert(rh.get(0, 7) != rh_diff.get(0, 7));

  // Even longer instance triggers reallocation of pow_table
  std::string s2(n * 2, 'a');
  for (int i = 0; i < n * 2; ++i) {
    s2[i] = (char)('a' + (i % 7));
  }
  library3372::RollingHash rh2(s2);
  assert(rh.get(0, n) == rh2.get(0, n));
  assert(rh.same(rh2, 0, n, 0, n));
  assert(!rh.same(rh2, 0, n, 0, n * 2));
  assert(rh.lcp(rh2, 0, n, 0, n * 2) == n);
}

}  // namespace

void test_static_hash() {
  std::mt19937_64 rng(0x13198a2e03707344ULL);

  assert(library3372::RollingHash::hash(std::string_view("")) == 0ULL);
  assert(library3372::RollingHash::hash(std::string("")) == 0ULL);
  assert(library3372::RollingHash::hash("") == 0ULL);
  assert(library3372::RollingHash::hash(std::vector<int>{}) == 0ULL);
  assert(library3372::RollingHash::hash(std::vector<bool>{}) == 0ULL);

  for (int len = 1; len <= 25; ++len) {
    std::string s(len, 'a');
    std::vector<int> vi(len);
    std::vector<long long> vll(len);
    std::vector<__int128> vi128(len);
    for (int i = 0; i < len; ++i) {
      int c = (int)(rng() % 26ULL);
      s[i] = (char)('a' + c);
      vi[i] = (int)s[i];
      vll[i] = vi[i];
      vi128[i] = vi[i];
    }
    unsigned long long h = library3372::RollingHash::hash(s);
    assert(h > 0ULL && h < hash_mod);
    assert(h == library3372::RollingHash(s).get(0, len));
    assert(h == library3372::RollingHash::hash(vi));
    assert(h == library3372::RollingHash::hash(vll));
    assert(h == library3372::RollingHash::hash(vi128));
  }

  // Edge values: bool, negative numbers, and 128-bit integers
  {
    std::vector<bool> vb = {false, true, true, false, true, false, false};
    std::vector<int> vbi = {0, 1, 1, 0, 1, 0, 0};
    assert(library3372::RollingHash::hash(vb) ==
           library3372::RollingHash(vb).get(0, (int)vb.size()));
    assert(library3372::RollingHash::hash(vb) ==
           library3372::RollingHash::hash(vbi));

    std::vector<__int128> edge_vals = {
        std::numeric_limits<__int128>::min(),
        (__int128)std::numeric_limits<long long>::min(),
        -1,
        0,
        1,
        ((__int128)1 << 60) - 1,
        (__int128)1 << 60,
        (__int128)hash_mod,
        (__int128)std::numeric_limits<unsigned long long>::max(),
        std::numeric_limits<__int128>::max(),
    };
    assert(library3372::RollingHash::hash(edge_vals) ==
           library3372::RollingHash(edge_vals).get(0, (int)edge_vals.size()));
  }

  // Leading zeros must differ in static hash too
  assert(library3372::RollingHash::hash(std::vector<int>{0, 1}) !=
         library3372::RollingHash::hash(std::vector<int>{1}));

  // Substring equality between static hash and RollingHash::get
  {
    std::string text = "abracadabra";
    library3372::RollingHash rh(text);
    assert(library3372::RollingHash::hash("cadabra") == rh.get(4, 11));
    assert(library3372::RollingHash::hash("abra") == rh.get(0, 4));
    assert(library3372::RollingHash::hash("abra") == rh.get(7, 11));
  }

  // Large sequence
  {
    int n = 200000;
    std::string big(n, 'x');
    for (int i = 0; i < n; ++i) {
      big[i] = (char)('a' + (i % 13));
    }
    assert(library3372::RollingHash::hash(big) ==
           library3372::RollingHash(big).get(0, n));
  }
}

void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] {
    library3372::RollingHash rh;
    (void)rh.get(0, 1);
  });
  expect_abort([] {
    library3372::RollingHash rh("abc");
    (void)rh.get(-1, 1);
  });
  expect_abort([] {
    library3372::RollingHash rh("abc");
    (void)rh.get(2, 1);
  });
  expect_abort([] {
    library3372::RollingHash rh("abc");
    (void)rh.get(0, 4);
  });
  expect_abort([] {
    library3372::RollingHash rh("abc");
    (void)rh.same(-1, 1, 0, 1);
  });
  expect_abort([] {
    library3372::RollingHash rh("abc");
    (void)rh.same(0, 1, 2, 1);
  });
  expect_abort([] {
    library3372::RollingHash rh("abc");
    (void)rh.lcp(-1, 1, 0, 1);
  });
  expect_abort([] {
    library3372::RollingHash rh("abc");
    (void)rh.lcp(0, 1, 0, 4);
  });
#endif
}

int main() {
  test_invalid_inputs();
  test_empty_and_tiny();
  test_static_hash();
  test_substrings_and_lcp_exhaustive();
  test_cross_instance();
  test_zero_and_boundary_integers();
  test_integer_types();
  test_special_patterns_and_random();
  test_large();
  return 0;
}
