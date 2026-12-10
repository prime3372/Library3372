// Repository: Library3372
// File: tests/string/lcp_array_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/string/lcp_array_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/string/lcp_array.hpp"

#include <bit>
#include <cassert>
#include <concepts>
#include <functional>
#include <limits>
#include <random>
#include <string>
#include <string_view>
#include <vector>

#include "library3372/internal/test/death_test.hpp"
#include "library3372/string/suffix_array.hpp"

namespace {

template <typename Seq>
std::vector<int> naive_lcp(const Seq& s, const std::vector<int>& sa) {
  int n = (int)s.size();
  assert((int)sa.size() == n);
  if (n <= 1) return {};
  auto eq = [](const auto& a, const auto& b) -> bool {
    if constexpr (requires {
                    { a == b } -> std::convertible_to<bool>;
                  }) {
      return a == b;
    } else {
      return !(a < b) && !(b < a);
    }
  };
  std::vector<int> lcp(n - 1);
  for (int i = 0; i < n - 1; ++i) {
    int a = sa[i];
    int b = sa[i + 1];
    int h = 0;
    while (a + h < n && b + h < n && eq(s[a + h], s[b + h])) ++h;
    lcp[i] = h;
  }
  return lcp;
}

template <typename Seq, typename Compare>
std::vector<int> naive_lcp_cmp(const Seq& s, const std::vector<int>& sa,
                               Compare compare) {
  int n = (int)s.size();
  assert((int)sa.size() == n);
  if (n <= 1) return {};
  std::vector<int> lcp(n - 1);
  for (int i = 0; i < n - 1; ++i) {
    int a = sa[i];
    int b = sa[i + 1];
    int h = 0;
    while (a + h < n && b + h < n && !compare(s[a + h], s[b + h]) &&
           !compare(s[b + h], s[a + h])) {
      ++h;
    }
    lcp[i] = h;
  }
  return lcp;
}

struct LessOnly {
  int a;
  int b;
  bool operator<(const LessOnly& other) const {
    if (a != other.a) return a < other.a;
    return b < other.b;
  }
};

struct EqOnly {
  int x;
  bool operator==(const EqOnly& other) const { return x == other.x; }
};

struct KeyLessFullEq {
  int key;
  int id;
  bool operator<(const KeyLessFullEq& other) const { return key < other.key; }
  bool operator==(const KeyLessFullEq& other) const = default;
};

struct NoOrder {
  int x;
  int y;
};

inline bool cmp_int_desc(int a, int b) { return a > b; }

template <typename T>
concept HasLcp =
    requires(const std::vector<T>& v) { library3372::lcp_array(v); };

template <typename T>
concept HasLcpFromSa =
    requires(const std::vector<T>& v, const std::vector<int>& sa) {
      library3372::lcp_array_from_sa(v, sa);
    };

template <typename T, typename Cmp>
concept HasLcpCmp = requires(const std::vector<T>& v, Cmp cmp) {
  library3372::lcp_array(v, cmp);
};

template <typename T, typename Cmp>
concept HasLcpFromSaCmp =
    requires(const std::vector<T>& v, const std::vector<int>& sa, Cmp cmp) {
      library3372::lcp_array_from_sa(v, sa, cmp);
    };

static_assert(HasLcp<int>);
static_assert(HasLcpFromSa<int>);
static_assert(HasLcp<LessOnly>);
static_assert(HasLcpFromSa<LessOnly>);
static_assert(HasLcpCmp<LessOnly, std::less<>>);
static_assert(HasLcpFromSaCmp<LessOnly, std::less<>>);
static_assert(!HasLcp<EqOnly>);
static_assert(!HasLcpFromSa<EqOnly>);
static_assert(!HasLcp<NoOrder>);
static_assert(!HasLcpFromSa<NoOrder>);
static_assert(HasLcpCmp<NoOrder, bool (*)(const NoOrder&, const NoOrder&)>);
static_assert(
    HasLcpFromSaCmp<NoOrder, bool (*)(const NoOrder&, const NoOrder&)>);
static_assert(!HasLcpCmp<NoOrder, void (*)(const NoOrder&, const NoOrder&)>);
static_assert(
    !HasLcpFromSaCmp<NoOrder, void (*)(const NoOrder&, const NoOrder&)>);

void test_empty_and_tiny() {
  assert(library3372::lcp_array(std::string_view("")).empty());
  assert(library3372::lcp_array(std::string("")).empty());
  assert(library3372::lcp_array("").empty());
  assert(library3372::lcp_array_from_sa(std::string_view(""), {}).empty());
  assert(library3372::lcp_array_from_sa(std::string(""), {}).empty());
  assert(library3372::lcp_array_from_sa("", {}).empty());

  assert(library3372::lcp_array(std::vector<int>{}).empty());
  assert(library3372::lcp_array(std::vector<int>{}, 0).empty());
  assert(library3372::lcp_array_from_sa(std::vector<int>{}, {}).empty());
  assert(library3372::lcp_array(std::vector<bool>{}).empty());
  assert(library3372::lcp_array_from_sa(std::vector<bool>{}, {}).empty());
  assert(library3372::lcp_array(std::vector<long long>{}).empty());
  assert(library3372::lcp_array(std::vector<LessOnly>{}).empty());
  assert(library3372::lcp_array_from_sa(std::vector<LessOnly>{}, {}).empty());

  assert(library3372::lcp_array("a").empty());
  assert(library3372::lcp_array_from_sa("a", {0}).empty());
  assert(library3372::lcp_array(std::vector<int>{42}).empty());
  assert(library3372::lcp_array(std::vector<int>{0}, 0).empty());
  assert(library3372::lcp_array_from_sa(std::vector<int>{42}, {0}).empty());
  assert(library3372::lcp_array(std::vector<bool>{true}).empty());
  assert(library3372::lcp_array_from_sa(std::vector<bool>{true}, {0}).empty());

  for (std::string_view sv :
       {"ab", "ba", "aa", "aba", "mississippi", "abracadabra"}) {
    auto sa = library3372::suffix_array(sv);
    auto expected = naive_lcp(sv, sa);
    assert(library3372::lcp_array(sv) == expected);
    assert(library3372::lcp_array_from_sa(sv, sa) == expected);
  }
  assert(library3372::lcp_array(std::string("mississippi")) ==
         naive_lcp(std::string("mississippi"),
                   library3372::suffix_array(std::string("mississippi"))));
}

void test_exhaustive_small() {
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
      auto sa = library3372::suffix_array(s);
      auto expected = naive_lcp(s, sa);
      assert(library3372::lcp_array(s) == expected);
      assert(library3372::lcp_array_from_sa(s, sa) == expected);
      assert(library3372::lcp_array(v, 1) == expected);
      assert(library3372::lcp_array(v) == expected);
      assert(library3372::lcp_array_from_sa(v, sa) == expected);
      assert(library3372::lcp_array(vb) == expected);
      assert(library3372::lcp_array_from_sa(vb, sa) == expected);
    }
  }
}

