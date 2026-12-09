# Is Prime

整数が素数であるかを判定します。64 bit 符号付き整数全体に対して正確な判定を $O(\log n)$ で行えます。

## is_prime

```cpp
constexpr bool is_prime(long long n);
```

整数 $n$ が素数であれば `true` を、そうでなければ `false` を返します。

### 計算量

- $O(\log n)$

## 使用例

```cpp
#include <iostream>

#include "library3372/math/is_prime.hpp"

int main() {
  std::cout << library3372::is_prime(1) << "\n";                      // 0
  std::cout << library3372::is_prime(2) << "\n";                      // 1
  std::cout << library3372::is_prime(561) << "\n";                    // 0
  std::cout << library3372::is_prime(998244353) << "\n";              // 1
  std::cout << library3372::is_prime(2305843009213693951LL) << "\n";  // 1
  return 0;
}
```

## ベンチマーク

- $n \geq 4759123141$ のときは 32 bit 境界未満と比べて定数倍が悪化し、素数に対する 1 クエリあたりの時間は約 4.3 倍になります。

## 関連項目

- [Factorize](https://github.com/prime3372/Library3372/blob/main/docs/math/factorize.md)
- [Enumerate Primes](https://github.com/prime3372/Library3372/blob/main/docs/math/enumerate_primes.md)
- [Enumerate Primes Range](https://github.com/prime3372/Library3372/blob/main/docs/math/enumerate_primes_range.md)
