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

## 関連項目

- [Factorize](https://github.com/prime3372/Library3372/blob/main/docs/math/factorize.md)
- [Is Prime](https://github.com/prime3372/Library3372/blob/main/docs/math/is_prime.md)
