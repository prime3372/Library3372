// Repository: Library3372
// File: tests/data_structure/fenwick_tree_test.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/tests/data_structure/fenwick_tree_test.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include "library3372/data_structure/fenwick_tree.hpp"

#include <algorithm>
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

using library3372::DynamicModint;
using library3372::FenwickTree;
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
concept HasBinarySearch = requires(const FenwickTree<T>& fw, const T& x) {
  fw.max_right(0, x);
  fw.min_left(0, x);
};

static_assert(HasBinarySearch<int>);
static_assert(HasBinarySearch<char>);
static_assert(HasBinarySearch<long long>);
static_assert(HasBinarySearch<__int128>);
static_assert(!HasBinarySearch<double>);
static_assert(!HasBinarySearch<StaticModint<998244353>>);
static_assert(!HasBinarySearch<std::pair<int, int>>);
static_assert(!HasBinarySearch<std::tuple<int>>);
static_assert(!HasBinarySearch<std::array<int, 2>>);

template <typename T>
concept CanInstantiateFw = requires { typename FenwickTree<T>; };

static_assert(CanInstantiateFw<int>);
static_assert(CanInstantiateFw<char>);
static_assert(CanInstantiateFw<double>);
static_assert(CanInstantiateFw<__float128>);
static_assert(CanInstantiateFw<StaticModint<998244353>>);
static_assert(CanInstantiateFw<DynamicModint<0>>);
static_assert(CanInstantiateFw<std::pair<int, long long>>);
static_assert(
    CanInstantiateFw<std::tuple<int, double, StaticModint<998244353>>>);
static_assert(CanInstantiateFw<std::array<long long, 3>>);
static_assert(CanInstantiateFw<std::pair<std::array<signed char, 2>,
                                         std::tuple<int, DynamicModint<0>>>>);
static_assert(CanInstantiateFw<std::tuple<>>);
static_assert(CanInstantiateFw<std::array<int, 0>>);
static_assert(!CanInstantiateFw<bool>);
static_assert(!CanInstantiateFw<const int>);
static_assert(!CanInstantiateFw<volatile int>);
static_assert(!CanInstantiateFw<int&>);
static_assert(!CanInstantiateFw<CustomGroup>);
static_assert(!CanInstantiateFw<std::pair<int, bool>>);
static_assert(!CanInstantiateFw<std::tuple<int, CustomGroup>>);
static_assert(!CanInstantiateFw<std::array<bool, 2>>);
static_assert(!CanInstantiateFw<std::array<const int, 2>>);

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

