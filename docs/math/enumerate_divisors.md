# Enumerate Divisors

正の整数 $n$ のすべての正の約数を期待 $O(n^{1/4} + d(n))$ で列挙します。ここで $d(n)$ は $n$ の正の約数の個数です。

## enumerate_divisors

```cpp
constexpr std::vector<long long> enumerate_divisors(long long n);
```

正の整数 $n$ のすべての正の約数を昇順に格納した配列を返します。

### 制約

- $n \geq 1$

### 計算量

- 期待 $O(n^{1/4} + d(n))$

## 使用例

```cpp
#include <iostream>

#include "library3372/math/enumerate_divisors.hpp"

int main() {
  for (long long d : library3372::enumerate_divisors(12)) {
    std::cout << d << " ";  // 1 2 3 4 6 12
  }
  std::cout << "\n";
  return 0;
}
```

## 関連項目

- [Factorize](https://github.com/prime3372/Library3372/blob/main/docs/math/factorize.md)
