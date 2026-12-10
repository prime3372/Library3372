# Convolution

剰余環上の畳み込みを $O(n \log n)$ で計算する関数です。法は NTT-friendly な素数でなければいけません。

## convolution

```cpp
template <int m>
std::vector<StaticModint<m>> convolution(
    const std::vector<StaticModint<m>>& a,
    const std::vector<StaticModint<m>>& b);  // (1)

template <long long m = 998244353, typename T>
std::vector<T> convolution(const std::vector<T>& a,
                           const std::vector<T>& b);  // (2)
```

数列 $a, b$ に対し、長さ $\lvert a \rvert + \lvert b \rvert - 1$ の数列 $c$ を $c_k = \left(\sum_{i + j = k} a_i b_j\right) \bmod m$ として計算します。 $a$ または $b$ が空の場合は空の `std::vector` を返します。(2) では $0$ 以上 $m$ 未満の非負剰余を `T` に変換した値を返します。

### 制約

- $m \geq 2$
- $m$ は素数
- $2^r \mid (m - 1)$ かつ $\lvert a \rvert + \lvert b \rvert - 1 \leq 2^r$ を満たす整数 $r$ が存在する
- $\lvert a \rvert + \lvert b \rvert - 1 \leq 2^{30}$
- (2): `T` は整数型

### 計算量

- $n = \lvert a \rvert + \lvert b \rvert$ として $O(n \log n + \log m)$

## 使用例

```cpp
#include <iostream>
#include <vector>

#include "library3372/math/convolution.hpp"
#include "library3372/math/static_modint.hpp"

int main() {
  using Mint = library3372::StaticModint<998244353>;

  std::vector<Mint> a = {1, 2, 3, 4};
  std::vector<Mint> b = {1, 2, 4};
  std::vector<Mint> c = library3372::convolution(a, b);
  for (Mint x : c) {
    std::cout << x << " ";  // 1 4 11 18 20 16
  }
  std::cout << "\n";

  return 0;
}
```

## 関連項目

- [Convolution Arbitrary Mod](https://github.com/prime3372/Library3372/blob/main/docs/math/convolution_arbitrary_mod.md)
- [Convolution (long long)](https://github.com/prime3372/Library3372/blob/main/docs/math/convolution_ll.md)
- [Convolution (mod 2^32)](https://github.com/prime3372/Library3372/blob/main/docs/math/convolution_mod_2_32.md)
- [Convolution (mod 2^64)](https://github.com/prime3372/Library3372/blob/main/docs/math/convolution_mod_2_64.md)
- [Static Modint](https://github.com/prime3372/Library3372/blob/main/docs/math/static_modint.md)
