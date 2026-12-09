# Convolution (mod 2^64)

$2^{64}$ を法とする畳み込みの結果を $O(n \log n)$ で求めます。

## convolution_mod_2_64

```cpp
template <typename T>
std::vector<T> convolution_mod_2_64(const std::vector<T>& a,
                                    const std::vector<T>& b);
```

数列 $a, b$ に対し、長さ $\lvert a \rvert + \lvert b \rvert - 1$ の数列 $c$ を $c_k = \left(\sum_{i + j = k} a_i b_j\right) \bmod 2^{64}$ として計算します。 $a$ または $b$ が空の場合は空の `std::vector` を返します。

### 制約

- $\lvert a \rvert + \lvert b \rvert - 1 \leq 2^{24}$
- `T` は `long long` または `unsigned long long`

### 計算量

- $n = \lvert a \rvert + \lvert b \rvert$ として $O(n \log n)$

## 使用例

```cpp
#include <iostream>
#include <vector>

#include "library3372/math/convolution_mod_2_64.hpp"

int main() {
  std::vector<unsigned long long> a = {10000000000000000000ULL, 1ULL};
  std::vector<unsigned long long> b = {2ULL, 3ULL};
  for (unsigned long long x : library3372::convolution_mod_2_64(a, b)) {
    std::cout << x << " ";  // 1553255926290448384 11553255926290448386 3
  }
  std::cout << "\n";

  return 0;
}
```

## ベンチマーク

- 中規模から 2 べき超・200 万規模、非対称な入力を含め、Radix-2 CRT 実装と比べて約 8.0 ～ 21 倍、スカラー版と比べて大規模入力で約 3.5 ～ 4.2 倍高速です。長さ 300 前後の境界では素朴法が高速になります。
