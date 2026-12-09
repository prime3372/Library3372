# Convolution

剰余環上の畳み込みを $O(n \log n)$ で計算する関数です。法は NTT-friendly な素数でなければいけません。

## convolution

```cpp
template <int m>
std::vector<StaticModInt<m>> convolution(
    const std::vector<StaticModInt<m>>& a,
    const std::vector<StaticModInt<m>>& b);  // (1)

template <long long m = 998244353, typename T>
std::vector<T> convolution(const std::vector<T>& a,
                           const std::vector<T>& b);  // (2)
```

数列 $a, b$ に対し、長さ $\lvert a \rvert + \lvert b \rvert - 1$ の数列 $c$ を $c_k = \left(\sum_{i + j = k} a_i b_j\right) \bmod m$ として計算します。 $a$ または $b$ が空の場合は空の `std::vector` を返します。

### 制約

- $m \geq 2$
- $m$ は素数
- $2^c \mid (m - 1)$ かつ $\lvert a \rvert + \lvert b \rvert - 1 \leq 2^c$ を満たす整数 $c$ が存在する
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
  using Mint = library3372::StaticModInt<998244353>;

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

## ベンチマーク

- コンパイル時定数の法 $m \geq 2^{31}$ の 64 bit 素数を使う場合は、 $m = 998244353$ のときと比べて定数倍が約 3 ～ 4.2 倍悪化します。
- 中規模から 400 万・1000 万規模の大規模入力、2 べきを超える長さ、非対称な長さの入力では、一般的な Radix-2 NTT 実装と比べて約 4 ～ 11.9 倍、スカラー版 NTT と比べて約 2.5 ～ 4.6 倍高速です。一方、長さ 60 前後の小規模入力や片側が極めて短い非対称入力では素朴な実装や任意法版の方が高速になる切り替え境界があります。
- 長さ $2^{23}$ を超える超大規模入力では単一素数 NTT が適用できないため任意法版を用います。適用可能なサイズでは単一素数版の方が約 3.3 倍高速です。
