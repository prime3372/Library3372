// Repository: Library3372
// File: library3372/internal/math/montgomery.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/internal/math/montgomery.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_INTERNAL_MATH_MONTGOMERY_HPP_
#define LIBRARY3372_LIBRARY3372_INTERNAL_MATH_MONTGOMERY_HPP_

#include <cassert>

namespace library3372::internal {

using U32 = unsigned int;
using U64 = unsigned long long;
using U128 = unsigned __int128;

// 32-bit Montgomery arithmetic for odd modulus 1 <= mod < 2^32
// https://en.wikipedia.org/wiki/Montgomery_modular_multiplication
class Montgomery32 {
 public:
  explicit constexpr Montgomery32(U32 mod)
      : mod_(mod),
        inv_(mod),
        one_((U32)((1ULL << 32) % mod)),
        r2_((U32)((((U128)1) << 64) % mod)) {
    assert((mod & 1U) == 1U);
    for (int i = 0; i < 4; ++i) {
      inv_ *= 2U - mod_ * inv_;
    }
  }

  constexpr U32 mod() const { return mod_; }
  constexpr U32 inv() const { return inv_; }
  constexpr U32 neg_inv() const { return 0U - inv_; }
  constexpr U32 one() const { return one_; }
  constexpr U32 r2() const { return r2_; }

  constexpr U32 to_mont(U32 x) const { return reduce((U64)x * r2_); }

  constexpr U32 from_mont(U32 x) const { return reduce(x); }

  constexpr U32 add(U32 a, U32 b) const {
    return b >= mod_ - a ? a - (mod_ - b) : a + b;
  }

  constexpr U32 sub(U32 a, U32 b) const {
    return a >= b ? a - b : mod_ - b + a;
  }

  constexpr U32 neg(U32 a) const { return a == 0 ? 0 : mod_ - a; }

  constexpr U32 mul(U32 a, U32 b) const { return reduce((U64)a * b); }

  // Lazy reduction returning a value in [0, 2 * mod) when mod < 2^31.
  constexpr U32 reduce_2m(U64 t) const {
    assert(mod_ < (1U << 31));
    U32 q = (U32)t * neg_inv();
    return (U32)((t + (U64)q * mod_) >> 32);
  }

  // Returns (a * b * R^-1) mod mod in [0, 2 * mod) when mod < 2^31.
  constexpr U32 mul_2m(U32 a, U32 b) const { return reduce_2m((U64)a * b); }

  constexpr U32 pow(U32 base, U64 exp) const {
    U32 res = one_;
    while (exp > 0) {
      if ((exp & 1ULL) != 0ULL) res = mul(res, base);
      base = mul(base, base);
      exp >>= 1;
    }
    return res;
  }

 private:
  constexpr U32 reduce(U64 t) const {
    U32 m = (U32)t * inv_;
    U32 high_t = (U32)(t >> 32);
    U32 high_mn = (U32)(((U64)m * mod_) >> 32);
    return high_t < high_mn ? mod_ - high_mn + high_t : high_t - high_mn;
  }

  U32 mod_;
  U32 inv_;
  U32 one_;
  U32 r2_;
};

// 64-bit Montgomery arithmetic for odd modulus 1 <= mod < 2^64
// https://en.wikipedia.org/wiki/Montgomery_modular_multiplication
class Montgomery64 {
 public:
  explicit constexpr Montgomery64(U64 mod)
      : mod_(mod), inv_(mod), one_(0), r2_(0) {
    assert((mod & 1ULL) == 1ULL);
    one_ = (-mod_) % mod_;
    for (int i = 0; i < 5; ++i) {
      inv_ *= 2ULL - mod_ * inv_;
    }
    r2_ = add(one_, one_);
    for (int i = 0; i < 6; ++i) {
      r2_ = mul(r2_, r2_);
    }
  }

  constexpr U64 mod() const { return mod_; }
  constexpr U64 neg_inv() const { return 0ULL - inv_; }
  constexpr U64 one() const { return one_; }
  constexpr U64 r2() const { return r2_; }

  constexpr U64 to_mont(U64 x) const { return reduce((U128)x * r2_); }

  constexpr U64 from_mont(U64 x) const { return reduce(x); }

  constexpr U64 add(U64 a, U64 b) const {
    return b >= mod_ - a ? a - (mod_ - b) : a + b;
  }

  constexpr U64 sub(U64 a, U64 b) const {
    return a >= b ? a - b : mod_ - b + a;
  }

  constexpr U64 neg(U64 a) const { return a == 0 ? 0 : mod_ - a; }

  constexpr U64 mul(U64 a, U64 b) const { return reduce((U128)a * b); }

  // Lazy reduction returning a value in [0, 2 * mod) when mod < 2^62.
  constexpr U64 reduce_2m(U128 t) const {
    assert(mod_ < (1ULL << 62));
    U64 q = (U64)t * neg_inv();
    return (U64)((t + (U128)q * mod_) >> 64);
  }

  // Returns (a * b * R^-1) mod mod in [0, 2 * mod) when mod < 2^62.
  constexpr U64 mul_2m(U64 a, U64 b) const { return reduce_2m((U128)a * b); }

  constexpr U64 pow(U64 base, U64 exp) const {
    U64 res = one_;
    while (exp > 0) {
      if ((exp & 1ULL) != 0ULL) res = mul(res, base);
      base = mul(base, base);
      exp >>= 1;
    }
    return res;
  }

 private:
  constexpr U64 reduce(U128 t) const {
    U64 m = (U64)t * inv_;
    U64 high_t = (U64)(t >> 64);
    U64 high_mn = (U64)(((U128)m * mod_) >> 64);
    return high_t < high_mn ? high_t - high_mn + mod_ : high_t - high_mn;
  }

  U64 mod_;
  U64 inv_;
  U64 one_;
  U64 r2_;
};

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_MATH_MONTGOMERY_HPP_
