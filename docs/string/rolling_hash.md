# Rolling Hash

長さ $n$ の列に対し、任意の連続部分列のハッシュ値を構築 $O(n)$ クエリあたり $O(1)$ で求めます。ハッシュ値は $\mathrm{mod} = 2^{61} - 1$ を法として計算されます。

## hash

```cpp
static unsigned long long RollingHash::hash(std::string_view s);  // (1)

template <typename T>
static unsigned long long RollingHash::hash(const std::vector<T>& s);  // (2)
```

列 $s$ 全体のハッシュ値を返します。戻り値は $0$ 以上 $2^{61} - 1$ 未満の整数であり、 $s$ が空のときは $0$ を返します。

### 制約

- (2): `T` は整数型

### 計算量

- 時間 $O(\lvert s \rvert)$ 空間 $O(1)$

### 補足

- 異なる要素型であっても、数学的な整数値が等しい列からは同じハッシュ値が得られます。
- 実行時乱数を使っているため、プログラムを実行するたびにハッシュ値が変わります。
- `std::string_view` や `std::vector<char>` の各文字は `signed char` に変換されます。
- 長さがそれぞれ $L_1, L_2$ である異なる 2 つの列のハッシュ値が一致する確率は $O(\max(L_1, L_2) / \mathrm{mod})$ です。

## コンストラクタ

```cpp
RollingHash::RollingHash();                        // (1)
RollingHash::RollingHash(std::string_view s);      // (2)

template <typename T>
RollingHash::RollingHash(const std::vector<T>& s); // (3)
```

- (1): 長さ $0$ の列として初期化します。
- (2), (3): 列 $s$ の前処理を行い初期化します。

### 制約

- $n < 2^{30}$
- (3): `T` は整数型

### 計算量

- (1): $O(1)$
- (2), (3): $O(n)$

## size

```cpp
int RollingHash::size() const;
```

列の長さ $n$ を返します。

### 計算量

- $O(1)$

## get

```cpp
unsigned long long RollingHash::get(int l, int r) const;
```

連続部分列 `s[l..r)` のハッシュ値を返します。`hash` と同じハッシュ値が得られます。

### 制約

- $0 \leq l \leq r \leq n$

### 計算量

- $O(1)$

## same

```cpp
bool RollingHash::same(int l1, int r1, int l2, int r2) const;  // (1)
bool RollingHash::same(const RollingHash& other, int l1, int r1, int l2,
                       int r2) const;                          // (2)
```

- (1): `s[l1..r1)` と `s[l2..r2)` が一致するかを返します。
- (2): 自身の連続部分列 `s[l1..r1)` と `other` の連続部分列 `other[l2..r2)` が一致するかを返します。

### 制約

- $0 \leq l_1 \leq r_1 \leq n$
- (1): $0 \leq l_2 \leq r_2 \leq n$
- (2): `other` の長さを $m$ として $0 \leq l_2 \leq r_2 \leq m$

### 計算量

- $O(1)$

### 補足

- $r_1 - l_1 = r_2 - l_2$ のとき、ハッシュ衝突により誤って `true` が返る確率は $L = r_1 - l_1$ として $O(L / \mathrm{mod})$ です。

## lcp

```cpp
int RollingHash::lcp(int l1, int r1, int l2, int r2) const;  // (1)
int RollingHash::lcp(const RollingHash& other, int l1, int r1, int l2,
                     int r2) const;                          // (2)
```

- (1): `s[l1..r1)` と `s[l2..r2)` の最長共通接頭辞の長さを返します。
- (2): 自身の連続部分列 `s[l1..r1)` と `other` の連続部分列 `other[l2..r2)` の最長共通接頭辞の長さを返します。

### 制約

- $0 \leq l_1 \leq r_1 \leq n$
- (1): $0 \leq l_2 \leq r_2 \leq n$
- (2): `other` の長さを $m$ として $0 \leq l_2 \leq r_2 \leq m$

### 計算量

- $L = \min(r_1 - l_1, r_2 - l_2)$ として $O(\log L)$

### 補足

- ハッシュ衝突によって実際の共通接頭辞より長い値が返る確率は $O(L \log L / \mathrm{mod})$ です。

## 使用例

```cpp
#include <iostream>
#include <string>

#include "library3372/string/rolling_hash.hpp"

int main() {
  std::string s = "abracadabra";
  std::string t = "cadabraabra";
  library3372::RollingHash rhs(s);
  library3372::RollingHash rht(t);

  std::cout << (rhs.get(0, 4) == rht.get(7, 11)) << "\n";  // 1
  std::cout << (rhs.get(0, 4) == rht.get(0, 4)) << "\n";   // 0
  std::cout << (rhs.get(4, 11) ==
                library3372::RollingHash::hash("cadabra"))
            << "\n";                                       // 1
  std::cout << rhs.same(rht, 0, 4, 7, 11) << "\n";         // 1

  std::cout << rhs.lcp(0, 11, 7, 11) << "\n";              // 4
  std::cout << rhs.lcp(rht, 4, 11, 0, 7) << "\n";          // 7
  return 0;
}
```

## ベンチマーク

- 列全体のハッシュ値のみが必要な場合は、短い列が多数の場合から長い列が少数の場合まで、`RollingHash::hash` を用いる方がコンストラクタで構築して `get` を呼ぶより全体で約 1.24 ～ 1.84 倍高速です。
- `same` と `get` を 2 回呼び出して比較する方法の実行時間は、一致判定のみの入力や全要素同一列を含め全体としてほぼ同等です。
- `suffix_array` + `lcp_array_from_sa` + `DisjointSparseTable` の組み合わせ（前計算 $O(n \log n)$ / クエリ $O(1)$）と比べると、一般的なランダム列では前計算の軽さから本ライブラリが高速ですが、LCP が非常に長いほぼ一致する列ではクエリ計算量の違いから Suffix Array ベースの方が高速になります。

## 関連項目

- [Z Algorithm](https://github.com/prime3372/Library3372/blob/main/docs/string/z_algorithm.md)
- [Suffix Array](https://github.com/prime3372/Library3372/blob/main/docs/string/suffix_array.md)
- [LCP Array](https://github.com/prime3372/Library3372/blob/main/docs/string/lcp_array.md)
