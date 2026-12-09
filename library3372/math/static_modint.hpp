// Repository: Library3372
// File: library3372/math/static_modint.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/math/static_modint.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_MATH_STATIC_MODINT_HPP_
#define LIBRARY3372_LIBRARY3372_MATH_STATIC_MODINT_HPP_

#include <cassert>
#include <istream>
#include <ostream>

#include "library3372/internal/math/modint_common.hpp"
#include "library3372/internal/type_traits/is_integer.hpp"
#include "library3372/internal/type_traits/is_modint.hpp"
#include "library3372/math/is_prime.hpp"

namespace library3372 {

template <int m> class StaticModint {
  static_assert(m >= 1);

 public:
  static constexpr int mod() { return m; }

  template <typename T>
    requires internal::is_integer_v<T>
  static constexpr StaticModint raw(T v) {
#if defined(LIBRARY3372_DEBUG) && !defined(NDEBUG)
    if constexpr (internal::is_signed_integer_v<T>) assert(v >= (T)0);
    assert((unsigned __int128)v < (unsigned __int128)m);
#endif
    StaticModint res;
    res.val_ = (unsigned int)v;
    return res;
  }

  constexpr StaticModint() : val_(0) {}

  template <typename T>
    requires internal::is_signed_integer_v<T>
  constexpr StaticModint(T v) {
    if constexpr (sizeof(T) <= sizeof(int)) {
      int x = (int)v % m;
      if (x < 0) x += m;
      val_ = (unsigned int)x;
    } else if constexpr (sizeof(T) <= sizeof(long long)) {
      long long x = (long long)v % m;
      if (x < 0) x += m;
      val_ = (unsigned int)x;
    } else {
      int x = (int)(v % (__int128)m);
      if (x < 0) x += m;
      val_ = (unsigned int)x;
    }
  }

  template <typename T>
    requires internal::is_unsigned_integer_v<T>
  constexpr StaticModint(T v) {
    if constexpr (sizeof(T) <= sizeof(unsigned int)) {
      val_ = (unsigned int)v % (unsigned int)m;
    } else if constexpr (sizeof(T) <= sizeof(unsigned long long)) {
      val_ = (unsigned int)((unsigned long long)v % (unsigned long long)m);
    } else {
      val_ = (unsigned int)(v % (unsigned __int128)m);
    }
  }

  constexpr int val() const { return (int)val_; }

  constexpr StaticModint pow(long long n) const {
    return internal::modint_pow(*this, n);
  }

  constexpr StaticModint inv() const {
    if constexpr (is_prime(m)) {
      assert(val_ != 0);
      return pow(m - 2);
    } else {
      return internal::modint_inv<StaticModint>((int)val_, m);
    }
  }

  constexpr StaticModint operator+() const { return *this; }

  constexpr StaticModint operator-() const {
    StaticModint res;
    if (val_ != 0) res.val_ = (unsigned int)m - val_;
    return res;
  }

  constexpr StaticModint& operator++() {
    ++val_;
    if (val_ == (unsigned int)m) val_ = 0;
    return *this;
  }

  constexpr StaticModint operator++(int) {
    StaticModint res = *this;
    ++*this;
    return res;
  }

  constexpr StaticModint& operator--() {
    if (val_ == 0) val_ = (unsigned int)m;
    --val_;
    return *this;
  }

  constexpr StaticModint operator--(int) {
    StaticModint res = *this;
    --*this;
    return res;
  }

  constexpr StaticModint& operator+=(StaticModint rhs) {
    val_ += rhs.val_;
    if (val_ >= (unsigned int)m) val_ -= (unsigned int)m;
    return *this;
  }

  constexpr StaticModint& operator-=(StaticModint rhs) {
    if (val_ < rhs.val_) val_ += (unsigned int)m;
    val_ -= rhs.val_;
    return *this;
  }

  constexpr StaticModint& operator*=(StaticModint rhs) {
    val_ = (unsigned int)((unsigned long long)val_ * rhs.val_ %
                          (unsigned long long)m);
    return *this;
  }

  constexpr StaticModint& operator/=(StaticModint rhs) {
    return *this *= rhs.inv();
  }

  friend constexpr StaticModint operator+(StaticModint lhs, StaticModint rhs) {
    return lhs += rhs;
  }

  friend constexpr StaticModint operator-(StaticModint lhs, StaticModint rhs) {
    return lhs -= rhs;
  }

  friend constexpr StaticModint operator*(StaticModint lhs, StaticModint rhs) {
    return lhs *= rhs;
  }

  friend constexpr StaticModint operator/(StaticModint lhs, StaticModint rhs) {
    return lhs /= rhs;
  }

  friend constexpr bool operator==(StaticModint lhs, StaticModint rhs) {
    return lhs.val_ == rhs.val_;
  }

  friend std::ostream& operator<<(std::ostream& os, StaticModint x) {
    return os << x.val_;
  }

  friend std::istream& operator>>(std::istream& is, StaticModint& x) {
    return internal::modint_istream(is, x);
  }

 private:
  unsigned int val_;
};

namespace internal {

template <int m> struct is_modint_impl<StaticModint<m>> : std::true_type {};

}  // namespace internal

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_MATH_STATIC_MODINT_HPP_
