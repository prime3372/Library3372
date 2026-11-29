// Repository: Library3372
// File: tests/string/z_algorithm_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/string/z_algorithm_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/string/z_algorithm.hpp"

#include <bit>
#include <cassert>
#include <concepts>
#include <functional>
#include <limits>
#include <random>
#include <string>
#include <string_view>
#include <vector>

namespace {

template <typename Seq> std::vector<int> naive_z(const Seq& s) {
  int n = (int)s.size();
  if (n == 0) return {};
  auto eq = [](const auto& a, const auto& b) -> bool {
    if constexpr (requires {
                    { a == b } -> std::convertible_to<bool>;
                  }) {
      return a == b;
    } else {
      return !(a < b) && !(b < a);
    }
  };
  std::vector<int> z(n);
  z[0] = n;
  for (int i = 1; i < n; ++i) {
    int h = 0;
    while (i + h < n && eq(s[h], s[i + h])) {
      ++h;
    }
    z[i] = h;
  }
  return z;
}

template <typename Seq, typename Eq>
std::vector<int> naive_z_eq(const Seq& s, Eq eq) {
  int n = (int)s.size();
  if (n == 0) return {};
  std::vector<int> z(n);
  z[0] = n;
  for (int i = 1; i < n; ++i) {
    int h = 0;
    while (i + h < n && eq(s[h], s[i + h])) {
      ++h;
    }
    z[i] = h;
  }
  return z;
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

struct NoOrder {
  int x;
  int y;
};

inline bool eq_int_mod5(int a, int b) {
  int ma = ((a % 5) + 5) % 5;
  int mb = ((b % 5) + 5) % 5;
  return ma == mb;
}

template <typename T>
concept HasZ =
    requires(const std::vector<T>& v) { library3372::z_algorithm(v); };

template <typename T, typename Eq>
concept HasZWithEq = requires(const std::vector<T>& v, Eq eq) {
  library3372::z_algorithm(v, eq);
};

static_assert(HasZ<int>);
static_assert(HasZ<__int128>);
static_assert(HasZ<unsigned __int128>);
static_assert(HasZ<bool>);
static_assert(HasZ<LessOnly>);
static_assert(HasZ<EqOnly>);
static_assert(!HasZ<NoOrder>);
static_assert(HasZWithEq<NoOrder, bool (*)(const NoOrder&, const NoOrder&)>);

void test_empty_and_tiny() {
  assert(library3372::z_algorithm(std::string_view("")).empty());
  assert(library3372::z_algorithm(std::string("")).empty());
  assert(library3372::z_algorithm("").empty());

  assert(library3372::z_algorithm(std::vector<int>{}).empty());
  assert(
      library3372::z_algorithm(std::vector<int>{}, std::equal_to<>{}).empty());
  assert(library3372::z_algorithm(std::vector<bool>{}).empty());
  assert(library3372::z_algorithm(std::vector<long long>{}).empty());
  assert(library3372::z_algorithm(std::vector<LessOnly>{}).empty());
  assert(library3372::z_algorithm(std::vector<EqOnly>{}).empty());
  assert(library3372::z_algorithm(std::vector<NoOrder>{}, [](const NoOrder& a,
                                                             const NoOrder& b) {
           return a.x == b.x;
         }).empty());

  assert((library3372::z_algorithm("a") == std::vector<int>{1}));
  assert(
      (library3372::z_algorithm(std::vector<int>{42}) == std::vector<int>{1}));
  assert((library3372::z_algorithm(std::vector<bool>{true}) ==
          std::vector<int>{1}));

  assert((library3372::z_algorithm("ab") == std::vector<int>{2, 0}));
  assert((library3372::z_algorithm("aa") == std::vector<int>{2, 1}));
  assert((library3372::z_algorithm("aba") == std::vector<int>{3, 0, 1}));
  assert((library3372::z_algorithm("aaa") == std::vector<int>{3, 2, 1}));

  // Example from docs/string/z_algorithm.md
  {
    std::string s = "abacaba";
    std::vector<int> expected{7, 0, 1, 0, 3, 0, 1};
    assert(library3372::z_algorithm(s) == expected);
  }
  {
    std::string_view sv = "abracadabra";
    assert(library3372::z_algorithm(sv) == naive_z(sv));
  }
  {
    std::string s = "mississippi";
    assert(library3372::z_algorithm(s) == naive_z(s));
  }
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
      auto expected = naive_z(s);
      assert(library3372::z_algorithm(s) == expected);
      assert(library3372::z_algorithm(v) == expected);
      assert(library3372::z_algorithm(vb) == expected);
    }
  }

