// Repository: Library3372
// File: tests/data_structure/range_add_range_sum_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/data_structure/range_add_range_sum_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/data_structure/range_add_range_sum.hpp"

#include <array>
#include <cassert>
#include <climits>
#include <cmath>
#include <concepts>
#include <limits>
#include <random>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include "library3372/internal/test/death_test.hpp"
#include "library3372/math/dynamic_modint.hpp"
#include "library3372/math/static_modint.hpp"

namespace {

using library3372::DynamicModInt;
using library3372::RangeAddRangeSum;
using library3372::StaticModInt;

struct CustomGroup {
  long long x = 0;
  long long y = 0;

  CustomGroup& operator+=(const CustomGroup& rhs) {
    x += rhs.x;
    y += rhs.y;
    return *this;
  }

  CustomGroup& operator-=(const CustomGroup& rhs) {
    x -= rhs.x;
    y -= rhs.y;
    return *this;
  }

  CustomGroup& operator*=(int k) {
    x *= k;
    y *= k;
    return *this;
  }

  friend bool operator==(const CustomGroup&, const CustomGroup&) = default;
};

template <typename T>
concept CanInstantiate = requires { typename RangeAddRangeSum<T>; };

static_assert(CanInstantiate<int>);
static_assert(CanInstantiate<char>);
static_assert(CanInstantiate<long long>);
static_assert(CanInstantiate<float>);
static_assert(CanInstantiate<double>);
static_assert(CanInstantiate<__float128>);
static_assert(CanInstantiate<StaticModInt<998244353>>);
static_assert(CanInstantiate<DynamicModInt<1>>);
static_assert(CanInstantiate<std::pair<int, long long>>);
static_assert(CanInstantiate<std::tuple<int, double, StaticModInt<998244353>>>);
static_assert(CanInstantiate<std::array<long long, 3>>);
static_assert(CanInstantiate<std::pair<std::array<signed char, 2>,
                                       std::tuple<int, DynamicModInt<1>>>>);
static_assert(CanInstantiate<std::tuple<>>);
static_assert(CanInstantiate<std::array<int, 0>>);
static_assert(!CanInstantiate<bool>);
static_assert(!CanInstantiate<const int>);
static_assert(!CanInstantiate<volatile int>);
static_assert(!CanInstantiate<int&>);
static_assert(!CanInstantiate<CustomGroup>);
static_assert(!CanInstantiate<std::pair<int, bool>>);
static_assert(!CanInstantiate<std::tuple<int, CustomGroup>>);
static_assert(!CanInstantiate<std::array<bool, 2>>);
static_assert(!CanInstantiate<std::array<const int, 2>>);

template <typename T>
concept HasBinarySearch = requires(const RangeAddRangeSum<T>& fw, const T& x) {
  fw.max_right(0, x);
  fw.min_left(0, x);
};

static_assert(HasBinarySearch<int>);
static_assert(HasBinarySearch<char>);
static_assert(HasBinarySearch<long long>);
static_assert(HasBinarySearch<__int128>);
static_assert(!HasBinarySearch<double>);
static_assert(!HasBinarySearch<StaticModInt<998244353>>);
static_assert(!HasBinarySearch<std::pair<int, int>>);
static_assert(!HasBinarySearch<std::tuple<int>>);
static_assert(!HasBinarySearch<std::array<int, 2>>);

template <typename T> T wrap_add(const T& a, const T& b) {
  if constexpr (std::same_as<T, __int128>) {
    return (T)((unsigned __int128)a + (unsigned __int128)b);
  } else if constexpr (std::signed_integral<T>) {
    using U = std::make_unsigned_t<T>;
    return (T)(U)((U)a + (U)b);
  } else if constexpr (requires { typename std::tuple_size<T>::type; }) {
    T res = a;
    [&]<std::size_t... Is>(std::index_sequence<Is...>) {
      ((std::get<Is>(res) = wrap_add(std::get<Is>(a), std::get<Is>(b))), ...);
    }(std::make_index_sequence<std::tuple_size_v<T>>{});
    return res;
  } else {
    T res = a;
    res += b;
    return res;
  }
}

template <typename T> class NaiveRangeAddRangeSum {
 public:
  NaiveRangeAddRangeSum() = default;

  explicit NaiveRangeAddRangeSum(int n) : a_(n, T{}) {}

  explicit NaiveRangeAddRangeSum(const std::vector<T>& a) : a_(a) {}

  void add(int p, const T& x) { a_[p] = wrap_add(a_[p], x); }

  void add(int l, int r, const T& x) {
    for (int i = l; i < r; ++i) {
      a_[i] = wrap_add(a_[i], x);
    }
  }

  void set(int p, const T& x) { a_[p] = x; }

  T get(int p) const { return a_[p]; }

  T sum(int r) const { return sum(0, r); }

  T sum(int l, int r) const {
    T acc{};
    for (int i = l; i < r; ++i) {
      acc = wrap_add(acc, a_[i]);
    }
    return acc;
  }

  int max_right(int l, const T& x) const {
    T s{};
    int r = l;
    while (r < (int)a_.size()) {
      T next_s = wrap_add(s, a_[r]);
      if (!(next_s <= x)) break;
      s = next_s;
      ++r;
    }
    return r;
  }

  int min_left(int r, const T& x) const {
    T s{};
    int l = r;
    while (l > 0) {
      T next_s = wrap_add(s, a_[l - 1]);
      if (!(next_s <= x)) break;
      s = next_s;
      --l;
    }
    return l;
  }

  int size() const { return (int)a_.size(); }

 private:
  std::vector<T> a_;
};

template <typename T>
void verify_state(const RangeAddRangeSum<T>& fw,
                  const NaiveRangeAddRangeSum<T>& naive) {
  int n = naive.size();
  assert(fw.size() == n);
  for (int i = 0; i < n; ++i) {
    assert(fw.get(i) == naive.get(i));
  }
  for (int l = 0; l <= n; ++l) {
    for (int r = l; r <= n; ++r) {
      assert(fw.sum(l, r) == naive.sum(l, r));
    }
  }
}

template <typename T> void test_integer_type(std::mt19937_64& rng) {
  {
    RangeAddRangeSum<T> empty_default;
    assert(empty_default.size() == 0);
    assert(empty_default.sum(0, 0) == T{});
    empty_default.add(0, 0, (T)5);

    RangeAddRangeSum<T> empty_n(0);
    assert(empty_n.size() == 0);
    assert(empty_n.sum(0, 0) == T{});
  }

  for (int n : {0, 1, 2, 3, 4, 7, 8, 9, 15, 16, 17, 32, 33}) {
    std::vector<T> a(n);
    for (int i = 0; i < n; ++i) {
      a[i] = (T)rng();
    }
    RangeAddRangeSum<T> fw(a);
    NaiveRangeAddRangeSum<T> naive(a);
    verify_state(fw, naive);

    RangeAddRangeSum<T> fw_n(n);
    NaiveRangeAddRangeSum<T> naive_n(n);
    verify_state(fw_n, naive_n);

    for (int step = 0; step < 20 && n > 0; ++step) {
      int kind = (int)(rng() % 3);
      if (kind == 0) {
        int l = (int)(rng() % (unsigned int)(n + 1));
        int r = (int)(rng() % (unsigned int)(n + 1));
        if (l > r) std::swap(l, r);
        T x = (T)rng();
        fw.add(l, r, x);
        naive.add(l, r, x);
      } else if (kind == 1) {
        int p = (int)(rng() % (unsigned int)n);
        T x = (T)rng();
        fw.add(p, x);
        naive.add(p, x);
      } else {
        int p = (int)(rng() % (unsigned int)n);
        T x = (T)rng();
        fw.set(p, x);
        naive.set(p, x);
      }
      if (step % 5 == 0 || step + 1 == 20) verify_state(fw, naive);
    }
  }
}

void test_exhaustive_ranges() {
  for (int n = 1; n <= 17; ++n) {
    RangeAddRangeSum<long long> fw(n);
    NaiveRangeAddRangeSum<long long> naive(n);
    long long v = 1;
    for (int l = 0; l <= n; ++l) {
      for (int r = l; r <= n; ++r) {
        fw.add(l, r, v);
        naive.add(l, r, v);
        ++v;
      }
    }
    verify_state(fw, naive);
  }
}

void test_wraparound_ub_free() {
  int n = 10;
  RangeAddRangeSum<int> fw(n);
  NaiveRangeAddRangeSum<int> naive(n);
  int big = std::numeric_limits<int>::max() - 3;
  fw.add(0, 10, big);
  naive.add(0, 10, big);
  fw.add(2, 7, big);
  naive.add(2, 7, big);
  verify_state(fw, naive);
}

void test_modint_and_tuple_like(std::mt19937_64& rng) {
  using Mint = StaticModInt<998244353>;
  {
    int n = 25;
    std::vector<Mint> a(n);
    for (int i = 0; i < n; ++i) {
      a[i] = Mint(rng());
    }
    RangeAddRangeSum<Mint> fw(a);
    NaiveRangeAddRangeSum<Mint> naive(a);
    verify_state(fw, naive);
    for (int step = 0; step < 30; ++step) {
      int l = (int)(rng() % (unsigned int)(n + 1));
      int r = (int)(rng() % (unsigned int)(n + 1));
      if (l > r) std::swap(l, r);
      Mint x(rng());
      fw.add(l, r, x);
      naive.add(l, r, x);
    }
    verify_state(fw, naive);
  }

  using DMint = DynamicModInt<1>;
  DMint::set_mod(1000000007);
  {
    int n = 20;
    std::vector<DMint> a(n);
    for (int i = 0; i < n; ++i) {
      a[i] = DMint(rng());
    }
    RangeAddRangeSum<DMint> fw(a);
    NaiveRangeAddRangeSum<DMint> naive(a);
    fw.add(3, 15, DMint(123456789));
    naive.add(3, 15, DMint(123456789));
    fw.set(5, DMint(42));
    naive.set(5, DMint(42));
    verify_state(fw, naive);
  }
  {
    using P = std::pair<long long, Mint>;
    int n = 15;
    std::vector<P> a(n);
    for (int i = 0; i < n; ++i) {
      a[i] = P{i + 1, Mint(-(i + 2))};
    }
    RangeAddRangeSum<P> fw(a);
    NaiveRangeAddRangeSum<P> naive(a);
    fw.add(2, 11, P{3, Mint(-5)});
    naive.add(2, 11, P{3, Mint(-5)});
    fw.set(4, P{100, Mint(200)});
    naive.set(4, P{100, Mint(200)});
    verify_state(fw, naive);
  }
  {
    using Arr = std::array<int, 2>;
    using Tup = std::tuple<signed char, Arr, double>;
    std::vector<Tup> a = {
        {(signed char)100, Arr{INT_MAX, 3}, 1.5},
        {(signed char)100, Arr{INT_MAX, -2}, 0.25},
        {(signed char)-30, Arr{5, 7}, 2.0},
        {(signed char)10, Arr{1, 2}, 0.5},
    };
    RangeAddRangeSum<Tup> fw(a);
    NaiveRangeAddRangeSum<Tup> naive(a);
    fw.add(0, 3, Tup{(signed char)80, Arr{10, -4}, 1.25});
    naive.add(0, 3, Tup{(signed char)80, Arr{10, -4}, 1.25});
    fw.set(2, Tup{(signed char)20, Arr{0, 1}, -0.5});
    naive.set(2, Tup{(signed char)20, Arr{0, 1}, -0.5});
    Tup s = fw.sum(0, 4);
    Tup exp = naive.sum(0, 4);
    assert(std::get<0>(s) == std::get<0>(exp));
    assert(std::get<1>(s) == std::get<1>(exp));
    assert(std::fabs(std::get<2>(s) - std::get<2>(exp)) < 1e-9);

    RangeAddRangeSum<std::tuple<>> fw_empty_tup(4);
    NaiveRangeAddRangeSum<std::tuple<>> naive_empty_tup(4);
    fw_empty_tup.add(1, 3, std::tuple<>{});
    naive_empty_tup.add(1, 3, std::tuple<>{});
    verify_state(fw_empty_tup, naive_empty_tup);

    RangeAddRangeSum<std::array<int, 0>> fw_empty_arr(4);
    NaiveRangeAddRangeSum<std::array<int, 0>> naive_empty_arr(4);
    fw_empty_arr.add(1, 3, std::array<int, 0>{});
    naive_empty_arr.add(1, 3, std::array<int, 0>{});
    verify_state(fw_empty_arr, naive_empty_arr);
  }
}

template <typename T> void test_float_type() {
  std::vector<T> a = {(T)1.5, (T)0.25, (T)2.0, (T)0.125, (T)4.5};
  RangeAddRangeSum<T> fw(a);
  NaiveRangeAddRangeSum<T> naive(a);
  fw.add(1, 4, (T)1.25);
  naive.add(1, 4, (T)1.25);
  for (int i = 0; i < naive.size(); ++i) {
    assert(std::fabs((double)(fw.get(i) - naive.get(i))) < 1e-6);
  }
  assert(std::fabs((double)(fw.sum(0, 5) - naive.sum(0, 5))) < 1e-6);
  fw.set(2, (T)-0.5);
  naive.set(2, (T)-0.5);
  assert(std::fabs((double)(fw.sum(1, 4) - naive.sum(1, 4))) < 1e-6);
}

void test_random_large(std::mt19937_64& rng) {
  for (int n : {100, 511, 512, 513}) {
    std::vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
      a[i] = (long long)(rng() % 2000001ULL) - 1000000LL;
    }
    RangeAddRangeSum<long long> fw(a);
    NaiveRangeAddRangeSum<long long> naive(a);
    std::uniform_int_distribution<int> pos_dist(0, n - 1);
    std::uniform_int_distribution<int> bound_dist(0, n);
    for (int q = 0; q < 300; ++q) {
      int kind = (int)(rng() % 5);
      if (kind < 2) {
        int l = bound_dist(rng);
        int r = bound_dist(rng);
        if (l > r) std::swap(l, r);
        long long x = (long long)(rng() % 2000001ULL) - 1000000LL;
        fw.add(l, r, x);
        naive.add(l, r, x);
      } else if (kind == 2) {
        int p = pos_dist(rng);
        long long x = (long long)(rng() % 2000001ULL) - 1000000LL;
        fw.set(p, x);
        naive.set(p, x);
      } else if (kind == 3) {
        int p = pos_dist(rng);
        assert(fw.get(p) == naive.get(p));
      } else {
        int l = bound_dist(rng);
        int r = bound_dist(rng);
        if (l > r) std::swap(l, r);
        assert(fw.sum(l, r) == naive.sum(l, r));
      }
    }
  }
}

