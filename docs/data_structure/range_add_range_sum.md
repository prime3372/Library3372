# Range Add Range Sum

長さ $n$ の数列 $a_0, a_1, \dots, a_{n-1}$ に対する区間加算と区間和取得を構築 $O(n)$ クエリあたり $O(\log n)$ で処理します。

## テンプレート引数

```cpp
template <typename T>
class RangeAddRangeSum;
```

数列の要素の型 `T` を指定します。

### 制約

- `T` は以下のいずれかの型である
  - `bool` を除く cv 修飾のない算術型
  - cv 修飾のない `StaticModInt` / `DynamicModInt`
  - この制約を再帰的に満たす型を要素とする `std::pair` / `std::tuple` / `std::array`

### 補足

- `std::pair` / `std::tuple` / `std::array` を指定した場合、加算は各要素ごとに行われます。
- `std::pair` / `std::tuple` / `std::array` は入れ子にできます。例えば `std::pair<int, std::pair<int, int>>` も指定できます。

## コンストラクタ

```cpp
RangeAddRangeSum::RangeAddRangeSum();                         // (1)
RangeAddRangeSum::RangeAddRangeSum(int n);                    // (2)
RangeAddRangeSum::RangeAddRangeSum(const std::vector<T>& a);  // (3)
```

- (1): 長さ $0$ の数列を構築します。
- (2): 長さ $n$ の数列を構築します。初期値はすべて `T{}` です。
- (3): 配列 `a` を初期値として長さ $n$ の数列を構築します。

### 制約

- (2): $n \geq 0$

### 計算量

- (1): $O(1)$
- (2), (3): $O(n)$

## add

```cpp
void RangeAddRangeSum::add(int p, const T& x);         // (1)
void RangeAddRangeSum::add(int l, int r, const T& x);  // (2)
```

- (1): $a_p$ に $x$ を加算します。
- (2): すべての $l \leq i < r$ について $a_i$ に $x$ を加算します。

`T` が整数型の場合、加算後の値が `T` の範囲を超えても $2^w$ を法として合同な値に更新されます。ここで $w$ は `T` のビット幅です。

### 制約

- (1): $0 \leq p < n$
- (2): $0 \leq l \leq r \leq n$

### 計算量

- $O(\log n)$

## set

```cpp
void RangeAddRangeSum::set(int p, const T& x);
```

$a_p$ の値を $x$ に変更します。

### 制約

- $0 \leq p < n$

### 計算量

- $O(\log n)$

## get

```cpp
T RangeAddRangeSum::get(int p) const;
```

$a_p$ を返します。

### 制約

- $0 \leq p < n$

### 計算量

- $O(\log n)$

## sum

```cpp
T RangeAddRangeSum::sum(int l, int r) const;
```

$a_l + a_{l+1} + \cdots + a_{r-1}$ を返します。 $l = r$ のときは `T{}` を返します。

`T` が整数型の場合、総和が `T` の範囲を超えても $2^w$ を法として合同な値が返ります。ここで $w$ は `T` のビット幅です。

### 制約

- $0 \leq l \leq r \leq n$

### 計算量

- $O(\log n)$

## max_right

```cpp
int RangeAddRangeSum::max_right(int l, const T& x) const;
```

以下の条件をすべて満たす整数 $r$ を返します。

- $l \leq r \leq n$
- 任意の $l < i \leq r$ について $a_l + a_{l+1} + \cdots + a_{i-1} \leq x$
- 任意の $r < i \leq n$ について $a_l + a_{l+1} + \cdots + a_{i-1} > x$

### 制約

- `T` は整数型
- $0 \leq l \leq n$
- $x \geq 0$
- 任意の $l \leq i < n$ について $a_i \geq 0$
- $a_l + a_{l+1} + \cdots + a_{n-1}$ がオーバーフローしない

### 計算量

- $O(\log n)$

## min_left

```cpp
int RangeAddRangeSum::min_left(int r, const T& x) const;
```

以下の条件をすべて満たす整数 $l$ を返します。

- $0 \leq l \leq r$
- 任意の $l \leq i < r$ について $a_i + a_{i+1} + \cdots + a_{r-1} \leq x$
- 任意の $0 \leq i < l$ について $a_i + a_{i+1} + \cdots + a_{r-1} > x$

### 制約

- `T` は整数型
- $0 \leq r \leq n$
- $x \geq 0$
- 任意の $0 \leq i < r$ について $a_i \geq 0$
- $a_0 + a_1 + \cdots + a_{r-1}$ がオーバーフローしない

### 計算量

- $O(\log n)$

## size

```cpp
int RangeAddRangeSum::size() const;
```

数列の長さ $n$ を返します。

### 計算量

- $O(1)$

## 使用例

```cpp
#include <iostream>
#include <vector>

#include "library3372/data_structure/range_add_range_sum.hpp"

int main() {
  std::vector<long long> a = {3, 1, 4, 1, 5};
  library3372::RangeAddRangeSum<long long> fw(a);

  fw.add(1, 4, 2);
  std::cout << fw.sum(0, 5) << "\n";  // 20
  std::cout << fw.sum(2, 2) << "\n";  // 0
  std::cout << fw.get(2) << "\n";     // 6

  fw.set(0, 10);
  std::cout << fw.sum(0, 3) << "\n";       // 19
  std::cout << fw.max_right(1, 10) << "\n";  // 3
  return 0;
}
```

## ベンチマーク

- 一点取得を多用する場合は、`get(p)` を用いる方が `sum(p, p + 1)` を用いるより約 1.3 ～ 1.4 倍高速です。
- 2 本の `FenwickTree` を組み合わせた場合と比べると、構築比重が極めて高い場合を除き全体で約 1.4 ～ 2.9 倍高速で、特に二分探索クエリを含む入力で差が広がります。
- `LazySegmentTree` と比べると、非 2 べき長や各種クエリ混合を含め全体で約 2.1 ～ 8.0 倍高速です。

## 関連項目

- [Fenwick Tree](https://github.com/prime3372/Library3372/blob/main/docs/data_structure/fenwick_tree.md)
- [Dual Fenwick Tree](https://github.com/prime3372/Library3372/blob/main/docs/data_structure/dual_fenwick_tree.md)
- [Lazy Segment Tree](https://github.com/prime3372/Library3372/blob/main/docs/data_structure/lazy_segment_tree.md)
- [Static Modint](https://github.com/prime3372/Library3372/blob/main/docs/math/static_modint.md)
- [Dynamic Modint](https://github.com/prime3372/Library3372/blob/main/docs/math/dynamic_modint.md)
