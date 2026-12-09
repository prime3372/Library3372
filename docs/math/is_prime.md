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
- 12 個の底を常に試す通常の Miller-Rabin 法や `__int128` 版と比べて、32 bit・64 bit の素数や半素数、擬素数、 $n - 1$ が $2$ で多く割り切れる入力を含め最大約 3.83 倍高速です。
- 小さな素数での試し割りを事前に行う実装は、ランダムな合成数が多い入力では約 1.6 ～ 2.0 倍高速になりますが、素数のみを入力とする場合は本ライブラリの方がやや高速になります。
