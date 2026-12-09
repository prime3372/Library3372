# Convolution (mod 2^64)

$2^{64}$ を法とする畳み込みの結果を $O(n \log n)$ で求めます。

## convolution_mod_2_64

```cpp
template <typename T>
std::vector<T> convolution_mod_2_64(const std::vector<T>& a,
                                    const std::vector<T>& b);
```

数列 $a, b$ に対し、長さ $\lvert a \rvert + \lvert b \rvert - 1$ の数列 $c$ を $c_k \equiv \sum_{i + j = k} a_i b_j \pmod{2^{64}}$ となる `T` の値として計算します。`T` が `unsigned long long` のときは $0$ 以上 $2^{64}$ 未満、`long long` のときは $-2^{63}$ 以上 $2^{63}$ 未満の値を返します。 $a$ または $b$ が空の場合は空の `std::vector` を返します。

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

## 関連項目

- [Convolution (mod 2^32)](https://github.com/prime3372/Library3372/blob/main/docs/math/convolution_mod_2_32.md)
- [Convolution Arbitrary Mod](https://github.com/prime3372/Library3372/blob/main/docs/math/convolution_arbitrary_mod.md)
- [Convolution (long long)](https://github.com/prime3372/Library3372/blob/main/docs/math/convolution_ll.md)
