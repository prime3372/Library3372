// Repository: Library3372
// File: library3372/internal/io/int128.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/internal/io/int128.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_INTERNAL_IO_INT128_HPP_
#define LIBRARY3372_LIBRARY3372_INTERNAL_IO_INT128_HPP_

#include <cassert>
#include <istream>
#include <ostream>
#include <string>

namespace library3372::internal {

inline std::istream& operator>>(std::istream& is, unsigned __int128& x) {
  std::string s;
  if (!(is >> s)) return is;
  int idx = 0;
  if (s[0] == '+') idx = 1;
  assert(idx < (int)s.size());
  unsigned __int128 val = 0;
  for (; idx < (int)s.size(); ++idx) {
    assert('0' <= s[idx] && s[idx] <= '9');
    val = val * 10 + (unsigned __int128)(s[idx] - '0');
  }
  x = val;
  return is;
}

inline std::istream& operator>>(std::istream& is, __int128& x) {
  std::string s;
  if (!(is >> s)) return is;
  bool neg = false;
  int idx = 0;
  if (s[0] == '-') {
    neg = true;
    idx = 1;
  } else if (s[0] == '+') {
    idx = 1;
  }
  assert(idx < (int)s.size());
  unsigned __int128 val = 0;
  for (; idx < (int)s.size(); ++idx) {
    assert('0' <= s[idx] && s[idx] <= '9');
    val = val * 10 + (unsigned __int128)(s[idx] - '0');
  }
  x = neg ? (__int128)((unsigned __int128)0 - val) : (__int128)val;
  return is;
}

inline std::ostream& operator<<(std::ostream& os, unsigned __int128 x) {
  if (x == 0) return os.put('0');
  char buf[40];
  int pos = 40;
  while (x > 0) {
    buf[--pos] = (char)('0' + (int)(x % 10));
    x /= 10;
  }
  return os.write(buf + pos, 40 - pos);
}

inline std::ostream& operator<<(std::ostream& os, __int128 x) {
  if (x < 0) {
    os.put('-');
    return os << ((unsigned __int128)0 - (unsigned __int128)x);
  }
  return os << (unsigned __int128)x;
}

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_IO_INT128_HPP_