void test_binary_search_edges() {
  {
    RangeAddRangeSum<long long> fw0;
    assert(fw0.max_right(0, 0) == 0);
    assert(fw0.min_left(0, 0) == 0);
  }
  {
    std::vector<long long> b = {-100, -50, 0, 3, 0, 5, 0, 2, 0};
    RangeAddRangeSum<long long> fw(b);
    NaiveRangeAddRangeSum<long long> naive(b);
    for (int l = 2; l <= (int)b.size(); ++l) {
      for (long long lim :
           {0LL, 1LL, 2LL, 3LL, 4LL, 8LL, 10LL, 100LL, 1000000000LL}) {
        assert(fw.max_right(l, lim) == naive.max_right(l, lim));
      }
    }
  }
  {
    std::vector<long long> b = {0, 2, 0, 5, 0, 3, 0, -50, -100};
    RangeAddRangeSum<long long> fw(b);
    NaiveRangeAddRangeSum<long long> naive(b);
    for (int r = 0; r <= 7; ++r) {
      for (long long lim :
           {0LL, 1LL, 2LL, 3LL, 5LL, 7LL, 10LL, 100LL, 1000000000LL}) {
        assert(fw.min_left(r, lim) == naive.min_left(r, lim));
      }
    }
  }
  {
    std::vector<signed char> vsc = {-100, -100, 0, 10, 20, 30};
    RangeAddRangeSum<signed char> fw(vsc);
    NaiveRangeAddRangeSum<signed char> naive(vsc);
    for (signed char lim :
         {(signed char)29, (signed char)30, (signed char)60}) {
      assert(fw.max_right(2, lim) == naive.max_right(2, lim));
    }
  }
  {
    std::vector<unsigned long long> vu = {1ULL << 61, 1ULL << 61, 1ULL << 61};
    RangeAddRangeSum<unsigned long long> fwu(vu);
    NaiveRangeAddRangeSum<unsigned long long> nu(vu);
    for (unsigned long long lim :
         {(1ULL << 62) - 1ULL, 1ULL << 62,
          std::numeric_limits<unsigned long long>::max()}) {
      assert(fwu.max_right(0, lim) == nu.max_right(0, lim));
      assert(fwu.min_left(3, lim) == nu.min_left(3, lim));
    }

    __int128 big = (__int128)1 << 100;
    std::vector<__int128> v128 = {big, big, big};
    RangeAddRangeSum<__int128> fw128(v128);
    NaiveRangeAddRangeSum<__int128> n128(v128);
    assert(fw128.max_right(0, big * 2) == n128.max_right(0, big * 2));
    assert(fw128.min_left(3, big * 2) == n128.min_left(3, big * 2));

    unsigned __int128 ubig = (unsigned __int128)1 << 120;
    std::vector<unsigned __int128> vu128 = {ubig, ubig, ubig};
    RangeAddRangeSum<unsigned __int128> fwu128(vu128);
    NaiveRangeAddRangeSum<unsigned __int128> nu128(vu128);
    assert(fwu128.max_right(0, ubig * 2) == nu128.max_right(0, ubig * 2));
    assert(fwu128.min_left(3, ubig * 2) == nu128.min_left(3, ubig * 2));
  }
}

