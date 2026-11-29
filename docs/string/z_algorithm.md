# Z Algorithm

文字列や配列の Z Array を計算する関数です。長さ $n$ の列に対し、各位置から始まる接尾辞と列全体の最長共通接頭辞の長さを $O(n)$ で計算します。

## z_algorithm

```cpp
std::vector<int> z_algorithm(std::string_view s);  // (1)

template <typename T>
std::vector<int> z_algorithm(const std::vector<T>& s);  // (2)

template <typename T, typename Eq>
std::vector<int> z_algorithm(const std::vector<T>& s, Eq eq);  // (3)
```

長さ $n$ の列 `s` に対する Z Array を長さ $n$ の `std::vector<int>` として返します。戻り値 `z` の各要素 `z[i]` は `s` と `s[i..]` の最長共通接頭辞の長さです。特に $n \geq 1$ のとき `z[0]` は $n$ になります。(3) では等価判定関数として `eq` を指定します。

### 制約

- $n < 2^{30}$
- (2): `operator==` または `operator<` により要素間の等価性を判定可能
- (3): `eq` は要素間の同値関係を定める二項述語

### 計算量

- $O(n)$

## 使用例

```cpp
#include <iostream>
#include <string>

#include "library3372/string/z_algorithm.hpp"

int main() {
  std::string s = "abacaba";
  for (int x : library3372::z_algorithm(s)) {
    std::cout << x << " ";
  }
  std::cout << "\n";
  // 7 0 1 0 3 0 1
  return 0;
}
```
