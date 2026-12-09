# Convolution (mod 2^32)

$2^{32}$ を法とする畳み込みの結果を $O(n \log n)$ で求めます。

## convolution_mod_2_32

```cpp
template <typename T>
std::vector<T> convolution_mod_2_32(const std::vector<T>& a,
                                    const std::vector<T>& b);
```

数列 $a, b$ に対し、長さ $\lvert a \rvert + \lvert b \rvert - 1$ の数列 $c$ を $c_k \equiv \sum_{i + j = k} a_i b_j \pmod{2^{32}}$ となる `T` の値として計算します。`T` が `unsigned int` のときは $0$ 以上 $2^{32}$ 未満、`int` のときは $-2^{31}$ 以上 $2^{31}$ 未満の値を返します。 $a$ または $b$ が空の場合は空の `std::vector` を返します。

### 制約

- $\lvert a \rvert + \lvert b \rvert - 1 \leq 2^{24}$
- `T` は `int` または `unsigned int`

### 計算量

- $n = \lvert a \rvert + \lvert b \rvert$ として $O(n \log n)$

## 使用例

```cpp
#include <iostream>
#include <vector>

#include "library3372/math/convolution_mod_2_32.hpp"

int main() {
  std::vector<unsigned int> a = {1000000000U, 2000000000U};
  std::vector<unsigned int> b = {3U, 4U};
  for (unsigned int x : library3372::convolution_mod_2_32(a, b)) {
    std::cout << x << " ";  // 3000000000 1410065408 3705032704
  }
  std::cout << "\n";

  return 0;
}
```

## 関連項目

- [Convolution (mod 2^64)](https://github.com/prime3372/Library3372/blob/main/docs/math/convolution_mod_2_64.md)
- [Convolution](https://github.com/prime3372/Library3372/blob/main/docs/math/convolution.md)
- [Convolution Arbitrary Mod](https://github.com/prime3372/Library3372/blob/main/docs/math/convolution_arbitrary_mod.md)
- [Convolution (long long)](https://github.com/prime3372/Library3372/blob/main/docs/math/convolution_ll.md)