  // Ternary strings up to length 6
  for (int n = 1; n <= 6; ++n) {
    int total = 1;
    for (int i = 0; i < n; ++i) total *= 3;
    for (int code = 0; code < total; ++code) {
      std::string s(n, 'a');
      int cur = code;
      for (int i = 0; i < n; ++i) {
        s[i] = (char)('a' + (cur % 3));
        cur /= 3;
      }
      assert(library3372::z_algorithm(s) == naive_z(s));
    }
  }
}

void test_special_patterns() {
  for (int n : {1, 2, 10, 50, 200}) {
    std::string all_eq(n, 'x');
    std::vector<int> expected_eq(n);
    for (int i = 0; i < n; ++i) {
      expected_eq[i] = n - i;
    }
    assert(library3372::z_algorithm(all_eq) == expected_eq);

    std::vector<int> inc(n);
    for (int i = 0; i < n; ++i) {
      inc[i] = i;
    }
    std::vector<int> expected_inc(n, 0);
    expected_inc[0] = n;
    assert(library3372::z_algorithm(inc) == expected_inc);
  }

  // Fibonacci word
  {
    std::string a = "a", b = "b";
    while ((int)b.size() < 400) {
      std::string c = b + a;
      a = std::move(b);
      b = std::move(c);
    }
    assert(library3372::z_algorithm(b) == naive_z(b));
  }

  // Thue-Morse sequence
  {
    int n = 400;
    std::string tm(n, 'a');
    for (int i = 0; i < n; ++i) {
      tm[i] = (std::popcount((unsigned int)i) & 1) != 0 ? 'b' : 'a';
    }
    assert(library3372::z_algorithm(tm) == naive_z(tm));
  }

  // Periodic and broken-periodic sequences
  for (int period : {2, 7, 17}) {
    std::string s;
    for (int rep = 0; rep < 20; ++rep) {
      for (int k = 0; k < period; ++k) {
        s.push_back((char)('a' + (k % 3)));
      }
    }
    assert(library3372::z_algorithm(s) == naive_z(s));

    s[(int)s.size() / 2] = 'z';
    assert(library3372::z_algorithm(s) == naive_z(s));
  }

  // Z-box boundary cases (overlapping and extending boxes)
  {
    std::string s = "aaabaabaaabaaacaaabaaab";
    assert(library3372::z_algorithm(s) == naive_z(s));
  }
}

void test_types() {
  std::mt19937_64 rng(0x9e3779b97f4a7c15ULL);

  // Signed and unsigned bytes
  {
    std::string raw;
    for (int rep = 0; rep < 2; ++rep) {
      for (int i = 0; i < 256; ++i) {
        raw.push_back((char)(unsigned char)i);
      }
    }
    auto expected = naive_z(raw);
    assert(library3372::z_algorithm(raw) == expected);

    std::vector<char> vc(raw.begin(), raw.end());
    assert(library3372::z_algorithm(vc) == expected);

    std::vector<signed char> vsc(raw.begin(), raw.end());
    assert(library3372::z_algorithm(vsc) == expected);

    std::vector<unsigned char> vuc(raw.begin(), raw.end());
    assert(library3372::z_algorithm(vuc) == expected);
  }

  // Integer types
  {
    std::vector<short> vs(200);
    for (short& x : vs) {
      x = (short)(rng() % 3);
    }
    vs[0] = std::numeric_limits<short>::min();
    vs[1] = std::numeric_limits<short>::max();
    assert(library3372::z_algorithm(vs) == naive_z(vs));

    std::vector<long long> vll(200);
    for (long long& x : vll) {
      x = (long long)(rng() % 3);
    }
    vll[0] = std::numeric_limits<long long>::min();
    vll[1] = std::numeric_limits<long long>::max();
    assert(library3372::z_algorithm(vll) == naive_z(vll));

    std::vector<unsigned long long> vull(200);
    for (unsigned long long& x : vull) {
      x = rng() % 3;
    }
    vull[0] = 0;
    vull[1] = std::numeric_limits<unsigned long long>::max();
    assert(library3372::z_algorithm(vull) == naive_z(vull));

    std::vector<__int128> vi128(150);
    for (__int128& x : vi128) {
      x = (__int128)(rng() % 3) - 1;
    }
    assert(library3372::z_algorithm(vi128) == naive_z(vi128));

    std::vector<unsigned __int128> vu128(150);
    for (unsigned __int128& x : vu128) {
      x = (unsigned __int128)(rng() % 3);
    }
    vu128[10] = ((unsigned __int128)1 << 100);
    assert(library3372::z_algorithm(vu128) == naive_z(vu128));
  }

  // Non-integer types
  {
    std::vector<double> vd(150);
    for (double& x : vd) {
      x = (double)(rng() % 3) * 0.25 - 0.25;
    }
    vd[0] = -0.0;
    vd[5] = 0.0;
    assert(library3372::z_algorithm(vd) == naive_z(vd));

    std::vector<std::string> vstr(120);
    for (auto& x : vstr) {
      x = std::string(1 + (rng() % 2), (char)('a' + (rng() % 2)));
    }
    assert(library3372::z_algorithm(vstr) == naive_z(vstr));

    std::vector<LessOnly> vlo(150);
    for (auto& x : vlo) {
      x = LessOnly{(int)(rng() % 2), (int)(rng() % 2)};
    }
    assert(library3372::z_algorithm(vlo) == naive_z(vlo));

    std::vector<EqOnly> veo(150);
    for (auto& x : veo) {
      x = EqOnly{(int)(rng() % 3)};
    }
    assert(library3372::z_algorithm(veo) == naive_z(veo));
  }
}

