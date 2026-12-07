// Repository: Library3372
// File: tests/data_structure/weighted_union_find_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/data_structure/weighted_union_find_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/data_structure/weighted_union_find.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <optional>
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
using library3372::StaticModInt;
using library3372::WeightedUnionFind;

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
concept CanInstantiateWuf = requires { typename WeightedUnionFind<T>; };

static_assert(CanInstantiateWuf<int>);
static_assert(CanInstantiateWuf<char>);
static_assert(CanInstantiateWuf<__int128>);
static_assert(CanInstantiateWuf<StaticModInt<998244353>>);
static_assert(CanInstantiateWuf<DynamicModInt<0>>);
static_assert(CanInstantiateWuf<std::pair<int, long long>>);
static_assert(CanInstantiateWuf<std::tuple<int, StaticModInt<998244353>>>);
static_assert(CanInstantiateWuf<std::array<long long, 3>>);
static_assert(CanInstantiateWuf<std::pair<std::array<signed char, 2>,
                                          std::tuple<int, DynamicModInt<0>>>>);
static_assert(CanInstantiateWuf<std::tuple<>>);
static_assert(CanInstantiateWuf<std::array<int, 0>>);
static_assert(!CanInstantiateWuf<bool>);
static_assert(!CanInstantiateWuf<float>);
static_assert(!CanInstantiateWuf<double>);
static_assert(!CanInstantiateWuf<long double>);
static_assert(!CanInstantiateWuf<__float128>);
static_assert(!CanInstantiateWuf<const int>);
static_assert(!CanInstantiateWuf<volatile int>);
static_assert(!CanInstantiateWuf<int&>);
static_assert(!CanInstantiateWuf<CustomGroup>);
static_assert(!CanInstantiateWuf<std::pair<int, bool>>);
static_assert(!CanInstantiateWuf<std::pair<int, double>>);
static_assert(!CanInstantiateWuf<std::tuple<float>>);
static_assert(!CanInstantiateWuf<std::array<double, 2>>);
static_assert(!CanInstantiateWuf<std::tuple<int, CustomGroup>>);
static_assert(!CanInstantiateWuf<std::array<bool, 2>>);
static_assert(!CanInstantiateWuf<std::array<const int, 2>>);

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

template <typename T> T wrap_sub(const T& a, const T& b) {
  if constexpr (std::same_as<T, __int128>) {
    return (T)((unsigned __int128)a - (unsigned __int128)b);
  } else if constexpr (std::signed_integral<T>) {
    using U = std::make_unsigned_t<T>;
    return (T)(U)((U)a - (U)b);
  } else if constexpr (requires { typename std::tuple_size<T>::type; }) {
    T res = a;
    [&]<std::size_t... Is>(std::index_sequence<Is...>) {
      ((std::get<Is>(res) = wrap_sub(std::get<Is>(a), std::get<Is>(b))), ...);
    }(std::make_index_sequence<std::tuple_size_v<T>>{});
    return res;
  } else {
    T res = a;
    res -= b;
    return res;
  }
}

template <typename T> class NaiveWeightedUnionFind {
 public:
  using UniteResult = typename WeightedUnionFind<T>::UniteResult;

  NaiveWeightedUnionFind() = default;

  explicit NaiveWeightedUnionFind(int n)
      : root_(n), pot_(n, T{}), comp_size_(n, 1), count_groups_(n) {
    for (int i = 0; i < n; ++i) {
      root_[i] = i;
    }
  }

  int find(int x) const { return root_[x]; }

  UniteResult unite(int x, int y, const T& w) {
    int rx = root_[x];
    int ry = root_[y];
    if (rx == ry) {
      T cur = wrap_sub(pot_[y], pot_[x]);
      return {cur == w, std::nullopt};
    }
    T delta = wrap_sub(wrap_add(pot_[x], w), pot_[y]);
    if (comp_size_[rx] < comp_size_[ry]) {
      std::swap(rx, ry);
      delta = wrap_sub(T{}, delta);
    }
    for (int i = 0; i < (int)root_.size(); ++i) {
      if (root_[i] == ry) {
        root_[i] = rx;
        pot_[i] = wrap_add(pot_[i], delta);
      }
    }
    comp_size_[rx] += comp_size_[ry];
    comp_size_[ry] = 0;
    --count_groups_;
    return {true, std::pair<int, int>{rx, ry}};
  }

  bool same(int x, int y) const { return root_[x] == root_[y]; }

  T diff(int x, int y) const { return wrap_sub(pot_[y], pot_[x]); }

  int size(int x) const { return comp_size_[root_[x]]; }

  int count_groups() const { return count_groups_; }

  std::vector<std::vector<int>> groups() const {
    int n = (int)root_.size();
    std::vector<int> group_id(n, -1);
    std::vector<std::vector<int>> result(count_groups_);
    int next_id = 0;
    for (int i = 0; i < n; ++i) {
      int r = root_[i];
      if (group_id[r] == -1) group_id[r] = next_id++;
      result[group_id[r]].push_back(i);
    }
    return result;
  }

 private:
  std::vector<int> root_;
  std::vector<T> pot_;
  std::vector<int> comp_size_;
  int count_groups_;
};

