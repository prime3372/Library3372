// Repository: Library3372
// File: library3372/data_structure/fenwick_tree.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/data_structure/fenwick_tree.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_DATA_STRUCTURE_FENWICK_TREE_HPP_
#define LIBRARY3372_LIBRARY3372_DATA_STRUCTURE_FENWICK_TREE_HPP_

#include <bit>
#include <cassert>
#include <limits>
#include <utility>
#include <vector>

#include "library3372/internal/algebra/abelian_group.hpp"
#include "library3372/internal/type_traits/is_integer.hpp"

#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
#define LIBRARY3372_INTERNAL_DEBUG
#endif

namespace library3372 {

// Fenwick tree (Binary Indexed Tree)
// https://en.wikipedia.org/wiki/Fenwick_tree
template <typename T>
  requires internal::AbelianGroup<T>
class FenwickTree {
 public:
  FenwickTree() = default;

  explicit FenwickTree(int n) : n_(0 <= n && n < (1 << 30) ? n : 0) {
    assert(0 <= n && n < (1 << 30));
    if (n_ > 0) data_.assign(n_ + 1, Storage{});
  }

  explicit FenwickTree(const std::vector<T>& a) : n_((int)a.size()) {
    assert(a.size() < (1ULL << 30));
    if (n_ == 0) return;
    data_.resize(n_ + 1);
    for (int i = 0; i < n_; ++i) {
      data_[i + 1] = Adapter::to_storage(a[i]);
    }
    for (int i = 1; i <= n_; ++i) {
      int j = i + (i & -i);
      if (j <= n_) Adapter::add_assign(data_[j], data_[i]);
    }
  }

  void add(int p, const T& x) {
    assert(0 <= p && p < n_);
    add_storage(p, Adapter::to_storage(x));
  }

  void set(int p, const T& x) {
    assert(0 <= p && p < n_);
    add_storage(p, Adapter::sub_val(Adapter::to_storage(x), get_storage(p)));
  }

  T get(int p) const {
    assert(0 <= p && p < n_);
    return Adapter::from_storage(get_storage(p));
  }

  T sum(int l, int r) const {
    assert(0 <= l && l <= r && r <= n_);
    Storage s{};
    while (r > l) {
      Adapter::add_assign(s, data_[r]);
      r -= r & -r;
    }
    while (l > r) {
      Adapter::sub_assign(s, data_[l]);
      l -= l & -l;
    }
    return Adapter::from_storage(s);
  }

  int max_right(int l, const T& x) const
    requires internal::is_integer_v<T>
  {
    assert(0 <= l && l <= n_);
    assert(T{} <= x);
    if (l == n_) return n_;
    Storage base = (l > 0) ? prefix_sum(l) : Storage{};
    Storage s{};
#ifdef LIBRARY3372_INTERNAL_DEBUG
    T cur{};
#endif
    int r = 0;
    for (int d = 1 << (std::bit_width((unsigned int)n_) - 1); d > 0; d >>= 1) {
      if (r + d <= n_) {
        Storage next_s = Adapter::add_val(s, data_[r + d]);
        if (r + d <= l) {
          r += d;
          s = std::move(next_s);
        } else {
          T cand = Adapter::from_storage(Adapter::sub_val(next_s, base));
#ifdef LIBRARY3372_INTERNAL_DEBUG
          if (r >= l) {
            T seg = Adapter::from_storage(data_[r + d]);
            assert(T{} <= seg);
            if (d >= 2) {
              T left_half = Adapter::from_storage(data_[r + (d >> 1)]);
              assert(T{} <= left_half && left_half <= seg);
            }
            assert(seg <= (T)(std::numeric_limits<T>::max() - cur));
          } else {
            assert(cur <= cand);
            if (d >= 2 && r + (d >> 1) >= l) {
              T right_half = Adapter::from_storage(
                  Adapter::sub_val(data_[r + d], data_[r + (d >> 1)]));
              assert(T{} <= right_half && right_half <= cand);
            }
          }
#endif
          if (cand <= x) {
            r += d;
            s = std::move(next_s);
#ifdef LIBRARY3372_INTERNAL_DEBUG
            cur = cand;
#endif
          }
        }
      }
    }
#ifdef LIBRARY3372_INTERNAL_DEBUG
    if (r < n_) {
      T last_elem = get(r);
      assert(T{} <= last_elem);
      assert(last_elem <= (T)(std::numeric_limits<T>::max() - cur));
      assert(x < (T)(cur + last_elem));
    }
    T rem = sum(r, n_);
    assert(T{} <= rem);
    assert(rem <= (T)(std::numeric_limits<T>::max() - cur));
#endif
    return r;
  }