void test_custom_eq() {
  std::mt19937_64 rng(0x517cc1b727220a95ULL);

  for (int n : {0, 1, 2, 10, 32, 33, 64, 150}) {
    std::vector<int> v(n);
    for (int& x : v) {
      x = (int)(rng() % 50) - 25;
    }

    assert(library3372::z_algorithm(v, std::equal_to<>{}) ==
           naive_z_eq(v, std::equal_to<>{}));
    assert(library3372::z_algorithm(v, std::equal_to<int>{}) ==
           naive_z_eq(v, std::equal_to<int>{}));
    assert(library3372::z_algorithm(v, eq_int_mod5) ==
           naive_z_eq(v, eq_int_mod5));

    auto all_eq = [](int, int) { return true; };
    assert(library3372::z_algorithm(v, all_eq) == naive_z_eq(v, all_eq));

    int call_count = 0;
    auto counting_eq = [&](int a, int b) {
      ++call_count;
      return (a & 1) == (b & 1);
    };
    assert(library3372::z_algorithm(v, counting_eq) ==
           naive_z_eq(v, [](int a, int b) { return (a & 1) == (b & 1); }));
    assert(call_count <= 2 * n);
  }

  // std::vector<bool> with custom equality predicate
  for (int n : {0, 1, 2, 10, 50, 120}) {
    std::vector<bool> vb(n);
    for (int i = 0; i < n; ++i) {
      vb[i] = ((rng() & 1) != 0);
    }
    auto eq_bool = [](bool a, bool b) { return a == b; };
    assert(library3372::z_algorithm(vb, eq_bool) == naive_z_eq(vb, eq_bool));
  }

  // Type without operator< or operator== via custom equality predicate
  for (int n : {0, 1, 2, 20, 120}) {
    std::vector<NoOrder> vn(n);
    for (auto& e : vn) {
      e = NoOrder{(int)(rng() % 3), (int)(rng() % 3)};
    }
    auto eq_x_only = [](const NoOrder& a, const NoOrder& b) {
      return a.x == b.x;
    };
    auto eq_both = [](const NoOrder& a, const NoOrder& b) {
      return a.x == b.x && a.y == b.y;
    };
    assert(library3372::z_algorithm(vn, eq_x_only) ==
           naive_z_eq(vn, eq_x_only));
    assert(library3372::z_algorithm(vn, eq_both) == naive_z_eq(vn, eq_both));
  }
}

void test_random_medium() {
  std::mt19937_64 rng(0x243f6a8885a308d3ULL);
  for (int n : {50, 100, 300}) {
    for (int sigma : {2, 3, 4, 26, 200, 300}) {
      for (int trial = 0; trial < 3; ++trial) {
        std::string s(n, 'a');
        std::vector<int> v(n);
        for (int i = 0; i < n; ++i) {
          int c = (int)(rng() % (unsigned int)sigma);
          s[i] = (char)(unsigned char)c;
          v[i] = c;
        }
        auto expected = naive_z(v);
        assert(library3372::z_algorithm(v) == expected);
        if (sigma <= 256) {
          assert(library3372::z_algorithm(s) == expected);
        }
      }
    }
  }
}

void test_large() {
  int n = 200000;
  {
    std::string s(n, 'a');
    auto z = library3372::z_algorithm(s);
    assert((int)z.size() == n);
    for (int i = 0; i < n; ++i) {
      assert(z[i] == n - i);
    }
  }
  {
    std::string s(n, 'a');
    for (int i = 0; i < n; ++i) {
      s[i] = (char)('a' + (i % 7));
    }
    auto z = library3372::z_algorithm(s);
    assert((int)z.size() == n);
    for (int i = 0; i < n; ++i) {
      assert(z[i] == (i % 7 == 0 ? n - i : 0));
    }
  }
}

}  // namespace

int main() {
  test_empty_and_tiny();
  test_exhaustive_small();
  test_special_patterns();
  test_types();
  test_custom_eq();
  test_random_medium();
  test_large();
  return 0;
}