template <typename T>
void assert_unite_result_eq(
    const typename WeightedUnionFind<T>::UniteResult& lhs,
    const typename WeightedUnionFind<T>::UniteResult& rhs) {
  assert(lhs.consistent == rhs.consistent);
  assert(lhs.merged == rhs.merged);
}

template <typename T>
void assert_all_queries_match(WeightedUnionFind<T>& uf,
                              const NaiveWeightedUnionFind<T>& naive, int n) {
  assert(uf.count_groups() == naive.count_groups());
  assert(uf.groups() == naive.groups());
  for (int i = 0; i < n; ++i) {
    assert(uf.find(i) == naive.find(i));
    assert(uf.size(i) == naive.size(i));
    for (int j = 0; j < n; ++j) {
      bool s = naive.same(i, j);
      assert(uf.same(i, j) == s);
      if (s) assert(uf.diff(i, j) == naive.diff(i, j));
    }
  }
}

void test_empty_and_single() {
  WeightedUnionFind<long long> uf_default;
  assert(uf_default.count_groups() == 0);
  assert(uf_default.groups().empty());

  WeightedUnionFind<long long> uf0(0);
  assert(uf0.count_groups() == 0);
  assert(uf0.groups().empty());

  WeightedUnionFind<long long> uf1(1);
  assert(uf1.count_groups() == 1);
  assert(uf1.find(0) == 0);
  assert(uf1.same(0, 0));
  assert(uf1.diff(0, 0) == 0);
  assert(uf1.size(0) == 1);
  auto r_ok = uf1.unite(0, 0, 0);
  assert(r_ok.consistent);
  assert(!r_ok.merged.has_value());
  auto r_ng = uf1.unite(0, 0, 1);
  assert(!r_ng.consistent);
  assert(!r_ng.merged.has_value());
  assert(uf1.count_groups() == 1);
  assert((uf1.groups() == std::vector<std::vector<int>>{{0}}));
}