template <typename T>
void test_random_binary_search(std::mt19937_64& rng, int n, int ops) {
  std::uniform_int_distribution<long long> val_dist(0, 10);
  std::vector<T> init(n);
  for (int i = 0; i < n; ++i) {
    init[i] = (T)val_dist(rng);
  }

  RangeAddRangeSum<T> fw(init);
  std::vector<T> a = init;
  std::uniform_int_distribution<int> pos_dist(0, n - 1);
  std::uniform_int_distribution<int> bound_dist(0, n);

  for (int step = 0; step < ops; ++step) {
    int kind = (int)(rng() % 4);
    if (kind == 0) {
      int l = bound_dist(rng);
      int r = bound_dist(rng);
      if (l > r) std::swap(l, r);
      T x = (T)val_dist(rng);
      fw.add(l, r, x);
      for (int i = l; i < r; ++i) {
        a[i] += x;
      }
    } else if (kind == 1) {
      int p = pos_dist(rng);
      T x = (T)val_dist(rng);
      fw.set(p, x);
      a[p] = x;
    } else if (kind == 2) {
      int l = bound_dist(rng);
      long long rem = 0;
      for (int i = l; i < n; ++i) {
        rem += (long long)a[i];
      }
      long long max_lim = rem + 10;
      if constexpr (std::same_as<T, signed char> || std::same_as<T, char>) {
        if (rem + 10 > 127) continue;
      } else if constexpr (std::same_as<T, unsigned char>) {
        if (rem + 10 > 255) continue;
      }
      std::uniform_int_distribution<long long> lim_dist(0, max_lim);
      T lim = (T)lim_dist(rng);
      int exp_r = l;
      long long acc = 0;
      while (exp_r < n && acc + (long long)a[exp_r] <= (long long)lim) {
        acc += (long long)a[exp_r++];
      }
      assert(fw.max_right(l, lim) == exp_r);
    } else {
      int r = bound_dist(rng);
      long long pref = 0;
      for (int i = 0; i < r; ++i) {
        pref += (long long)a[i];
      }
      if constexpr (std::same_as<T, signed char> || std::same_as<T, char>) {
        if (pref + 10 > 127) continue;
      } else if constexpr (std::same_as<T, unsigned char>) {
        if (pref + 10 > 255) continue;
      }
      std::uniform_int_distribution<long long> lim_dist(0, pref + 10);
      T lim = (T)lim_dist(rng);
      int exp_l = r;
      long long acc = 0;
      while (exp_l > 0 && acc + (long long)a[exp_l - 1] <= (long long)lim) {
        acc += (long long)a[--exp_l];
      }
      assert(fw.min_left(r, lim) == exp_l);
    }
  }
}

