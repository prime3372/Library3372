// Repository: Library3372
// File: library3372/internal/random/xorshift.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/internal/random/xorshift.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_INTERNAL_RANDOM_XORSHIFT_HPP_
#define LIBRARY3372_LIBRARY3372_INTERNAL_RANDOM_XORSHIFT_HPP_

#include <random>

namespace library3372::internal {

// 64-bit Xorshift pseudorandom number generator
// https://en.wikipedia.org/wiki/Xorshift
class Xorshift64 {
 public:
  Xorshift64() : state_(init_seed()) {}

  explicit constexpr Xorshift64(unsigned long long seed)
      : state_(seed == 0 ? default_seed : seed) {}

  constexpr unsigned long long operator()() {
    state_ ^= state_ << 13;
    state_ ^= state_ >> 7;
    state_ ^= state_ << 17;
    return state_;
  }

 private:
  static unsigned long long init_seed() {
    std::random_device rd;
    unsigned long long seed = ((unsigned long long)rd() << 32) | rd();
    return seed == 0 ? default_seed : seed;
  }

  static constexpr unsigned long long default_seed = 88172645463325252ULL;

  unsigned long long state_;
};

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_RANDOM_XORSHIFT_HPP_