void test_signed_wrap_safety() {
  {
    WeightedUnionFind<int> uf(4);
    NaiveWeightedUnionFind<int> naive(4);
    assert_unite_result_eq<int>(uf.unite(0, 1, 1500000000),
                                naive.unite(0, 1, 1500000000));
    assert_unite_result_eq<int>(uf.unite(1, 2, 1500000000),
                                naive.unite(1, 2, 1500000000));
    int exp02 = naive.diff(0, 2);
    assert_all_queries_match(uf, naive, 4);
    assert_unite_result_eq<int>(uf.unite(0, 2, exp02),
                                naive.unite(0, 2, exp02));
    assert_unite_result_eq<int>(uf.unite(0, 2, exp02 + 1),
                                naive.unite(0, 2, exp02 + 1));
    assert_unite_result_eq<int>(uf.unite(2, 3, -2000000000),
                                naive.unite(2, 3, -2000000000));
    assert_all_queries_match(uf, naive, 4);
  }
  {
    WeightedUnionFind<long long> uf(4);
    NaiveWeightedUnionFind<long long> naive(4);
    assert_unite_result_eq<long long>(uf.unite(0, 1, LLONG_MAX),
                                      naive.unite(0, 1, LLONG_MAX));
    assert_unite_result_eq<long long>(uf.unite(1, 2, LLONG_MAX),
                                      naive.unite(1, 2, LLONG_MAX));
    assert_all_queries_match(uf, naive, 4);
    assert_unite_result_eq<long long>(uf.unite(2, 3, LLONG_MIN),
                                      naive.unite(2, 3, LLONG_MIN));
    long long exp03 = naive.diff(0, 3);
    assert_unite_result_eq<long long>(uf.unite(0, 3, exp03),
                                      naive.unite(0, 3, exp03));
    assert_unite_result_eq<long long>(
        uf.unite(0, 3, (long long)((unsigned long long)exp03 + 1ULL)),
        naive.unite(0, 3, (long long)((unsigned long long)exp03 + 1ULL)));
    assert_all_queries_match(uf, naive, 4);
  }
  {
    WeightedUnionFind<signed char> uf8(3);
    NaiveWeightedUnionFind<signed char> naive8(3);
    assert_unite_result_eq<signed char>(uf8.unite(0, 1, (signed char)100),
                                        naive8.unite(0, 1, (signed char)100));
    assert_unite_result_eq<signed char>(uf8.unite(1, 2, (signed char)100),
                                        naive8.unite(1, 2, (signed char)100));
    signed char exp02 = naive8.diff(0, 2);
    assert_unite_result_eq<signed char>(uf8.unite(0, 2, exp02),
                                        naive8.unite(0, 2, exp02));
    assert_unite_result_eq<signed char>(uf8.unite(0, 2, (signed char)0),
                                        naive8.unite(0, 2, (signed char)0));
    assert_all_queries_match(uf8, naive8, 3);
  }
  {
    WeightedUnionFind<short> uf16(3);
    NaiveWeightedUnionFind<short> naive16(3);
    assert_unite_result_eq<short>(uf16.unite(0, 1, (short)30000),
                                  naive16.unite(0, 1, (short)30000));
    assert_unite_result_eq<short>(uf16.unite(1, 2, (short)30000),
                                  naive16.unite(1, 2, (short)30000));
    assert_all_queries_match(uf16, naive16, 3);
  }
  {
    __int128 half = (__int128)1 << 126;
    WeightedUnionFind<__int128> uf128(3);
    NaiveWeightedUnionFind<__int128> naive128(3);
    assert_unite_result_eq<__int128>(uf128.unite(0, 1, half),
                                     naive128.unite(0, 1, half));
    assert_unite_result_eq<__int128>(uf128.unite(1, 2, half),
                                     naive128.unite(1, 2, half));
    __int128 exp02 = naive128.diff(0, 2);
    assert_unite_result_eq<__int128>(uf128.unite(0, 2, exp02),
                                     naive128.unite(0, 2, exp02));
    assert_all_queries_match(uf128, naive128, 3);
  }
}

template <typename T>
void test_integer_type(std::mt19937_64& rng, int n, int ops) {
  WeightedUnionFind<T> uf(n);
  NaiveWeightedUnionFind<T> naive(n);
  std::uniform_int_distribution<int> vdist(0, n - 1);
  std::uniform_int_distribution<int> wdist(-5, 5);
  std::uniform_int_distribution<int> opdist(0, 11);

  for (int step = 0; step < ops; ++step) {
    int kind = opdist(rng);
    int u = vdist(rng);
    int v = vdist(rng);
    if (kind < 6) {
      T w = (T)wdist(rng);
      if (naive.same(u, v) && (rng() % 2 == 0)) w = naive.diff(u, v);
      assert_unite_result_eq<T>(uf.unite(u, v, w), naive.unite(u, v, w));
      assert(uf.count_groups() == naive.count_groups());
    } else if (kind < 8) {
      assert(uf.find(u) == naive.find(u));
    } else if (kind < 9) {
      assert(uf.same(u, v) == naive.same(u, v));
      if (naive.same(u, v)) assert(uf.diff(u, v) == naive.diff(u, v));
    } else if (kind < 10) {
      assert(uf.size(u) == naive.size(u));
    } else if (kind < 11) {
      assert(uf.groups() == naive.groups());
    } else {
      assert(uf.count_groups() == naive.count_groups());
    }
  }
  assert_all_queries_match(uf, naive, n);
}

