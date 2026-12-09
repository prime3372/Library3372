# Enumerate Primes Range

指定された半開区間 $[l, r)$ に含まれるすべての素数を昇順に列挙します。

## enumerate_primes_range

```cpp
constexpr std::vector<long long> enumerate_primes_range(long long l,
                                                        long long r);
```

半開区間 $[l, r)$ に含まれるすべての素数を昇順に格納した配列を返します。

### 制約

- $0 \leq l \leq r$

### 計算量

- 時間 $O(\min((r - l + \sqrt{r}) \log \log r, (r - l) \log r))$ 空間 $O(\min((r - l + \sqrt{r}) / \log r, r - l))$

## 使用例

```cpp
#include <iostream>

#include "library3372/math/enumerate_primes_range.hpp"

int main() {
  for (long long p : library3372::enumerate_primes_range(10, 20)) {
    std::cout << p << " ";  // 11 13 17 19
  }
  std::cout << "\n";
  return 0;
}
```

## ベンチマーク

- $0$ からの列挙では `enumerate_primes` の方が高速です。一方、 $10^{16}$ 付近以上かつ区間幅が狭い入力では、各要素に `is_prime` を呼び出す場合と比べて約 2.3 倍以上高速に動作します。

## 関連項目

- [Enumerate Primes](https://github.com/prime3372/Library3372/blob/main/docs/math/enumerate_primes.md)
- [Is Prime](https://github.com/prime3372/Library3372/blob/main/docs/math/is_prime.md)