  int min_left(int r, const T& x) const
    requires internal::is_integer_v<T>
  {
    assert(0 <= r && r <= n_);
    assert(T{} <= x);
    if (r == 0) return 0;
#ifdef LIBRARY3372_INTERNAL_DEBUG
    T total{};
    for (int i = r; i > 0; i -= i & -i) {
      int len = i & -i;
      T seg = Adapter::from_storage(data_[i]);
      assert(T{} <= seg);
      if (len >= 2) {
        T left_half = Adapter::from_storage(data_[i - (len >> 1)]);
        assert(T{} <= left_half && left_half <= seg);
      }
      assert(seg <= (T)(std::numeric_limits<T>::max() - total));
      total = (T)(total + seg);
    }
#endif
    Storage s_r = prefix_sum(r);
    if (Adapter::from_storage(s_r) <= x) return 0;
    Storage s{};
#ifdef LIBRARY3372_INTERNAL_DEBUG
    T cur{};
#endif
    int l = 0;
    for (int d = 1 << (std::bit_width((unsigned int)r) - 1); d > 0; d >>= 1) {
      if (l + d < r) {
#ifdef LIBRARY3372_INTERNAL_DEBUG
        T seg = Adapter::from_storage(data_[l + d]);
        assert(T{} <= seg);
        if (d >= 2) {
          T left_half = Adapter::from_storage(data_[l + (d >> 1)]);
          assert(T{} <= left_half && left_half <= seg);
        }
        assert(seg <= (T)(total - cur));
#endif
        Storage next_s = Adapter::add_val(s, data_[l + d]);
        if (!(Adapter::from_storage(Adapter::sub_val(s_r, next_s)) <= x)) {
          l += d;
          s = std::move(next_s);
#ifdef LIBRARY3372_INTERNAL_DEBUG
          cur = (T)(cur + seg);
#endif
        }
      }
    }
#ifdef LIBRARY3372_INTERNAL_DEBUG
    int ans = l + 1;
    T tail = sum(ans, r);
    assert(T{} <= tail && tail <= x);
    assert(tail <= total);
    T elem = get(ans - 1);
    assert(T{} <= elem);
    assert(elem <= (T)(total - tail));
    assert(x < (T)(tail + elem));
#endif
    return l + 1;
  }

  int size() const { return n_; }

 private:
  using Adapter = internal::AbelianGroupAdapter<T>;
  using Storage = typename Adapter::Storage;

  void add_storage(int p, const Storage& x) {
    for (int i = p + 1; i <= n_; i += i & -i) {
      Adapter::add_assign(data_[i], x);
    }
  }

  Storage get_storage(int p) const {
    int i = p + 1;
    int lca = i - (i & -i);
    Storage sub{};
    for (int j = i - 1; j > lca; j -= j & -j) {
      Adapter::add_assign(sub, data_[j]);
    }
    return Adapter::sub_val(data_[i], sub);
  }

  Storage prefix_sum(int r) const {
    Storage s{};
    for (int i = r; i > 0; i -= i & -i) {
      Adapter::add_assign(s, data_[i]);
    }
    return s;
  }

  int n_ = 0;
  std::vector<Storage> data_;
};

}  // namespace library3372

#undef LIBRARY3372_INTERNAL_DEBUG

#endif  // LIBRARY3372_LIBRARY3372_DATA_STRUCTURE_FENWICK_TREE_HPP_