void test_special_patterns() {
  for (int n : {1, 2, 10, 50, 200}) {
    std::string all_eq(n, 'x');
    std::vector<int> expected(n - 1);
    for (int i = 0; i < n - 1; ++i) {
      expected[i] = i + 1;
    }
    auto sa = library3372::suffix_array(all_eq);
    assert(library3372::lcp_array(all_eq) == expected);
    assert(library3372::lcp_array_from_sa(all_eq, sa) == expected);

    std::vector<int> inc(n), dec(n);
    for (int i = 0; i < n; ++i) {
      inc[i] = i;
      dec[i] = n - 1 - i;
    }
    assert(library3372::lcp_array(inc, n - 1) == std::vector<int>(n - 1, 0));
    assert(library3372::lcp_array(inc) == std::vector<int>(n - 1, 0));
    assert(library3372::lcp_array(dec, n - 1) == std::vector<int>(n - 1, 0));
    assert(library3372::lcp_array(dec) == std::vector<int>(n - 1, 0));
  }

  // Fibonacci word
  {
    std::string a = "a", b = "b";
    while ((int)b.size() < 400) {
      std::string c = b + a;
      a = std::move(b);
      b = std::move(c);
    }
    auto sa = library3372::suffix_array(b);
    auto expected = naive_lcp(b, sa);
    assert(library3372::lcp_array(b) == expected);
    assert(library3372::lcp_array_from_sa(b, sa) == expected);
  }

  // Thue-Morse sequence
  {
    int n = 400;
    std::string tm(n, 'a');
    for (int i = 0; i < n; ++i) {
      tm[i] = std::popcount((unsigned int)i) & 1 ? 'b' : 'a';
    }
    auto sa = library3372::suffix_array(tm);
    auto expected = naive_lcp(tm, sa);
    assert(library3372::lcp_array(tm) == expected);
    assert(library3372::lcp_array_from_sa(tm, sa) == expected);
  }

  // Periodic sequences
  for (int period : {2, 7, 17}) {
    std::string s;
    for (int rep = 0; rep < 20; ++rep) {
      for (int k = 0; k < period; ++k) {
        s.push_back((char)('a' + (k % 3)));
      }
    }
    auto sa = library3372::suffix_array(s);
    auto expected = naive_lcp(s, sa);
    assert(library3372::lcp_array(s) == expected);
    assert(library3372::lcp_array_from_sa(s, sa) == expected);
  }
}

