# Factorize

正の整数 $n$ を期待 $O(n^{1/4})$ で素因数分解します。

## factorize

```cpp
std::vector<std::pair<long long, int>> factorize(long long n);
```

正の整数 $n$ を素因数分解し、素因数と指数のペアを素因数の昇順で格納した配列を返します。 $n = 1$ のときは空配列を返します。

### 制約

- $n \geq 1$

### 計算量

- 期待 $O(n^{1/4})$

## 使用例

```cpp
#include <iostream>

#include "library3372/math/factorize.hpp"

int main() {
  for (auto [p, e] : library3372::factorize(12)) {
    std::cout << p << " " << e << "\n";
  }
  // 2 2
  // 3 1
  std::cout << "\n";
  return 0;
}
```

## ベンチマーク

- 32 bit・64 bit のランダム数や奇数・素数・半素数、スムーズ数、カーマイケル数・素数べきを含む全入力で、`__int128` 乗算を用いる一般的な Pollard's rho 実装と比べて約 1.02 ～ 3.67 倍、単一乗算版と比べて約 1.05 ～ 9.9 倍高速です。特に 32 bit 素数や半素数で大きな差が出ます。
