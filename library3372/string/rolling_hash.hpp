// Repository: Library3372
// File: library3372/string/rolling_hash.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/string/rolling_hash.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_STRING_ROLLING_HASH_HPP_
#define LIBRARY3372_LIBRARY3372_STRING_ROLLING_HASH_HPP_

#include <algorithm>
#include <cassert>
#include <concepts>
#include <numeric>
#include <string_view>
#include <vector>

#include "library3372/internal/random/xorshift.hpp"
#include "library3372/internal/type_traits/is_integer.hpp"
#include "library3372/internal/type_traits/to_unsigned.hpp"

namespace library3372 {
namespace internal_rolling_hash {

using U64 = unsigned long long;
using U128 = unsigned __int128;

inline constexpr U64 mod = (1ULL << 61) - 1ULL;
inline constexpr U64 split_bound = 1ULL << 60;
inline constexpr U64 small_base_bound = 1ULL << 30;
inline constexpr U64 primitive_root = 37ULL;

inline constexpr U64 add_mod(U64 a, U64 b) {
  U64 res = a + b;
  if (res >= mod) res -= mod;
  return res;
}

inline constexpr U64 sub_mod(U64 a, U64 b) {
  return a >= b ? a - b : a + mod - b;
}

inline constexpr U64 mul_mod(U64 a, U64 b) {
  U128 t = (U128)a * b;
  U64 res = (U64)(t >> 61) + ((U64)t & mod);
  if (res >= mod) res -= mod;
  return res;
}

inline constexpr U64 mul_add_mod(U64 a, U64 b, U64 c) {
  U128 t = (U128)a * b + c;
  U64 res = (U64)(t >> 61) + ((U64)t & mod);
  if (res >= mod) res -= mod;
  return res;
}

inline constexpr U64 pow_mod(U64 a, U64 e) {
  U64 res = 1ULL;
  while (e > 0) {
    if ((e & 1ULL) != 0ULL) res = mul_mod(res, a);
    a = mul_mod(a, a);
    e >>= 1;
  }
  return res;
}

inline internal::Xorshift64& shared_rng() {
  static internal::Xorshift64 rng;
  return rng;
}

inline U64 random_mod_nonzero() {
  auto& rng = shared_rng();
  while (true) {
    U64 v = rng() & mod;
    if (v > 0ULL && v < mod) return v;
  }
}

struct LargeKeys {
  U64 k0;
  U64 k1;
  U64 k2;
  U64 k3;
};

inline const LargeKeys& large_keys() {
  static const LargeKeys keys{
      random_mod_nonzero(),
      random_mod_nonzero(),
      random_mod_nonzero(),
      random_mod_nonzero(),
  };
  return keys;
}

inline U64 map_large(bool is_neg, U128 mag) {
  constexpr U64 low_mask = split_bound - 1ULL;
  constexpr U64 range_size = split_bound - 2ULL;
  const LargeKeys& keys = large_keys();
  U64 w0 = (U64)mag & low_mask;
  U64 w1 = (U64)(mag >> 60) & low_mask;
  U64 w2 = ((U64)(mag >> 120) << 1) | (U64)is_neg;
  U64 h = mul_add_mod(keys.k1, w0, keys.k0);
  h = add_mod(h, mul_mod(keys.k2, w1));
  h = add_mod(h, mul_mod(keys.k3, w2));
  if (h >= range_size) h -= range_size;
  if (h >= range_size) h -= range_size;
  if (h >= range_size) h -= range_size;
  return split_bound + 1ULL + h;
}

template <typename U> inline U64 encode_nonneg(U ux) {
  if constexpr (sizeof(U) < 8) {
    return (U64)ux + 1ULL;
  } else if constexpr (sizeof(U) == 8) {
    if ((U64)ux < split_bound) return (U64)ux + 1ULL;
    return map_large(false, (U128)ux);
  } else {
    if ((U128)ux < (U128)split_bound) return (U64)ux + 1ULL;
    return map_large(false, (U128)ux);
  }
}

template <typename T> inline U64 encode_elem(T x) {
  if constexpr (std::same_as<T, char>) {
    return (U64)(unsigned char)x + 1ULL;
  } else if constexpr (std::same_as<T, bool>) {
    return x ? 2ULL : 1ULL;
  } else if constexpr (internal::is_signed_integer_v<T>) {
    using U = internal::to_unsigned_t<T>;
    if (x < 0) return map_large(true, (U128)((U)0 - (U)x));
    return encode_nonneg((U)x);
  } else {
    return encode_nonneg(x);
  }
}

inline U64 generate_primitive_root_base() {
  auto& rng = shared_rng();
  while (true) {
    U64 e = rng() & mod;
    if (e == 0ULL || e >= mod - 1ULL) continue;
    if (std::gcd(e, mod - 1ULL) != 1ULL) continue;
    U64 b = pow_mod(primitive_root, e);
    if (b >= small_base_bound) return b;
  }
}

inline U64 shared_base() {
  static const U64 base = generate_primitive_root_base();
  return base;
}

inline std::vector<U64> pow_table;

inline void ensure_pow(int n) {
  int cur = (int)pow_table.size();
  if (cur > n) return;
  U64 base = shared_base();
  pow_table.resize(n + 1);
  if (cur == 0) {
    pow_table[0] = 1ULL;
    cur = 1;
  }
  for (; cur <= n && cur < 4; ++cur) {
    pow_table[cur] = mul_mod(pow_table[cur - 1], base);
  }
  if (cur <= n) {
    U64 b2 = mul_mod(base, base);
    U64 b3 = mul_mod(b2, base);
    U64 b4 = mul_mod(b2, b2);
    for (; cur + 3 <= n; cur += 4) {
      U64 p = pow_table[cur - 1];
      pow_table[cur] = mul_mod(p, base);
      pow_table[cur + 1] = mul_mod(p, b2);
      pow_table[cur + 2] = mul_mod(p, b3);
      pow_table[cur + 3] = mul_mod(p, b4);
    }
    for (; cur <= n; ++cur) {
      pow_table[cur] = mul_mod(pow_table[cur - 1], base);
    }
  }
}

template <typename Seq>
inline U64 block4_hash(const Seq& s, U64 i, U64 base, U64& v0, U64& c1,
                       U64& c2) {
  using Elem = typename Seq::value_type;
  v0 = encode_elem<Elem>(s[i]);
  U64 v1 = encode_elem<Elem>(s[i + 1ULL]);
  U64 v2 = encode_elem<Elem>(s[i + 2ULL]);
  U64 v3 = encode_elem<Elem>(s[i + 3ULL]);
  c1 = mul_add_mod(v0, base, v1);
  c2 = mul_add_mod(c1, base, v2);
  return mul_add_mod(c2, base, v3);
}

template <typename Seq> inline U64 hash_seq(const Seq& s) {
  using Elem = typename Seq::value_type;
  U64 n = (U64)s.size();
  if (n == 0ULL) return 0ULL;
  U64 base = shared_base();
  U64 h = 0ULL;
  U64 i = 0ULL;
  if (n >= 4ULL) {
    U64 b2 = mul_mod(base, base);
    U64 b4 = mul_mod(b2, b2);
    for (; i + 4ULL <= n; i += 4ULL) {
      U64 v0, c1, c2;
      U64 c3 = block4_hash(s, i, base, v0, c1, c2);
      h = mul_add_mod(h, b4, c3);
    }
  }
  for (; i < n; ++i) {
    h = mul_add_mod(h, base, encode_elem<Elem>(s[i]));
  }
  return h;
}

}  // namespace internal_rolling_hash

// Polynomial rolling hash modulo 2^61 - 1
// https://cp-algorithms.com/string/string-hashing.html
class RollingHash {
 public:
  static unsigned long long hash(std::string_view s) {
    return internal_rolling_hash::hash_seq(s);
  }

