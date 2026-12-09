// Repository: Library3372
// File: tests/data_structure/dual_fenwick_tree_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/data_structure/dual_fenwick_tree_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/data_structure/dual_fenwick_tree.hpp"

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

using library3372::DualFenwickTree;
using library3372::DynamicModint;
using library3372::StaticModint;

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

  friend bool operator==(const CustomGroup&, const CustomGroup&) = default;
};

template <typename T>
concept CanInstantiate = requires { typename DualFenwickTree<T>; };

static_assert(CanInstantiate<int>);
static_assert(CanInstantiate<char>);
static_assert(CanInstantiate<double>);
static_assert(CanInstantiate<__float128>);
static_assert(CanInstantiate<StaticModint<998244353>>);
static_assert(CanInstantiate<DynamicModint<2>>);
static_assert(CanInstantiate<std::pair<int, long long>>);
static_assert(CanInstantiate<std::tuple<int, double, StaticModint<998244353>>>);
static_assert(CanInstantiate<std::array<long long, 3>>);
static_assert(CanInstantiate<std::pair<std::array<signed char, 2>,
                                       std::tuple<int, DynamicModint<2>>>>);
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

template <typename T> T wrap_add(const T& a, const T& b) {
  if constexpr (std::same_as<T, __int128>) {
    return (T)((unsigned __int128)a + (unsigned __int128)b);
  } else if constexpr (std::signed_integral<T>) {
    using U = std::make_unsigned_t<T>;
    return (T)(U)((U)a + (U)b);
  } else if constexpr (requires { typename std::tuple_size<T>::type; }) {
    T res = a;
    [&]<auto... Is>(std::index_sequence<Is...>) {
      ((std::get<Is>(res) = wrap_add(std::get<Is>(a), std::get<Is>(b))), ...);
    }(std::make_index_sequence<std::tuple_size_v<T>>{});
    return res;
  } else {
    T res = a;
    res += b;
    return res;
  }
}

template <typename T> class NaiveDualFenwickTree {
 public:
  NaiveDualFenwickTree() = default;

  explicit NaiveDualFenwickTree(int n) : a_(n, T{}) {}

  explicit NaiveDualFenwickTree(const std::vector<T>& a) : a_(a) {}

  void add(int p, const T& x) { a_[p] = wrap_add(a_[p], x); }

  void add(int l, int r, const T& x) {
    for (int i = l; i < r; ++i) {
      a_[i] = wrap_add(a_[i], x);
    }
  }

  void set(int p, const T& x) { a_[p] = x; }

  T get(int p) const { return a_[p]; }

  int size() const { return (int)a_.size(); }

 private:
  std::vector<T> a_;
};

template <typename T>
void verify_state(const DualFenwickTree<T>& fw,
                  const NaiveDualFenwickTree<T>& naive) {
  int n = naive.size();
  assert(fw.size() == n);
  for (int i = 0; i < n; ++i) {
    assert(fw.get(i) == naive.get(i));
  }
}

template <typename T> void test_integer_type(std::mt19937_64& rng) {
  {
    DualFenwickTree<T> empty_default;
    assert(empty_default.size() == 0);
    empty_default.add(0, 0, (T)5);

    DualFenwickTree<T> empty_n(0);
    assert(empty_n.size() == 0);
  }

  for (int n : {0, 1, 2, 3, 4, 7, 8, 9, 15, 16, 17, 32, 33}) {
    std::vector<T> a(n);
    for (int i = 0; i < n; ++i) {
      a[i] = (T)rng();
    }
    DualFenwickTree<T> fw(a);
    NaiveDualFenwickTree<T> naive(a);
    verify_state(fw, naive);

    DualFenwickTree<T> fw_n(n);
    NaiveDualFenwickTree<T> naive_n(n);
    verify_state(fw_n, naive_n);

    for (int step = 0; step < 25 && n > 0; ++step) {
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
      if (step % 5 == 0 || step + 1 == 25) verify_state(fw, naive);
    }
  }
}