void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] { (void)RangeAddRangeSum<long long>(-1); });
  expect_abort([] {
    RangeAddRangeSum<long long> fw(3);
    fw.add(2, 1, 5);
  });
  expect_abort([] {
    RangeAddRangeSum<long long> fw(3);
    (void)fw.sum(2, 1);
  });
  expect_abort([] {
    RangeAddRangeSum<long long> fw(3);
    (void)fw.max_right(0, -1);
  });
  expect_abort([] {
    RangeAddRangeSum<long long> fw(3);
    (void)fw.min_left(3, -1);
  });
#ifdef LIBRARY3372_DEBUG
  expect_abort([] {
    RangeAddRangeSum<long long> fw({5, 0, 3, 4});
    fw.add(1, 2, -2);
    (void)fw.max_right(0, 4);
  });
  expect_abort([] {
    RangeAddRangeSum<long long> fw({5, 0, 10, 1});
    fw.add(1, 2, -8);
    (void)fw.max_right(0, 10);
  });
  expect_abort([] {
    RangeAddRangeSum<long long> fw({1, 2, 0, 10});
    fw.add(2, 3, -5);
    (void)fw.max_right(1, 2);
  });
  expect_abort([] {
    RangeAddRangeSum<long long> fw({5, 0, 3, 4});
    fw.add(1, 2, -2);
    (void)fw.min_left(4, 8);
  });
  expect_abort([] {
    RangeAddRangeSum<long long> fw({5, 0, 10, 1});
    fw.add(1, 2, -8);
    (void)fw.min_left(4, 10);
  });
  expect_abort([] {
    RangeAddRangeSum<signed char> fw({(signed char)100, (signed char)50});
    (void)fw.max_right(0, (signed char)50);
  });
  expect_abort([] {
    RangeAddRangeSum<unsigned char> fw(
        {(unsigned char)200, (unsigned char)100});
    (void)fw.max_right(0, (unsigned char)100);
  });
  expect_abort([] {
    RangeAddRangeSum<long long> fw({LLONG_MAX, 1});
    (void)fw.max_right(0, 10);
  });
  expect_abort([] {
    RangeAddRangeSum<signed char> fw({(signed char)100, (signed char)50});
    (void)fw.min_left(2, (signed char)50);
  });
  expect_abort([] {
    RangeAddRangeSum<unsigned char> fw(
        {(unsigned char)200, (unsigned char)100});
    (void)fw.min_left(2, (unsigned char)100);
  });
  expect_abort([] {
    RangeAddRangeSum<long long> fw({LLONG_MAX, 1});
    (void)fw.min_left(2, 10);
  });