  template <typename T>
    requires internal::is_integer_v<T>
  static unsigned long long hash(const std::vector<T>& s) {
    return internal_rolling_hash::hash_seq(s);
  }

  RollingHash() : n_(0) {}

  explicit RollingHash(std::string_view s) { init(s); }

  template <typename T>
    requires internal::is_integer_v<T>
  explicit RollingHash(const std::vector<T>& s) {
    init(s);
  }

  int size() const { return n_; }

  unsigned long long get(int l, int r) const {
    assert(0 <= l && l <= r && r <= n_);
    if (l == r) return 0ULL;
    return internal_rolling_hash::sub_mod(
        prefix_[r], internal_rolling_hash::mul_mod(
                        prefix_[l], internal_rolling_hash::pow_table[r - l]));
  }

  bool same(int l1, int r1, int l2, int r2) const {
    return same(*this, l1, r1, l2, r2);
  }

  bool same(const RollingHash& other, int l1, int r1, int l2, int r2) const {
    assert(0 <= l1 && l1 <= r1 && r1 <= n_);
    assert(0 <= l2 && l2 <= r2 && r2 <= other.n_);
    int len = r1 - l1;
    if (len != r2 - l2) return false;
    if (len == 0) return true;
    if (this == &other && l1 == l2) return true;
    const U64* p1 = prefix_.data() + l1;
    const U64* p2 = other.prefix_.data() + l2;
    U64 d0 = internal_rolling_hash::sub_mod(p1[0], p2[0]);
    return eq_prefix(p1, p2, d0, len);
  }