void test_modint_and_tuple_like(std::mt19937_64& rng) {
  {
    using Mint = StaticModInt<998244353>;
    int n = 30;
    WeightedUnionFind<Mint> uf(n);
    NaiveWeightedUnionFind<Mint> naive(n);
    std::uniform_int_distribution<int> vdist(0, n - 1);
    std::uniform_int_distribution<int> wdist(0, 998244352);
    for (int step = 0; step < 120; ++step) {
      int u = vdist(rng);
      int v = vdist(rng);
      Mint w = (naive.same(u, v) && step % 3 == 0) ? naive.diff(u, v)
                                                   : Mint(wdist(rng));
      assert_unite_result_eq<Mint>(uf.unite(u, v, w), naive.unite(u, v, w));
    }
    assert_all_queries_match(uf, naive, n);
  }
  {
    using Mint1 = StaticModInt<1>;
    WeightedUnionFind<Mint1> uf(5);
    NaiveWeightedUnionFind<Mint1> naive(5);
    assert_unite_result_eq<Mint1>(uf.unite(0, 1, 10), naive.unite(0, 1, 10));
    assert_unite_result_eq<Mint1>(uf.unite(0, 1, 20), naive.unite(0, 1, 20));
    assert_all_queries_match(uf, naive, 5);
  }
  {
    using DMint = DynamicModInt<0>;
    DMint::set_mod(1000000007);
    WeightedUnionFind<DMint> uf(4);
    NaiveWeightedUnionFind<DMint> naive(4);
    assert_unite_result_eq<DMint>(uf.unite(0, 1, 1000000000),
                                  naive.unite(0, 1, 1000000000));
    assert_unite_result_eq<DMint>(uf.unite(1, 2, 10), naive.unite(1, 2, 10));
    assert_unite_result_eq<DMint>(uf.unite(0, 2, 4), naive.unite(0, 2, 4));
    assert_all_queries_match(uf, naive, 4);
  }
  {
    using P = std::pair<long long, StaticModInt<998244353>>;
    int n = 25;
    WeightedUnionFind<P> uf(n);
    std::uniform_int_distribution<int> vdist(0, n - 1);
    std::uniform_int_distribution<long long> wdist(-1000, 1000);
    WeightedUnionFind<long long> uf_x(n);
    WeightedUnionFind<StaticModInt<998244353>> uf_y(n);
    for (int step = 0; step < 100; ++step) {
      int u = vdist(rng);
      int v = vdist(rng);
      long long wx = wdist(rng);
      StaticModInt<998244353> wy(wdist(rng));
      if (uf_x.same(u, v) && step % 2 == 0) {
        wx = uf_x.diff(u, v);
        wy = uf_y.diff(u, v);
      }
      auto res = uf.unite(u, v, P{wx, wy});
      auto res_x = uf_x.unite(u, v, wx);
      auto res_y = uf_y.unite(u, v, wy);
      assert(res.consistent == (res_x.consistent && res_y.consistent));
      if (res.consistent && uf.same(u, v)) {
        assert(uf.diff(u, v) == (P{uf_x.diff(u, v), uf_y.diff(u, v)}));
      }
    }
  }
  {
    using Arr = std::array<int, 2>;
    using Tup = std::tuple<signed char, Arr, DynamicModInt<0>>;
    WeightedUnionFind<Tup> uf(4);
    NaiveWeightedUnionFind<Tup> naive(4);
    Tup w01{(signed char)100, Arr{INT_MAX, 5}, 1000000000};
    Tup w12{(signed char)100, Arr{INT_MAX, -8}, 10};
    assert_unite_result_eq<Tup>(uf.unite(0, 1, w01), naive.unite(0, 1, w01));
    assert_unite_result_eq<Tup>(uf.unite(1, 2, w12), naive.unite(1, 2, w12));
    Tup exp02 = naive.diff(0, 2);
    assert_unite_result_eq<Tup>(uf.unite(0, 2, exp02),
                                naive.unite(0, 2, exp02));
    Tup bad{(signed char)0, Arr{0, 0}, 3};
    assert_unite_result_eq<Tup>(uf.unite(0, 2, bad), naive.unite(0, 2, bad));
    assert_all_queries_match(uf, naive, 4);

    WeightedUnionFind<std::tuple<>> uf_empty_tup(3);
    NaiveWeightedUnionFind<std::tuple<>> naive_empty_tup(3);
    assert_unite_result_eq<std::tuple<>>(
        uf_empty_tup.unite(0, 1, std::tuple<>{}),
        naive_empty_tup.unite(0, 1, std::tuple<>{}));
    assert_all_queries_match(uf_empty_tup, naive_empty_tup, 3);

    WeightedUnionFind<std::array<int, 0>> uf_empty_arr(3);
    NaiveWeightedUnionFind<std::array<int, 0>> naive_empty_arr(3);
    assert_unite_result_eq<std::array<int, 0>>(
        uf_empty_arr.unite(0, 1, std::array<int, 0>{}),
        naive_empty_arr.unite(0, 1, std::array<int, 0>{}));
    assert_all_queries_match(uf_empty_arr, naive_empty_arr, 3);
  }
}

