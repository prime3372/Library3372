// Repository: Library3372
// File: library3372/internal/math/barrett.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/internal/math/barrett.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_INTERNAL_MATH_BARRETT_HPP_
#define LIBRARY3372_LIBRARY3372_INTERNAL_MATH_BARRETT_HPP_

#include <cassert>

namespace library3372::internal {

using U32 = unsigned int;
using U64 = unsigned long long;

// 32-bit Barrett reduction for modulus 1 <= mod < 2^32
// https://en.wikipedia.org/wiki/Barrett_reduction
class Barrett32 {
 public:
  explicit constexpr Barrett32(U32 mod) : mod_(mod), im_(0) {
    assert(mod >= 1);
    if (mod > 1) im_ = (-((U64)mod)) / mod + 1ULL;
  }

  constexpr U32 mod() const { return mod_; }

  constexpr U32 reduce(U64 z) const {
    if (mod_ == 1) return 0;
    U64 x = (U64)(((unsigned __int128)z * im_) >> 64);
    U64 v = z - x * mod_;
    return (U32)(v >= mod_ ? v - mod_ : v);
  }

  constexpr U32 mul(U32 a, U32 b) const { return reduce((U64)a * b); }

 private:
  U32 mod_;
  U64 im_;
};

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_MATH_BARRETT_HPP_