#endif
#endif
}

}  // namespace

int main() {
  test_invalid_inputs();
  std::mt19937_64 rng(0x9e3779b97f4a7c15ULL);

  test_integer_type<char>(rng);
  test_integer_type<signed char>(rng);
  test_integer_type<unsigned char>(rng);
  test_integer_type<short>(rng);
  test_integer_type<unsigned short>(rng);
  test_integer_type<int>(rng);
  test_integer_type<unsigned int>(rng);
  test_integer_type<long>(rng);
  test_integer_type<unsigned long>(rng);
  test_integer_type<long long>(rng);
  test_integer_type<unsigned long long>(rng);
  test_integer_type<__int128>(rng);
  test_integer_type<unsigned __int128>(rng);
  test_exhaustive_ranges();
  test_wraparound_ub_free();
  test_binary_search_edges();
  test_float_type<float>();
  test_float_type<double>();
  test_float_type<long double>();
  test_float_type<__float128>();
  test_modint_and_tuple_like(rng);
  test_random_large(rng);

  for (int n : {1, 2, 3, 7, 8, 9, 15, 16, 17, 32, 64, 128, 257}) {
    test_random_binary_search<int>(rng, n, std::min(n * 3, 300));
    test_random_binary_search<unsigned int>(rng, n, std::min(n * 3, 300));
    test_random_binary_search<long>(rng, n, std::min(n * 3, 300));
    test_random_binary_search<unsigned long>(rng, n, std::min(n * 3, 300));
    test_random_binary_search<long long>(rng, n, std::min(n * 3, 300));
    test_random_binary_search<unsigned long long>(rng, n, std::min(n * 3, 300));
    if (n <= 10) test_random_binary_search<char>(rng, n, 20);
    if (n <= 10) test_random_binary_search<signed char>(rng, n, 20);
    if (n <= 16) test_random_binary_search<unsigned char>(rng, n, 25);
    if (n <= 64) test_random_binary_search<short>(rng, n, 120);
    if (n <= 64) test_random_binary_search<unsigned short>(rng, n, 120);
    if (n <= 64) test_random_binary_search<__int128>(rng, n, 120);
    if (n <= 64) test_random_binary_search<unsigned __int128>(rng, n, 120);
  }

  return 0;
}
