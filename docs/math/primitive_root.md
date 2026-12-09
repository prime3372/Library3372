# Primitive Root

素数 $p$ の最小の原始根を求めます。

## primitive_root

```cpp
constexpr long long primitive_root(long long p);
```

素数 $p$ の最小の原始根 $g$ を返します。

### 制約

- $p$ は素数

### 計算量

- 期待 $O(p^{1/4} + g \log^2 p)$

## 使用例

```cpp
#include <iostream>

#include "library3372/math/primitive_root.hpp"

int main() {
  std::cout << library3372::primitive_root(2) << "\n";           // 1
  std::cout << library3372::primitive_root(998244353) << "\n";   // 3
  std::cout << library3372::primitive_root(1000000007) << "\n";  // 5
  return 0;
}
```

## ベンチマーク

- 32 bit・64 bit 素数、 $p - 1$ が半素数の入力、最小原始根が大きく素因数が多い入力を含め、`__int128` 剰余乗算による素朴な実装と比べて約 1.02 ～ 1.36 倍高速です。
- $P_i \leq 10^6$ の小素数のみを入力とする場合は、定数倍の軽さから試し割りで $p - 1$ を分解する実装の方が約 1.19 倍高速になります。