void test_types_and_upper() {
  std::mt19937_64 rng(0x9e3779b97f4a7c15ULL);

  // Overload disambiguation with non-int upper (calls (2), not (4)).
  {
    std::vector<int> v{2, 0, 1, 2};
    auto sa = library3372::suffix_array(v, 2);
    auto expected = naive_lcp(v, sa);
    assert(library3372::lcp_array(v, 2) == expected);
    assert(library3372::lcp_array(v, 2LL) == expected);
    assert(library3372::lcp_array(v, 2U) == expected);
    assert(library3372::lcp_array(v, (short)2) == expected);
  }

  // Signed and unsigned bytes
  {
    std::string raw;
    for (int i = 0; i < 256; ++i) {
      raw.push_back((char)(unsigned char)i);
    }
    for (int i = 255; i >= 0; --i) {
      raw.push_back((char)(unsigned char)i);
    }
    auto sa_str = library3372::suffix_array(raw);
    assert(library3372::lcp_array(raw) == naive_lcp(raw, sa_str));
    assert(library3372::lcp_array_from_sa(raw, sa_str) ==
           naive_lcp(raw, sa_str));

    std::vector<char> vc(raw.begin(), raw.end());
    auto sa_vc = library3372::suffix_array(vc);
    assert(library3372::lcp_array(vc) == naive_lcp(vc, sa_vc));
    assert(library3372::lcp_array_from_sa(vc, sa_vc) == naive_lcp(vc, sa_vc));

    std::vector<signed char> vsc(raw.begin(), raw.end());
    auto sa_vsc = library3372::suffix_array(vsc);
    assert(library3372::lcp_array(vsc) == naive_lcp(vsc, sa_vsc));
    assert(library3372::lcp_array_from_sa(vsc, sa_vsc) ==
           naive_lcp(vsc, sa_vsc));

    std::vector<unsigned char> vuc(raw.begin(), raw.end());
    auto sa_vuc = library3372::suffix_array(vuc);
    assert(library3372::lcp_array(vuc) == naive_lcp(vuc, sa_vuc));
    assert(library3372::lcp_array_from_sa(vuc, sa_vuc) ==
           naive_lcp(vuc, sa_vuc));
  }

  // Integer types
  {
    std::vector<short> vs(200);
    for (short& x : vs) {
      x = (short)(rng() % 5);
    }
    vs[0] = std::numeric_limits<short>::min();
    vs[1] = std::numeric_limits<short>::max();
    auto sa = library3372::suffix_array(vs);
    auto expected = naive_lcp(vs, sa);
    assert(library3372::lcp_array(vs) == expected);
    assert(library3372::lcp_array_from_sa(vs, sa) == expected);

    std::vector<unsigned short> vus(200);
    for (unsigned short& x : vus) {
      x = (unsigned short)(rng() % 5);
    }
    vus[0] = 0;
    vus[1] = std::numeric_limits<unsigned short>::max();
    sa = library3372::suffix_array(vus);
    expected = naive_lcp(vus, sa);
    assert(library3372::lcp_array(vus) == expected);
    assert(library3372::lcp_array_from_sa(vus, sa) == expected);

    std::vector<unsigned int> vui(200);
    for (unsigned int& x : vui) {
      x = (unsigned int)(rng() % 5);
    }
    vui[0] = 0;
    vui[1] = std::numeric_limits<unsigned int>::max();
    sa = library3372::suffix_array(vui);
    expected = naive_lcp(vui, sa);
    assert(library3372::lcp_array(vui) == expected);
    assert(library3372::lcp_array_from_sa(vui, sa) == expected);

    std::vector<long long> vll(200);
    for (long long& x : vll) {
      x = (long long)(rng() % 4);
    }
    vll[0] = std::numeric_limits<long long>::min();
    vll[1] = std::numeric_limits<long long>::max();
    sa = library3372::suffix_array(vll);
    expected = naive_lcp(vll, sa);
    assert(library3372::lcp_array(vll) == expected);
    assert(library3372::lcp_array_from_sa(vll, sa) == expected);

    std::vector<unsigned long long> vull(200);
    for (unsigned long long& x : vull) {
      x = rng() % 4;
    }
    vull[0] = 0;
    vull[1] = std::numeric_limits<unsigned long long>::max();
    sa = library3372::suffix_array(vull);
    expected = naive_lcp(vull, sa);
    assert(library3372::lcp_array(vull) == expected);
    assert(library3372::lcp_array_from_sa(vull, sa) == expected);

    std::vector<__int128> vi128(150);
    for (__int128& x : vi128) {
      x = (__int128)(rng() % 4) - 2;
    }
    const __int128 i128_min = (__int128)((unsigned __int128)1 << 127);
    vi128[0] = i128_min;
    vi128[1] = ~i128_min;
    sa = library3372::suffix_array(vi128);
    expected = naive_lcp(vi128, sa);
    assert(library3372::lcp_array(vi128) == expected);
    assert(library3372::lcp_array_from_sa(vi128, sa) == expected);

    std::vector<unsigned __int128> vu128(150);
    for (unsigned __int128& x : vu128) {
      x = (unsigned __int128)(rng() % 4);
    }
    vu128[0] = 0;
    vu128[1] = ~(unsigned __int128)0;
    sa = library3372::suffix_array(vu128);
    expected = naive_lcp(vu128, sa);
    assert(library3372::lcp_array(vu128) == expected);
    assert(library3372::lcp_array_from_sa(vu128, sa) == expected);
  }

  // Non-integer types
  {
    std::vector<double> vd(150);
    for (double& x : vd) {
      x = (double)(rng() % 4) * 0.25 - 0.5;
    }
    vd[0] = -0.0;
    vd[1] = 0.0;
    auto sa = library3372::suffix_array(vd);
    auto expected = naive_lcp(vd, sa);
    assert(library3372::lcp_array(vd) == expected);
    assert(library3372::lcp_array_from_sa(vd, sa) == expected);

    std::vector<std::string> vstr(120);
    for (auto& x : vstr) {
      x = std::string(1 + (rng() % 2), (char)('a' + (rng() % 2)));
    }
    sa = library3372::suffix_array(vstr);
    expected = naive_lcp(vstr, sa);
    assert(library3372::lcp_array(vstr) == expected);
    assert(library3372::lcp_array_from_sa(vstr, sa) == expected);

    std::vector<LessOnly> vlo(120);
    for (auto& x : vlo) {
      x = LessOnly{(int)(rng() % 3), (int)(rng() % 2)};
    }
    sa = library3372::suffix_array(vlo);
    expected = naive_lcp_cmp(vlo, sa, std::less<>{});
    assert(library3372::lcp_array(vlo) == expected);
    assert(library3372::lcp_array_from_sa(vlo, sa) == expected);
    assert(library3372::lcp_array(vlo, std::less<>{}) == expected);
    assert(library3372::lcp_array_from_sa(vlo, sa, std::less<>{}) == expected);

    std::vector<KeyLessFullEq> vkl(120);
    for (int i = 0; i < 120; ++i) {
      vkl[i] = KeyLessFullEq{(int)(rng() % 3), i};
    }
    sa = library3372::suffix_array(vkl);
    expected = naive_lcp_cmp(vkl, sa, std::less<>{});
    assert(library3372::lcp_array(vkl) == expected);
    assert(library3372::lcp_array_from_sa(vkl, sa) == expected);
  }
}

