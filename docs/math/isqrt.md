# Isqrt

非負整数 $n$ に対して $\lfloor \sqrt{n} \rfloor$ を $O(1)$ で求めます。

## isqrt

```cpp
template <typename T>
constexpr T isqrt(T n);
```

非負整数 $n$ に対して $\lfloor \sqrt{n} \rfloor$ を返します。

### 制約

- `T` は整数型
- $n \geq 0$

### 計算量

- $O(1)$

## 使用例

```cpp
#include <iostream>

#include "library3372/math/isqrt.hpp"

int main() {
  std::cout << library3372::isqrt(0) << "\n";                      // 0
  std::cout << library3372::isqrt(8) << "\n";                      // 2
  std::cout << library3372::isqrt(9) << "\n";                      // 3
  std::cout << library3372::isqrt(1000000000000000000LL) << "\n";  // 1000000000
  return 0;
}
```

## ベンチマーク

- $n \geq 2^{64}$ のときは $n < 2^{64}$ のときと比べて定数倍が約 3 ～ 5 倍悪化します。
- 64 bit 整数では `isqrt` の方が `kth_root(x, 2)` よりわずかに高速ですが、128 bit 整数では `kth_root(x, 2)` の方が約 1.06 ～ 1.15 倍高速です。

## 関連項目

- [Kth Root](https://github.com/prime3372/Library3372/blob/main/docs/math/kth_root.md)
