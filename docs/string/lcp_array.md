# LCP Array

文字列や配列の LCP Array を計算する関数です。長さ $n$ の列に対し、Suffix Array 上で隣接する接尾辞の最長共通接頭辞の長さを $O(n)$ または $O(n \log n)$ で計算します。

## lcp_array

```cpp
std::vector<int> lcp_array(std::string_view s);                    // (1)
std::vector<int> lcp_array(const std::vector<int>& s, int upper);  // (2)

template <typename T>
std::vector<int> lcp_array(const std::vector<T>& s);  // (3)

template <typename T, typename Compare>
std::vector<int> lcp_array(const std::vector<T>& s, Compare compare);  // (4)
```

長さ $n$ の列 `s` に対する LCP Array を長さ $\max(n - 1, 0)$ の `std::vector<int>` として返します。`s` の Suffix Array を `sa` とするとき、戻り値の各要素 `lcp[i]` は `s[sa[i]..n)` と `s[sa[i + 1]..n)` の最長共通接頭辞の長さです。(3) では `!(a < b) && !(b < a)` により要素の一致を判定します。(4) では比較関数として `compare` を指定し、`!compare(a, b) && !compare(b, a)` により要素の一致を判定します。

### 制約

- $n < 2^{30}$
- (2): $\mathrm{upper} \geq 0$ かつ $0 \leq s_i \leq \mathrm{upper}$
- (3): `operator<` は要素間の狭義弱順序を定める二項述語
- (4): `compare` は要素間の狭義弱順序を定める二項述語

### 計算量

- (1): $O(n)$
- (2): $O(n + \mathrm{upper})$
- (3): `T` が整数型の場合は $O(n)$、そうでない場合は $O(n \log n)$
- (4): $O(n \log n)$

## lcp_array_from_sa

```cpp
std::vector<int> lcp_array_from_sa(std::string_view s,
                                   const std::vector<int>& sa);  // (1)

template <typename T>
std::vector<int> lcp_array_from_sa(const std::vector<T>& s,
                                   const std::vector<int>& sa);  // (2)

template <typename T, typename Compare>
std::vector<int> lcp_array_from_sa(const std::vector<T>& s,
                                   const std::vector<int>& sa,
                                   Compare compare);  // (3)
```

長さ $n$ の列 `s` とその Suffix Array `sa` から LCP Array を構築します。(2) では `!(a < b) && !(b < a)` により要素の一致を判定します。(3) では比較関数として `compare` を指定し、`!compare(a, b) && !compare(b, a)` により要素の一致を判定します。

`sa` は $n$ を含んではいけないことに注意してください。

### 制約

- $n < 2^{30}$
- `sa` は `s` の Suffix Array
- (2): `operator<` は要素間の狭義弱順序を定める二項述語
- (3): `compare` は要素間の狭義弱順序を定める二項述語

### 計算量

- $O(n)$

## 使用例

```cpp
#include <iostream>
#include <string>
#include <vector>

#include "library3372/string/lcp_array.hpp"
#include "library3372/string/suffix_array.hpp"

int main() {
  std::string s = "mississippi";
  for (int x : library3372::lcp_array(s)) {
    std::cout << x << " ";  // 1 1 4 0 0 1 0 2 1 3
  }
  std::cout << "\n";

  std::vector<int> sa = library3372::suffix_array(s);
  for (int x : library3372::lcp_array_from_sa(s, sa)) {
    std::cout << x << " ";  // 1 1 4 0 0 1 0 2 1 3
  }
  std::cout << "\n";
  return 0;
}
```

## ベンチマーク

- Suffix Array をすでに持っている場合は、`lcp_array_from_sa` を用いる方が `lcp_array` より全体で約 1.33 ～ 3.65 倍高速です。
- `std::string` 版は `std::vector<int>` 版より大規模なランダム列で約 1.05 ～ 1.10 倍高速になります。小規模入力や構造的な列ではほぼ同等です。

## 関連項目

- [Suffix Array](https://github.com/prime3372/Library3372/blob/main/docs/string/suffix_array.md)
- [Rolling Hash](https://github.com/prime3372/Library3372/blob/main/docs/string/rolling_hash.md)
- [Z Algorithm](https://github.com/prime3372/Library3372/blob/main/docs/string/z_algorithm.md)