template <typename T> class NaiveFenwickTree {
 public:
  NaiveFenwickTree() = default;

  explicit NaiveFenwickTree(int n) : a_(n, T{}) {}

  explicit NaiveFenwickTree(const std::vector<T>& a) : a_(a) {}

  void add(int p, const T& x) { a_[p] = wrap_add(a_[p], x); }

  void set(int p, const T& x) { a_[p] = x; }

  T get(int p) const { return a_[p]; }

  T sum(int r) const { return sum(0, r); }

  T sum(int l, int r) const {
    T res{};
    for (int i = l; i < r; ++i) {
      res = wrap_add(res, a_[i]);
    }
    return res;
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
void assert_all_match(const FenwickTree<T>& fw,
                      const NaiveFenwickTree<T>& naive) {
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

void test_empty_and_single() {
  FenwickTree<long long> fw_default;
  assert(fw_default.size() == 0);
  assert(fw_default.sum(0, 0) == 0);
  assert(fw_default.max_right(0, 0) == 0);
  assert(fw_default.min_left(0, 0) == 0);

  FenwickTree<long long> fw0(0);
  assert(fw0.size() == 0);
  assert(fw0.sum(0, 0) == 0);
  assert(fw0.max_right(0, 0) == 0);
  assert(fw0.min_left(0, 0) == 0);

  std::vector<long long> empty_vec;
  FenwickTree<long long> fw_vec0(empty_vec);
  assert(fw_vec0.size() == 0);
  assert(fw_vec0.sum(0, 0) == 0);

  FenwickTree<long long> fw1(1);
  assert(fw1.size() == 1);
  assert(fw1.sum(0, 0) == 0);
  assert(fw1.sum(0, 1) == 0);
  fw1.add(0, 5);
  assert(fw1.sum(0, 1) == 5);
  assert(fw1.max_right(0, 0) == 0);
  assert(fw1.max_right(0, 4) == 0);
  assert(fw1.max_right(0, 5) == 1);
  assert(fw1.min_left(1, 0) == 1);
  assert(fw1.min_left(1, 4) == 1);
  assert(fw1.min_left(1, 5) == 0);
  fw1.set(0, -3);
  assert(fw1.sum(0, 1) == -3);
}

void test_constructors_and_ctad_integers() {
  std::vector<int> vi = {1, 2, 3, 4, 5};
  FenwickTree fw_ctad(vi);
  static_assert(std::same_as<decltype(fw_ctad), FenwickTree<int>>);
  NaiveFenwickTree<int> naive_vi(vi);
  assert_all_match(fw_ctad, naive_vi);

  std::vector<long long> vll = {10, 20, 30, 40};
  FenwickTree<long long> fw_init({10, 20, 30, 40});
  NaiveFenwickTree<long long> naive_vll(vll);
  assert_all_match(fw_init, naive_vll);
}

void test_signed_wrap_safety_32_64() {
  std::vector<int> init = {1500000000, 500000000, -2000000000, 2000000000};
  FenwickTree<int> fw(init);
  NaiveFenwickTree<int> naive(init);
  assert_all_match(fw, naive);

  fw.set(2, 2000000000);
  naive.set(2, 2000000000);
  fw.set(0, -1500000000);
  naive.set(0, -1500000000);
  assert_all_match(fw, naive);

  fw.set(1, -500000000);
  naive.set(1, -500000000);
  fw.set(2, 0);
  naive.set(2, 0);
  fw.set(3, 1000000000);
  naive.set(3, 1000000000);
  assert_all_match(fw, naive);

  std::vector<long long> a = {LLONG_MAX, LLONG_MAX, LLONG_MIN, 1,        2,
                              3,         4,         5,         LLONG_MAX};
  FenwickTree<long long> fw64(a);
  NaiveFenwickTree<long long> naive64(a);
  assert_all_match(fw64, naive64);
  fw64.add(0, LLONG_MAX);
  naive64.add(0, LLONG_MAX);
  fw64.set(8, LLONG_MIN);
  naive64.set(8, LLONG_MIN);
  assert_all_match(fw64, naive64);
}

void test_signed_wrap_safety_other_widths() {
  {
    std::vector<signed char> a = {100, 100, -100, -100, 80, 80};
    FenwickTree<signed char> fw8(a);
    NaiveFenwickTree<signed char> naive8(a);
    assert_all_match(fw8, naive8);
    fw8.add(0, (signed char)100);
    naive8.add(0, (signed char)100);
    assert_all_match(fw8, naive8);
  }
  {
    std::vector<short> a = {30000, 30000, -30000, -30000};
    FenwickTree<short> fw16(a);
    NaiveFenwickTree<short> naive16(a);
    assert_all_match(fw16, naive16);
    fw16.set(3, (short)30000);
    naive16.set(3, (short)30000);
    assert_all_match(fw16, naive16);
  }
  {
    __int128 half = (__int128)1 << 126;
    std::vector<__int128> a = {half, half, half, -half};
    FenwickTree<__int128> fw128(a);
    NaiveFenwickTree<__int128> naive128(a);
    assert_all_match(fw128, naive128);
    fw128.add(1, half);
    naive128.add(1, half);
    assert_all_match(fw128, naive128);
  }
}

void test_binary_search_edges() {
  {
    std::vector<long long> b = {-100, -50, 0, 3, 0, 5, 0, 2, 0};
    FenwickTree<long long> fwb(b);
    NaiveFenwickTree<long long> nb(b);
    for (int l = 2; l <= (int)b.size(); ++l) {
      for (long long lim :
           {0LL, 1LL, 2LL, 3LL, 4LL, 8LL, 10LL, 100LL, 1000000000LL}) {
        assert(fwb.max_right(l, lim) == nb.max_right(l, lim));
      }
    }
  }
  {
    std::vector<int> b = {2000000000, 0, 1, 2, 0, 3};
    FenwickTree<int> fwb(b);
    NaiveFenwickTree<int> nb(b);
    for (int l = 1; l <= (int)b.size(); ++l) {
      for (int lim : {0, 1, 2, 3, 6, 100}) {
        assert(fwb.max_right(l, lim) == nb.max_right(l, lim));
      }
    }
  }
  {
    std::vector<long long> b = {0, 2, 0, 5, 0, 3, 0, -50, -100};
    FenwickTree<long long> fwb(b);
    NaiveFenwickTree<long long> nb(b);
    for (int r = 0; r <= 7; ++r) {
      for (long long lim :
           {0LL, 1LL, 2LL, 3LL, 5LL, 7LL, 10LL, 100LL, 1000000000LL}) {
        assert(fwb.min_left(r, lim) == nb.min_left(r, lim));
      }
    }
  }
  // l = 0 / r = n boundaries and large 64/128-bit values in binary search.
  {
    std::vector<int> z = {0, 0, 1, 0, 2};
    FenwickTree<int> fwz(z);
    NaiveFenwickTree<int> nz(z);
    for (int l = 0; l <= (int)z.size(); ++l) {
      for (int lim : {0, 1, 2, 3, 4}) {
        assert(fwz.max_right(l, lim) == nz.max_right(l, lim));
        assert(fwz.min_left(l, lim) == nz.min_left(l, lim));
      }
    }
  }
  {
    std::vector<unsigned long long> vu = {1ULL << 61, 1ULL << 61, 1ULL << 61};
    FenwickTree<unsigned long long> fwu(vu);
    NaiveFenwickTree<unsigned long long> nu(vu);
    for (unsigned long long lim :
         {(1ULL << 62) - 1ULL, 1ULL << 62, ULLONG_MAX}) {
      assert(fwu.max_right(0, lim) == nu.max_right(0, lim));
      assert(fwu.min_left(3, lim) == nu.min_left(3, lim));
    }

    __int128 big = (__int128)1 << 100;
    std::vector<__int128> v128 = {big, big, big};
    FenwickTree<__int128> fw128(v128);
    NaiveFenwickTree<__int128> n128(v128);
    assert(fw128.max_right(0, big * 2 - 1) == n128.max_right(0, big * 2 - 1));
    assert(fw128.max_right(0, big * 2) == n128.max_right(0, big * 2));
    assert(fw128.min_left(3, big * 2) == n128.min_left(3, big * 2));

    unsigned __int128 ubig = (unsigned __int128)1 << 120;
    std::vector<unsigned __int128> vu128 = {ubig, ubig, ubig};
    FenwickTree<unsigned __int128> fwu128(vu128);
    NaiveFenwickTree<unsigned __int128> nu128(vu128);
    assert(fwu128.max_right(0, ubig * 2) == nu128.max_right(0, ubig * 2));
    assert(fwu128.min_left(3, ubig * 2) == nu128.min_left(3, ubig * 2));
  }
}

template <typename T> void test_integer_type(std::mt19937_64& rng) {
  std::uniform_int_distribution<int> val_dist(-2, 2);
  for (int n : {0, 1, 2, 7, 8, 15, 16, 17, 32}) {
    std::vector<T> init(n);
    for (int i = 0; i < n; ++i) {
      init[i] = (T)val_dist(rng);
    }

    FenwickTree<T> fw(init);
    NaiveFenwickTree<T> naive(init);
    assert_all_match(fw, naive);

    if (n == 0) continue;
    std::uniform_int_distribution<int> pos_dist(0, n - 1);
    for (int step = 0; step < 30; ++step) {
      int p = pos_dist(rng);
      T x = (T)val_dist(rng);
      if (step % 2 == 0) {
        fw.add(p, x);
        naive.add(p, x);
      } else {
        fw.set(p, x);
        naive.set(p, x);
      }
    }
    assert_all_match(fw, naive);
  }
}

template <typename T> void test_float_type() {
  std::vector<T> init = {(T)1.5, (T)0.25, (T)2.0, (T)0.125, (T)4.5};
  FenwickTree<T> fw(init);
  NaiveFenwickTree<T> naive(init);
  for (int l = 0; l <= naive.size(); ++l) {
    for (int r = l; r <= naive.size(); ++r) {
      assert(std::fabs((double)(fw.sum(l, r) - naive.sum(l, r))) < 1e-6);
    }
  }
  fw.add(1, (T)0.75);
  naive.add(1, (T)0.75);
  fw.set(4, (T)1.5);
  naive.set(4, (T)1.5);
  for (int l = 0; l <= naive.size(); ++l) {
    for (int r = l; r <= naive.size(); ++r) {
      assert(std::fabs((double)(fw.sum(l, r) - naive.sum(l, r))) < 1e-6);
    }
  }
}

void test_modint_and_tuple_like(std::mt19937_64& rng) {
  {
    using Mint = StaticModint<998244353>;
    std::vector<Mint> vm = {-1, 998244353LL + 7, 1000000000000LL};
    FenwickTree<Mint> fw_mint(vm);
    NaiveFenwickTree<Mint> naive_mint(vm);
    assert_all_match(fw_mint, naive_mint);

    int n = 25;
    std::uniform_int_distribution<int> vdist(0, 998244352);
    std::vector<Mint> init(n);
    for (int i = 0; i < n; ++i) {
      init[i] = vdist(rng);
    }
    FenwickTree<Mint> fw(init);
    NaiveFenwickTree<Mint> naive(init);
    for (int step = 0; step < 50; ++step) {
      int p = (int)(rng() % (unsigned)n);
      Mint x = vdist(rng);
      if (step % 2 == 0) {
        fw.add(p, x);
        naive.add(p, x);
      } else {
        fw.set(p, x);
        naive.set(p, x);
      }
    }
    assert_all_match(fw, naive);
  }
  {
    using Mint1 = StaticModint<1>;
    FenwickTree<Mint1> fw(5);
    NaiveFenwickTree<Mint1> naive(5);
    fw.add(2, 10);
    naive.add(2, 10);
    assert_all_match(fw, naive);
  }
  {
    using DMint = DynamicModint<0>;
    DMint::set_mod(1000000007);
    std::vector<DMint> init = {1000000000, 10, 5};
    FenwickTree<DMint> fw(init);
    NaiveFenwickTree<DMint> naive(init);
    fw.add(1, 1000000000);
    naive.add(1, 1000000000);
    fw.set(2, 7);
    naive.set(2, 7);
    assert_all_match(fw, naive);
  }
  {
    using P = std::pair<long long, StaticModint<998244353>>;
    FenwickTree<P> fw0(0);
    NaiveFenwickTree<P> naive0(0);
    assert_all_match(fw0, naive0);

    std::uniform_int_distribution<long long> val_dist(-1000, 1000);
    for (int n : {1, 8, 25, 64}) {
      std::vector<P> init(n);
      for (int i = 0; i < n; ++i) {
        init[i] = P{val_dist(rng), StaticModint<998244353>(val_dist(rng))};
      }
      FenwickTree<P> fw =
          (n % 2 == 0) ? FenwickTree<P>(init) : FenwickTree<P>(n);
      NaiveFenwickTree<P> naive =
          (n % 2 == 0) ? NaiveFenwickTree<P>(init) : NaiveFenwickTree<P>(n);
      std::uniform_int_distribution<int> pos_dist(0, n - 1);
      std::uniform_int_distribution<int> bound_dist(0, n);
      for (int step = 0; step < n * 4; ++step) {
        int op = (int)(rng() % 3);
        if (op == 0) {
          int p = pos_dist(rng);
          P x{val_dist(rng), StaticModint<998244353>(val_dist(rng))};
          fw.add(p, x);
          naive.add(p, x);
        } else if (op == 1) {
          int p = pos_dist(rng);
          P x{val_dist(rng), StaticModint<998244353>(val_dist(rng))};
          fw.set(p, x);
          naive.set(p, x);
        } else {
          int l = bound_dist(rng);
          int r = bound_dist(rng);
          if (l > r) std::swap(l, r);
          assert(fw.sum(l, r) == naive.sum(l, r));
        }
      }
      assert_all_match(fw, naive);
    }
  }
  {
    using Arr = std::array<int, 3>;
    using Tup = std::tuple<signed char, Arr, double>;
    std::vector<Tup> init = {
        {(signed char)100, Arr{INT_MAX, -5, 2}, 1.5},
        {(signed char)100, Arr{INT_MAX, 10, -3}, 0.25},
        {(signed char)-50, Arr{1, 2, 3}, 2.0},
    };
    FenwickTree<Tup> fw(init);
    NaiveFenwickTree<Tup> naive(init);
    fw.add(0, Tup{(signed char)100, Arr{10, 0, -1}, 0.75});
    naive.add(0, Tup{(signed char)100, Arr{10, 0, -1}, 0.75});
    fw.set(2, Tup{(signed char)10, Arr{0, 1, 2}, 0.5});
    naive.set(2, Tup{(signed char)10, Arr{0, 1, 2}, 0.5});
    Tup s = fw.sum(0, 3);
    Tup exp = naive.sum(0, 3);
    assert(std::get<0>(s) == std::get<0>(exp));
    assert(std::get<1>(s) == std::get<1>(exp));
    assert(std::fabs(std::get<2>(s) - std::get<2>(exp)) < 1e-9);

    FenwickTree<std::tuple<>> fw_empty_tup(4);
    NaiveFenwickTree<std::tuple<>> naive_empty_tup(4);
    fw_empty_tup.add(1, std::tuple<>{});
    naive_empty_tup.add(1, std::tuple<>{});
    fw_empty_tup.set(2, std::tuple<>{});
    naive_empty_tup.set(2, std::tuple<>{});
    assert_all_match(fw_empty_tup, naive_empty_tup);

    FenwickTree<std::array<int, 0>> fw_empty_arr(4);
    NaiveFenwickTree<std::array<int, 0>> naive_empty_arr(4);
    fw_empty_arr.add(1, std::array<int, 0>{});
    naive_empty_arr.add(1, std::array<int, 0>{});
    assert_all_match(fw_empty_arr, naive_empty_arr);
  }
}

void test_random_comprehensive(std::mt19937_64& rng, int n, int ops) {
  std::uniform_int_distribution<long long> init_dist(-1000, 1000);
  std::vector<long long> init(n);
  for (int i = 0; i < n; ++i) {
    init[i] = init_dist(rng);
  }

  FenwickTree<long long> fw =
      (n % 2 == 0) ? FenwickTree<long long>(init) : FenwickTree<long long>(n);
  NaiveFenwickTree<long long> naive = (n % 2 == 0)
                                          ? NaiveFenwickTree<long long>(init)
                                          : NaiveFenwickTree<long long>(n);

  std::uniform_int_distribution<int> pos_dist(0, n - 1);
  std::uniform_int_distribution<int> bound_dist(0, n);
  std::uniform_int_distribution<int> op_dist(0, 2);

  for (int step = 0; step < ops; ++step) {
    int op = op_dist(rng);
    if (op == 0) {
      int p = pos_dist(rng);
      long long x = init_dist(rng);
      fw.add(p, x);
      naive.add(p, x);
    } else if (op == 1) {
      int p = pos_dist(rng);
      long long x = init_dist(rng);
      fw.set(p, x);
      naive.set(p, x);
    } else {
      int l = bound_dist(rng);
      int r = bound_dist(rng);
      if (l > r) std::swap(l, r);
      assert(fw.sum(l, r) == naive.sum(l, r));
    }
  }
  assert_all_match(fw, naive);
}

template <typename T>
void test_random_binary_search(std::mt19937_64& rng, int n, int ops) {
  constexpr long long max_elem = sizeof(T) == 1 ? 4 : 20;
  std::uniform_int_distribution<long long> val_dist(0, max_elem);
  std::vector<T> init(n);
  for (int i = 0; i < n; ++i) {
    init[i] = (T)val_dist(rng);
  }

  FenwickTree<T> fw(init);
  NaiveFenwickTree<T> naive(init);

  std::uniform_int_distribution<int> pos_dist(0, n - 1);
  std::uniform_int_distribution<int> bound_dist(0, n);
  std::uniform_int_distribution<int> op_dist(0, 3);

  for (int step = 0; step < ops; ++step) {
    int op = op_dist(rng);
    if (op == 0) {
      int p = pos_dist(rng);
      T x = (T)val_dist(rng);
      if constexpr (sizeof(T) == 1) {
        if ((long long)naive.sum(0, n) + (long long)x >
            (long long)std::numeric_limits<T>::max()) {
          continue;
        }
      }
      fw.add(p, x);
      naive.add(p, x);
    } else if (op == 1) {
      int p = pos_dist(rng);
      T x = (T)val_dist(rng);
      if constexpr (sizeof(T) == 1) {
        long long total =
            (long long)naive.sum(0, n) - (long long)naive.sum(p, p + 1);
        if (total + (long long)x > (long long)std::numeric_limits<T>::max()) {
          continue;
        }
      }
      fw.set(p, x);
      naive.set(p, x);
    } else if (op == 2) {
      int l = bound_dist(rng);
      T rem = naive.sum(l, n);
      long long max_lim = (long long)rem + 10;
      if constexpr (sizeof(T) == 1) {
        max_lim = std::min(max_lim, (long long)std::numeric_limits<T>::max());
      }
      std::uniform_int_distribution<long long> lim_dist(0, max_lim);
      T lim = (T)lim_dist(rng);
      assert(fw.max_right(l, lim) == naive.max_right(l, lim));
    } else {
      int r = bound_dist(rng);
      T pref = naive.sum(r);
      long long max_lim = (long long)pref + 10;
      if constexpr (sizeof(T) == 1) {
        max_lim = std::min(max_lim, (long long)std::numeric_limits<T>::max());
      }
      std::uniform_int_distribution<long long> lim_dist(0, max_lim);
      T lim = (T)lim_dist(rng);
      assert(fw.min_left(r, lim) == naive.min_left(r, lim));
    }
  }
}

void test_invalid_inputs() {
#ifndef NDEBUG
  using library3372::internal::expect_abort;
  expect_abort([] { (void)FenwickTree<long long>(-1); });
  expect_abort([] {
    FenwickTree<long long> fw(3);
    fw.add(-1, 1);
  });
  expect_abort([] {
    FenwickTree<long long> fw(3);
    (void)fw.sum(2, 1);
  });
  expect_abort([] {
    FenwickTree<long long> fw(3);
    (void)fw.max_right(0, -1);
  });
  expect_abort([] {
    FenwickTree<long long> fw(3);
    (void)fw.min_left(3, -1);
  });
#ifdef LIBRARY3372_DEBUG
  expect_abort([] {
    FenwickTree<long long> fw({5, -2, 3, 4});
    (void)fw.max_right(0, 4);
  });
  expect_abort([] {
    FenwickTree<long long> fw({5, -8, 10, 1});
    (void)fw.max_right(0, 10);
  });
  expect_abort([] {
    FenwickTree<long long> fw({1, 2, -5, 10});
    (void)fw.max_right(1, 2);
  });
  expect_abort([] {
    FenwickTree<long long> fw({5, -2, 3, 4});
    (void)fw.min_left(4, 8);
  });
  expect_abort([] {
    FenwickTree<long long> fw({5, -8, 10, 1});
    (void)fw.min_left(4, 10);
  });
  expect_abort([] {
    FenwickTree<signed char> fw({(signed char)100, (signed char)50});
    (void)fw.max_right(0, (signed char)50);
  });
  expect_abort([] {
    FenwickTree<unsigned char> fw({(unsigned char)200, (unsigned char)100});
    (void)fw.max_right(0, (unsigned char)100);
  });
  expect_abort([] {
    FenwickTree<long long> fw({LLONG_MAX, 1});
    (void)fw.max_right(0, 10);
  });
  expect_abort([] {
    FenwickTree<signed char> fw({(signed char)100, (signed char)50});
    (void)fw.min_left(2, (signed char)50);
  });
  expect_abort([] {
    FenwickTree<unsigned char> fw({(unsigned char)200, (unsigned char)100});
    (void)fw.min_left(2, (unsigned char)100);
  });
  expect_abort([] {
    FenwickTree<long long> fw({LLONG_MAX, 1});
    (void)fw.min_left(2, 10);
  });
#endif
#endif
}

}  // namespace

int main() {
  test_invalid_inputs();
  std::mt19937_64 rng(0x517cc1b727220a95ULL);

  test_empty_and_single();
  test_constructors_and_ctad_integers();
  test_signed_wrap_safety_32_64();
  test_signed_wrap_safety_other_widths();
  test_binary_search_edges();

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

  test_float_type<float>();
  test_float_type<double>();
  test_float_type<long double>();
  test_float_type<__float128>();

  test_modint_and_tuple_like(rng);

  for (int n :
       {1, 2, 3, 4, 7, 8, 15, 16, 17, 32, 64, 127, 128, 511, 512, 513}) {
    int trials = (n <= 128) ? 3 : 1;
    for (int trial = 0; trial < trials; ++trial) {
      if (n <= 128) test_random_comprehensive(rng, n, n * 3);
      test_random_binary_search<int>(rng, n, std::min(n * 3, 400));
      test_random_binary_search<unsigned int>(rng, n, std::min(n * 3, 400));
      test_random_binary_search<long long>(rng, n, std::min(n * 3, 400));
      test_random_binary_search<unsigned long long>(rng, n,
                                                    std::min(n * 3, 400));
    }
  }

  for (int n : {1, 2, 3, 4, 7, 8, 15, 16, 17, 32, 64, 127, 128}) {
    for (int trial = 0; trial < 3; ++trial) {
      test_random_binary_search<char>(rng, std::min(n, 5), 20);
      test_random_binary_search<signed char>(rng, std::min(n, 5), 20);
      test_random_binary_search<unsigned char>(rng, std::min(n, 10), 25);
      test_random_binary_search<short>(rng, n, std::min(n * 3, 200));
      test_random_binary_search<unsigned short>(rng, n, std::min(n * 3, 200));
      test_random_binary_search<long>(rng, n, std::min(n * 3, 200));
      test_random_binary_search<unsigned long>(rng, n, std::min(n * 3, 200));
      test_random_binary_search<__int128>(rng, n, std::min(n * 3, 200));
      test_random_binary_search<unsigned __int128>(rng, n,
                                                   std::min(n * 3, 200));
    }
  }

  return 0;
}