void test_exhaustive_ranges() {
  for (int n = 1; n <= 17; ++n) {
    DualFenwickTree<long long> fw(n);
    NaiveDualFenwickTree<long long> naive(n);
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

template <typename T> void test_float_type() {
  std::vector<T> a = {(T)1.5, (T)0.25, (T)2.0, (T)0.125, (T)4.5};
  DualFenwickTree<T> fw(a);
  NaiveDualFenwickTree<T> naive(a);
  fw.add(1, 4, (T)1.25);
  naive.add(1, 4, (T)1.25);
  for (int i = 0; i < naive.size(); ++i) {
    assert(std::fabs((double)(fw.get(i) - naive.get(i))) < 1e-6);
  }
  fw.set(2, (T)-0.5);
  naive.set(2, (T)-0.5);
  for (int i = 0; i < naive.size(); ++i) {
    assert(std::fabs((double)(fw.get(i) - naive.get(i))) < 1e-6);
  }
}

void test_modint_and_tuple_like(std::mt19937_64& rng) {
  using Mint = StaticModint<998244353>;
  {
    int n = 25;
    std::vector<Mint> a(n);
    for (int i = 0; i < n; ++i) {
      a[i] = Mint(rng());
    }
    DualFenwickTree<Mint> fw(a);
    NaiveDualFenwickTree<Mint> naive(a);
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

  using DMint = DynamicModint<2>;
  DMint::set_mod(1000000007);
  {
    int n = 20;
    std::vector<DMint> a(n);
    for (int i = 0; i < n; ++i) {
      a[i] = DMint(rng());
    }
    DualFenwickTree<DMint> fw(a);
    NaiveDualFenwickTree<DMint> naive(a);
    fw.add(3, 18, DMint(987654321));
    naive.add(3, 18, DMint(987654321));
    fw.set(10, DMint(7));
    naive.set(10, DMint(7));
    verify_state(fw, naive);
  }

  {
    using P = std::pair<long long, Mint>;
    int n = 20;
    std::vector<P> a(n);
    for (int i = 0; i < n; ++i) {
      a[i] = P{(long long)(rng() % 1000), Mint(rng())};
    }
    DualFenwickTree<P> fw(a);
    NaiveDualFenwickTree<P> naive(a);
    P d{123, Mint(456)};
    fw.add(2, 17, d);
    naive.add(2, 17, d);
    fw.set(5, P{-9, Mint(77)});
    naive.set(5, P{-9, Mint(77)});
    verify_state(fw, naive);
  }

  {
    using Arr = std::array<int, 2>;
    using Tup = std::tuple<signed char, Arr, DMint>;
    std::vector<Tup> a = {
        {(signed char)100, Arr{INT_MAX, -3}, DMint(10)},
        {(signed char)50, Arr{1, 2}, DMint(20)},
        {(signed char)-10, Arr{5, 6}, DMint(30)},
        {(signed char)0, Arr{0, 0}, DMint(0)},
    };
    DualFenwickTree<Tup> fw(a);
    NaiveDualFenwickTree<Tup> naive(a);
    Tup delta{(signed char)100, Arr{INT_MAX, 4}, DMint(1000000000)};
    fw.add(0, 3, delta);
    naive.add(0, 3, delta);
    Tup rep{(signed char)-5, Arr{7, 8}, DMint(42)};
    fw.set(1, rep);
    naive.set(1, rep);
    verify_state(fw, naive);

    DualFenwickTree<std::tuple<>> fw_empty_tup(3);
    NaiveDualFenwickTree<std::tuple<>> naive_empty_tup(3);
    fw_empty_tup.add(0, 2, std::tuple<>{});
    naive_empty_tup.add(0, 2, std::tuple<>{});
    verify_state(fw_empty_tup, naive_empty_tup);

    DualFenwickTree<std::array<int, 0>> fw_empty_arr(3);
    NaiveDualFenwickTree<std::array<int, 0>> naive_empty_arr(3);
    fw_empty_arr.add(0, 2, std::array<int, 0>{});
    naive_empty_arr.add(0, 2, std::array<int, 0>{});
    verify_state(fw_empty_arr, naive_empty_arr);
  }
}

void test_random_large(std::mt19937_64& rng) {
  for (int n : {100, 511, 512, 513}) {
    std::vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
      a[i] = (long long)(rng() % 2000001ULL) - 1000000LL;
    }
    DualFenwickTree<long long> fw(a);
    NaiveDualFenwickTree<long long> naive(a);
    std::uniform_int_distribution<int> pos_dist(0, n - 1);
    std::uniform_int_distribution<int> bound_dist(0, n);
    for (int q = 0; q < 300; ++q) {
      int kind = (int)(rng() % 4);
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
      } else {
        int p = pos_dist(rng);
        assert(fw.get(p) == naive.get(p));
      }
    }
  }
}

void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] { DualFenwickTree<int> fw(-1); });
  expect_abort([] { DualFenwickTree<int> fw(1 << 30); });
  expect_abort([] {
    DualFenwickTree<int> fw;
    (void)fw.get(0);
  });
  expect_abort([] {
    DualFenwickTree<int> fw(3);
    fw.add(-1, 1);
  });
  expect_abort([] {
    DualFenwickTree<int> fw(3);
    fw.add(3, 1);
  });
  expect_abort([] {
    DualFenwickTree<int> fw(3);
    fw.add(-1, 1, 1);
  });
  expect_abort([] {
    DualFenwickTree<int> fw(3);
    fw.add(2, 1, 1);
  });
  expect_abort([] {
    DualFenwickTree<int> fw(3);
    fw.add(0, 4, 1);
  });
  expect_abort([] {
    DualFenwickTree<int> fw(3);
    fw.set(-1, 1);
  });
  expect_abort([] {
    DualFenwickTree<int> fw(3);
    fw.set(3, 1);
  });
  expect_abort([] {
    DualFenwickTree<int> fw(3);
    (void)fw.get(-1);
  });
  expect_abort([] {
    DualFenwickTree<int> fw(3);
    (void)fw.get(3);
  });
#endif
}

}  // namespace

int main() {
  test_invalid_inputs();
  std::mt19937_64 rng(0x9e3779b97f4a7c15ULL);

  test_integer_type<signed char>(rng);
  test_integer_type<unsigned char>(rng);
  test_integer_type<char>(rng);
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
  test_float_type<float>();
  test_float_type<double>();
  test_float_type<long double>();
  test_float_type<__float128>();
  test_modint_and_tuple_like(rng);
  test_random_large(rng);

  return 0;
}
