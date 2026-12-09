// Repository: Library3372
// File: library3372/internal/math/prime_sieve.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/internal/math/prime_sieve.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_INTERNAL_MATH_PRIME_SIEVE_HPP_
#define LIBRARY3372_LIBRARY3372_INTERNAL_MATH_PRIME_SIEVE_HPP_

#include <algorithm>
#include <array>
#include <bit>
#include <cstring>
#include <type_traits>
#include <vector>

#include "library3372/math/isqrt.hpp"

namespace library3372::internal {

constexpr unsigned int estimate_prime_count(unsigned long long len,
                                            unsigned long long upper) {
  if (len <= 100ULL) return (unsigned int)len;
  int bw = std::bit_width(upper);
  int denom = bw * 693 - 1000;
  if (denom <= 0) denom = 1;
  unsigned long long est = (len * 1100ULL) / (unsigned long long)denom;
  if (est > len) est = len;
  return (unsigned int)est;
}

namespace internal_prime_sieve {

using U8 = unsigned char;
using U32 = unsigned int;
using U64 = unsigned long long;

inline constexpr U32 wheel[8] = {1, 7, 11, 13, 17, 19, 23, 29};
inline constexpr U32 wheel_diff[8] = {6, 4, 2, 4, 2, 4, 6, 2};
inline constexpr U32 pattern_len = 7U * 11U * 13U;
inline constexpr U32 max_seg_bytes = 32U * pattern_len;
inline constexpr U32 small_prime_threshold = 16016U;

constexpr std::array<int, 30> make_wheel_idx() {
  std::array<int, 30> res{};
  res.fill(-1);
  for (int i = 0; i < 8; ++i) {
    res[wheel[i]] = i;
  }
  return res;
}

constexpr std::array<U32, 30> make_next_wheel() {
  std::array<U32, 30> res{};
  int idx = 0;
  for (U32 r = 0; r < 30; ++r) {
    if (wheel[idx] < r) ++idx;
    res[r] = (U32)idx;
  }
  return res;
}

constexpr std::array<U32, 64> make_word_offset() {
  std::array<U32, 64> res{};
  for (int i = 0; i < 64; ++i) {
    res[i] = 30U * (U32)(i >> 3) + wheel[i & 7];
  }
  return res;
}

constexpr std::array<std::array<U8, 8>, 8> make_out_mask() {
  const auto idx = make_wheel_idx();
  std::array<std::array<U8, 8>, 8> res{};
  for (int rp = 0; rp < 8; ++rp) {
    for (int rm = 0; rm < 8; ++rm) {
      int r_out = idx[(wheel[rp] * wheel[rm]) % 30U];
      res[rp][rm] = (U8)(~(1U << r_out));
    }
  }
  return res;
}

constexpr std::array<std::array<U32, 8>, 8> make_carry() {
  const auto idx = make_wheel_idx();
  std::array<std::array<U32, 8>, 8> res{};
  for (int rp = 0; rp < 8; ++rp) {
    for (int rm = 0; rm < 8; ++rm) {
      U32 r_out = wheel[idx[(wheel[rp] * wheel[rm]) % 30U]];
      res[rp][rm] = (r_out + wheel[rp] * wheel_diff[rm]) / 30U;
    }
  }
  return res;
}

constexpr std::array<U8, 30> make_first_byte_mask() {
  std::array<U8, 30> res{};
  for (U32 rem = 0; rem < 30; ++rem) {
    U8 mask = 0;
    for (int r = 0; r < 8; ++r) {
      if (wheel[r] >= rem) mask |= (U8)(1U << r);
    }
    res[rem] = mask;
  }
  return res;
}

constexpr std::array<U8, 30> make_last_byte_mask() {
  std::array<U8, 30> res{};
  for (U32 rem = 0; rem < 30; ++rem) {
    U8 mask = 0;
    for (int r = 0; r < 8; ++r) {
      if (wheel[r] <= rem) mask |= (U8)(1U << r);
    }
    res[rem] = mask;
  }
  return res;
}

constexpr std::array<U8, pattern_len> make_pattern() {
  const auto idx = make_wheel_idx();
  std::array<U8, pattern_len> pat{};
  pat.fill(0xFF);
  for (U32 p : {7U, 11U, 13U}) {
    for (U32 m = 1;; m += 2) {
      if (m % 3 == 0 || m % 5 == 0) continue;
      U32 prod = p * m;
      U32 b = prod / 30U;
      if (b >= pattern_len) break;
      pat[b] &= (U8)(~(1U << idx[prod % 30U]));
    }
  }
  return pat;
}

inline constexpr auto wheel_idx = make_wheel_idx();
inline constexpr auto next_wheel = make_next_wheel();
inline constexpr auto word_offset = make_word_offset();
inline constexpr auto out_mask = make_out_mask();
inline constexpr auto carry = make_carry();
inline constexpr auto first_byte_mask = make_first_byte_mask();
inline constexpr auto last_byte_mask = make_last_byte_mask();
inline constexpr auto pattern = make_pattern();

struct SmallSievePrime {
  U32 p;
  U32 pos[8];
  U8 mask[8];
};

struct LargeSievePrime {
  U32 qp;
  U32 pos;
  U8 rp;
  U8 rm;
};

struct PushU32 {
  std::vector<U32>& out;
  constexpr void operator()(U64 p) const { out.push_back((U32)p); }
};

template <typename Emit>
constexpr void sieve_primes_wheel30(U64 ul, U64 ur, U32 sieve_limit,
                                    Emit&& emit) {
  std::vector<SmallSievePrime> small_primes;
  std::vector<LargeSievePrime> large_primes;
  const U64 start_byte = ul / 30ULL;
  const U64 end_byte = (ur - 1ULL) / 30ULL + 1ULL;
  const U64 total_bytes = end_byte - start_byte;
  const U64 num_segs = (total_bytes + max_seg_bytes - 1ULL) / max_seg_bytes;
  const U64 start_val = start_byte * 30ULL;

  std::vector<int> bucket_head;
  std::vector<int> next_lp;

  if (sieve_limit >= 17U) {
    std::vector<U32> base_primes;
    base_primes.reserve(estimate_prime_count(sieve_limit, sieve_limit));
    sieve_primes_wheel30(17ULL, (U64)sieve_limit + 1ULL,
                         (U32)isqrt(sieve_limit), PushU32{base_primes});
    for (U32 p : base_primes) {
      const U32 rp = (U32)wheel_idx[p % 30U];
      U64 m_min = (start_val + p - 1ULL) / p;
      if (m_min < p) m_min = p;
      const U64 q_min = m_min / 30ULL;
      const U32 rm_start = next_wheel[m_min % 30U];

      if (p < small_prime_threshold) {
        SmallSievePrime sp{};
        sp.p = p;
        for (U32 rm = 0; rm < 8U; ++rm) {
          U64 q = q_min + (rm < rm_start ? 1ULL : 0ULL);
          U64 m = 30ULL * q + wheel[rm];
          U64 prod = (U64)p * m;
          sp.pos[rm] = (U32)(prod / 30ULL - start_byte);
          sp.mask[rm] = out_mask[rp][rm];
        }
        small_primes.push_back(sp);
      } else {
        U64 m = 30ULL * q_min + wheel[rm_start];
        U64 prod = (U64)p * m;
        U64 rel_pos = prod / 30ULL - start_byte;
        if (rel_pos < total_bytes) {
          if (bucket_head.empty()) bucket_head.assign(num_segs, -1);
          U64 seg_idx = rel_pos / max_seg_bytes;
          int lp_i = (int)large_primes.size();
          large_primes.push_back(
              LargeSievePrime{p / 30U, (U32)(rel_pos - seg_idx * max_seg_bytes),
                              (U8)rp, (U8)rm_start});
          next_lp.push_back(bucket_head[seg_idx]);
          bucket_head[seg_idx] = lp_i;
        }
      }
    }
  }

  const U32 buf_bytes = (U32)std::min<U64>(total_bytes, max_seg_bytes);
  const U32 buf_padded = (buf_bytes + 7U) & ~7U;
  std::vector<U8> seg(buf_padded);

  for (U64 seg_idx = 0, cur_byte = start_byte; cur_byte < end_byte; ++seg_idx) {
    const U32 seg_bytes =
        (U32)std::min<U64>(end_byte - cur_byte, max_seg_bytes);
    const U32 seg_padded = (seg_bytes + 7U) & ~7U;

    U32 pat_off = (U32)(cur_byte % pattern_len);
    U32 dst = 0;
    while (dst < seg_bytes) {
      U32 chunk = std::min(seg_bytes - dst, pattern_len - pat_off);
      std::copy_n(pattern.data() + pat_off, chunk, seg.data() + dst);
      dst += chunk;
      pat_off = 0;
    }
    if (cur_byte == 0ULL) seg[0] = 0xFE;

    for (SmallSievePrime& sp : small_primes) {
      for (int rm = 0; rm < 8; ++rm) {
        U32 idx = sp.pos[rm];
        const U8 m = sp.mask[rm];
        for (; idx < seg_bytes; idx += sp.p) {
          seg[idx] &= m;
        }
        sp.pos[rm] = idx - seg_bytes;
      }
    }

    if (!bucket_head.empty()) {
      for (int lp_i = bucket_head[seg_idx]; lp_i != -1;) {
        int nxt = next_lp[lp_i];
        LargeSievePrime& lp = large_primes[lp_i];
        U32 idx = lp.pos;
        U32 rm = lp.rm;
        const U32 qp = lp.qp;
        const U32 rp = lp.rp;
        while (idx < seg_bytes) {
          seg[idx] &= out_mask[rp][rm];
          idx += qp * wheel_diff[rm] + carry[rp][rm];
          rm = (rm + 1U) & 7U;
        }
        U64 next_abs = seg_idx * max_seg_bytes + (U64)idx;
        if (next_abs < total_bytes) {
          U64 next_seg = next_abs / max_seg_bytes;
          lp.pos = (U32)(next_abs - next_seg * max_seg_bytes);
          lp.rm = (U8)rm;
          next_lp[lp_i] = bucket_head[next_seg];
          bucket_head[next_seg] = lp_i;
        }
        lp_i = nxt;
      }
    }

    if (cur_byte == start_byte) seg[0] &= first_byte_mask[ul % 30ULL];
    if (cur_byte + seg_bytes == end_byte) {
      seg[seg_bytes - 1] &= last_byte_mask[(ur - 1ULL) % 30ULL];
    }
    for (U32 i = seg_bytes; i < seg_padded; ++i) {
      seg[i] = 0;
    }

    const U64 base_val = cur_byte * 30ULL;
    if (std::is_constant_evaluated()) {
      for (U32 i = 0; i < seg_bytes; ++i) {
        U32 b = seg[i];
        while (b != 0U) {
          int bit = std::countr_zero(b);
          b &= b - 1U;
          emit(base_val + 30ULL * i + wheel[bit]);
        }
      }
    } else {
      for (U32 i = 0; i < seg_bytes; i += 8U) {
        U64 w = 0;
        std::memcpy(&w, seg.data() + i, 8);
        const U64 word_base = base_val + 30ULL * i;
        while (w != 0ULL) {
          int bit = std::countr_zero(w);
          w &= w - 1ULL;
          emit(word_base + word_offset[bit]);
        }
      }
    }

    cur_byte += seg_bytes;
  }
}

}  // namespace internal_prime_sieve

// Segmented Sieve of Eratosthenes with mod-30 wheel factorization
// https://en.wikipedia.org/wiki/Sieve_of_Eratosthenes#Segmented_sieve
template <typename Emit>
constexpr void sieve_primes_wheel30(unsigned long long ul,
                                    unsigned long long ur,
                                    unsigned int sieve_limit, Emit&& emit) {
  internal_prime_sieve::sieve_primes_wheel30(ul, ur, sieve_limit,
                                             std::forward<Emit>(emit));
}

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_MATH_PRIME_SIEVE_HPP_