void test_custom_compare() {
  std::mt19937_64 rng(0x517cc1b727220a95ULL);

  for (int n : {0, 1, 2, 10, 32, 33, 64, 150}) {
    std::vector<int> v(n);
    for (int& x : v) {
      x = (int)(rng() % 50) - 25;
    }

    {
      auto sa = library3372::suffix_array(v, std::less<>{});
      auto expected = naive_lcp_cmp(v, sa, std::less<>{});
      assert(library3372::lcp_array(v, std::less<>{}) == expected);
      assert(library3372::lcp_array_from_sa(v, sa, std::less<>{}) == expected);
    }
    {
      auto sa = library3372::suffix_array(v, std::less<int>{});
      auto expected = naive_lcp_cmp(v, sa, std::less<int>{});
      assert(library3372::lcp_array(v, std::less<int>{}) == expected);
      assert(library3372::lcp_array_from_sa(v, sa, std::less<int>{}) ==
             expected);
    }
    {
      auto sa = library3372::suffix_array(v, std::greater<>{});
      auto expected = naive_lcp_cmp(v, sa, std::greater<>{});
      assert(library3372::lcp_array(v, std::greater<>{}) == expected);
      assert(library3372::lcp_array_from_sa(v, sa, std::greater<>{}) ==
             expected);
    }
    {
      auto sa = library3372::suffix_array(v, cmp_int_desc);
      auto expected = naive_lcp_cmp(v, sa, cmp_int_desc);
      assert(library3372::lcp_array(v, cmp_int_desc) == expected);
      assert(library3372::lcp_array_from_sa(v, sa, cmp_int_desc) == expected);
    }

    auto mod_cmp = [](int a, int b) {
      int ma = ((a % 5) + 5) % 5;
      int mb = ((b % 5) + 5) % 5;
      return ma < mb;
    };
    {
      auto sa = library3372::suffix_array(v, mod_cmp);
      auto expected = naive_lcp_cmp(v, sa, mod_cmp);
      assert(library3372::lcp_array(v, mod_cmp) == expected);
      assert(library3372::lcp_array_from_sa(v, sa, mod_cmp) == expected);
    }

    auto all_eq_cmp = [](int, int) { return false; };
    {
      auto sa = library3372::suffix_array(v, all_eq_cmp);
      auto expected = naive_lcp_cmp(v, sa, all_eq_cmp);
      assert(library3372::lcp_array(v, all_eq_cmp) == expected);
      assert(library3372::lcp_array_from_sa(v, sa, all_eq_cmp) == expected);
    }
  }

  // std::vector<bool> with custom comparator
  for (int n : {0, 1, 2, 10, 32, 33, 80}) {
    std::vector<bool> vb(n);
    for (int i = 0; i < n; ++i) {
      vb[i] = rng() & 1;
    }
    auto sa = library3372::suffix_array(vb, std::greater<>{});
    auto expected = naive_lcp_cmp(vb, sa, std::greater<>{});
    assert(library3372::lcp_array(vb, std::greater<>{}) == expected);
    assert(library3372::lcp_array_from_sa(vb, sa, std::greater<>{}) ==
           expected);
  }

  // Type without operator< or operator== via custom comparator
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
    {
      auto sa = library3372::suffix_array(vn, cmp_x_only);
      auto expected = naive_lcp_cmp(vn, sa, cmp_x_only);
      assert(library3372::lcp_array(vn, cmp_x_only) == expected);
      assert(library3372::lcp_array_from_sa(vn, sa, cmp_x_only) == expected);
    }
    {
      auto sa = library3372::suffix_array(vn, cmp_rev);
      auto expected = naive_lcp_cmp(vn, sa, cmp_rev);
      assert(library3372::lcp_array(vn, cmp_rev) == expected);
      assert(library3372::lcp_array_from_sa(vn, sa, cmp_rev) == expected);
    }
  }
}

