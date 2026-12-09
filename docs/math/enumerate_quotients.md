# Enumerate Quotients

非負整数 $n$ に対して $\lfloor n / x \rfloor$ がとり得るすべての値とその値に対応する $x$ の範囲を $O(\sqrt{n})$ で列挙します。

## enumerate_quotients

```cpp
constexpr std::vector<std::array<long long, 3>> enumerate_quotients(
    long long n);
```

$1 \leq x \leq n$ における $\lfloor n / x \rfloor$ のとり得るすべての値 $q$ と $\lfloor n / x \rfloor = q$ となる半開区間 $[l, r)$ の組 $(q, l, r)$ を $q$ の昇順で格納した配列を返します。 $n = 0$ のときは空配列を返します。

### 制約

- $0 \leq n \leq 2^{63} - 2$

### 計算量

- $O(\sqrt{n})$

## 使用例

```cpp
#include <iostream>

#include "library3372/math/enumerate_quotients.hpp"

int main() {
  for (auto [q, l, r] : library3372::enumerate_quotients(6)) {
    std::cout << q << ": [" << l << ", " << r << ")\n";
  }
  // 1: [4, 7)
  // 2: [3, 4)
  // 3: [2, 3)
  // 6: [1, 2)
  return 0;
}
```

## ベンチマーク

- $n \geq 2^{32}$ のときは 32 bit 未満の入力と比べて定数倍が約 1.1 ～ 1.3 倍悪化します。
- 32 bit・64 bit 混合入力や 64 bit 単一入力、平方数とその前後の入力を含め、64 bit 除算をそのまま行う単純な実装と比べて約 1.44 ～ 2.7 倍高速です。