void test_special_shapes(std::mt19937_64& rng) {
  {
    constexpr int n = 200;
    WeightedUnionFind<long long> uf(n);
    NaiveWeightedUnionFind<long long> naive(n);
    std::uniform_int_distribution<long long> wdist(-1000, 1000);
    for (int i = 0; i + 1 < n; ++i) {
      long long w = wdist(rng);
      assert_unite_result_eq<long long>(uf.unite(i, i + 1, w),
                                        naive.unite(i, i + 1, w));
      assert(uf.count_groups() == naive.count_groups());
    }
    assert_all_queries_match(uf, naive, n);
  }
  {
    constexpr int n = 200;
    WeightedUnionFind<long long> uf(n);
    NaiveWeightedUnionFind<long long> naive(n);
    std::uniform_int_distribution<long long> wdist(-1000, 1000);
    for (int i = 1; i < n; ++i) {
      long long w = wdist(rng);
      assert_unite_result_eq<long long>(uf.unite(0, i, w),
                                        naive.unite(0, i, w));
      assert(uf.count_groups() == naive.count_groups());
    }
    assert_all_queries_match(uf, naive, n);
  }
  {
    // Equal-size pairwise merges forming depth log2(n) before compression.
    constexpr int n = 256;
    WeightedUnionFind<long long> uf(n);
    NaiveWeightedUnionFind<long long> naive(n);
    std::uniform_int_distribution<long long> wdist(-1000, 1000);
    for (int step = 1; step < n; step *= 2) {
      for (int i = 0; i < n; i += 2 * step) {
        long long w = wdist(rng);
        assert_unite_result_eq<long long>(uf.unite(i, i + step, w),
                                          naive.unite(i, i + step, w));
      }
    }
    assert_all_queries_match(uf, naive, n);
  }
}

void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] {
    WeightedUnionFind<long long> uf(3);
    (void)uf.diff(0, 1);
  });
  expect_abort([] {
    WeightedUnionFind<long long> uf(3);
    uf.unite(0, 1, 5);
    (void)uf.diff(0, 2);
  });
#endif
}

}  // namespace

int main() {
  test_invalid_inputs();
  std::mt19937_64 rng(0xc3a5c85c97cb3127ULL);

  test_empty_and_single();
  test_signed_wrap_safety();
  test_special_shapes(rng);

  test_integer_type<signed char>(rng, 20, 80);
  test_integer_type<unsigned char>(rng, 20, 80);
  test_integer_type<char>(rng, 20, 80);
  test_integer_type<short>(rng, 30, 120);
  test_integer_type<unsigned short>(rng, 30, 120);
  test_integer_type<int>(rng, 50, 200);
  test_integer_type<unsigned int>(rng, 50, 200);
  test_integer_type<long>(rng, 50, 200);
  test_integer_type<unsigned long>(rng, 50, 200);
  test_integer_type<long long>(rng, 50, 200);
  test_integer_type<unsigned long long>(rng, 50, 200);
  test_integer_type<__int128>(rng, 30, 120);
  test_integer_type<unsigned __int128>(rng, 30, 120);

  test_modint_and_tuple_like(rng);

  for (int n : {1, 2, 5, 15, 50, 150}) {
    for (int trial = 0; trial < 4; ++trial) {
      test_integer_type<long long>(rng, n, n * 4);
    }
  }
  return 0;
}