std::vector<int> naive_sa_vec(const std::vector<int>& v) {
  int n = (int)v.size();
  std::vector<int> sa(n);
  for (int i = 0; i < n; ++i) {
    sa[i] = i;
  }
  std::sort(sa.begin(), sa.end(), [&](int a, int b) {
    int lim = n - (a > b ? a : b);
    for (int k = 0; k < lim; ++k) {
      if (v[a + k] != v[b + k]) return v[a + k] < v[b + k];
    }
    return a > b;
  });
  return sa;
}

void test_random_medium() {
  std::mt19937_64 rng(0x243f6a8885a308d3ULL);
  for (int n : {50, 100, 250}) {
    for (int sigma : {2, 4, 26, 200, 300}) {
      for (int trial = 0; trial < 3; ++trial) {
        std::string s(n, 'a');
        std::vector<int> v(n);
        for (int i = 0; i < n; ++i) {
          int c = (int)(rng() % (unsigned int)sigma);
          s[i] = (char)(unsigned char)c;
          v[i] = c;
        }
        auto sa = naive_sa_vec(v);
        auto expected = naive_lcp(v, sa);
        assert(library3372::lcp_array(v, sigma - 1) == expected);
        assert(library3372::lcp_array(v) == expected);
        assert(library3372::lcp_array_from_sa(v, sa) == expected);
        if (sigma <= 256) {
          assert(library3372::lcp_array(s) == expected);
          assert(library3372::lcp_array_from_sa(s, sa) == expected);
        }
      }
    }
  }
}