  int lcp(int l1, int r1, int l2, int r2) const {
    return lcp(*this, l1, r1, l2, r2);
  }

  int lcp(const RollingHash& other, int l1, int r1, int l2, int r2) const {
    assert(0 <= l1 && l1 <= r1 && r1 <= n_);
    assert(0 <= l2 && l2 <= r2 && r2 <= other.n_);
    int len = std::min(r1 - l1, r2 - l2);
    if (len == 0) return 0;
    if (this == &other && l1 == l2) return len;
    const U64* p1 = prefix_.data() + l1;
    const U64* p2 = other.prefix_.data() + l2;
    U64 d0 = internal_rolling_hash::sub_mod(p1[0], p2[0]);
    if (!eq_prefix(p1, p2, d0, 1)) return 0;
    if (eq_prefix(p1, p2, d0, len)) return len;
    int ok = 1;
    int ng = len;
    while (ng - ok > 1) {
      int mid = ok + (ng - ok) / 2;
      if (eq_prefix(p1, p2, d0, mid)) {
        ok = mid;
      } else {
        ng = mid;
      }
    }
    return ok;
  }

 private:
  using U64 = internal_rolling_hash::U64;

  static bool eq_prefix(const U64* p1, const U64* p2, U64 d0, int m) {
    U64 target =
        internal_rolling_hash::mul_mod(d0, internal_rolling_hash::pow_table[m]);
    U64 diff = p1[m] - p2[m];
    return diff == target || diff == target - internal_rolling_hash::mod;
  }

  template <typename Seq> void init(const Seq& s) {
    namespace irh = internal_rolling_hash;
    using Elem = typename Seq::value_type;
    assert(s.size() < (1ULL << 30));
    n_ = (int)s.size();
    irh::ensure_pow(n_);
    U64 base = irh::shared_base();
    prefix_.resize(n_ + 1);
    prefix_[0] = 0ULL;
    U64 h = 0ULL;
    int i = 0;
    if (n_ >= 4) {
      const U64* pw = irh::pow_table.data();
      U64 b2 = pw[2];
      U64 b3 = pw[3];
      U64 b4 = pw[4];
      for (; i + 4 <= n_; i += 4) {
        U64 v0, c1, c2;
        U64 c3 = irh::block4_hash(s, (U64)i, base, v0, c1, c2);
        prefix_[i + 1] = irh::mul_add_mod(h, base, v0);
        prefix_[i + 2] = irh::mul_add_mod(h, b2, c1);
        prefix_[i + 3] = irh::mul_add_mod(h, b3, c2);
        h = irh::mul_add_mod(h, b4, c3);
        prefix_[i + 4] = h;
      }
    }
    for (; i < n_; ++i) {
      h = irh::mul_add_mod(h, base, irh::encode_elem<Elem>(s[i]));
      prefix_[i + 1] = h;
    }
  }

  int n_;
  std::vector<U64> prefix_;
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_STRING_ROLLING_HASH_HPP_