void test_large() {
  int n = 200000;
  std::string s(n, 'a');
  auto lcp = library3372::lcp_array(s);
  assert((int)lcp.size() == n - 1);
  for (int i = 0; i < n - 1; ++i) {
    assert(lcp[i] == i + 1);
  }
}

void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] { (void)library3372::lcp_array_from_sa("abc", {0, 1}); });
  expect_abort([] { (void)library3372::lcp_array_from_sa("abc", {0, 1, 3}); });
  expect_abort([] { (void)library3372::lcp_array_from_sa("abc", {0, 1, 1}); });
#ifdef LIBRARY3372_DEBUG
  expect_abort([] { (void)library3372::lcp_array_from_sa("ab", {1, 0}); });
  expect_abort([] { (void)library3372::lcp_array_from_sa("aa", {0, 1}); });
  expect_abort([] {
    std::string s = {'a', (char)0x80};
    (void)library3372::lcp_array_from_sa(s, {1, 0});
  });
  expect_abort([] {
    std::vector<int> v = {1, 2, 3};
    (void)library3372::lcp_array_from_sa(v, {0, 2, 1});
  });
  expect_abort([] {
    std::vector<LessOnly> v = {{1, 0}, {1, 0}};
    (void)library3372::lcp_array_from_sa(v, {0, 1});
  });
  expect_abort([] {
    std::vector<int> v = {1, 2};
    (void)library3372::lcp_array_from_sa(v, {0, 1}, std::greater<>{});
  });
#endif
#endif
}

}  // namespace

int main() {
  test_invalid_inputs();
  test_empty_and_tiny();
  test_exhaustive_small();
  test_special_patterns();
  test_types_and_upper();
  test_custom_compare();
  test_random_medium();
  test_large();
  return 0;
}
