# Dual Fenwick Tree

長さ $n$ の数列 $a_0, a_1, \dots, a_{n-1}$ に対する区間加算と一点取得を構築 $O(n)$ クエリあたり $O(\log n)$ で処理します。

## テンプレート引数

```cpp
template <typename T>
class DualFenwickTree;
```

数列の要素の型 `T` を指定します。

### 制約

- `T` は以下のいずれかの型である
  - `bool` を除く cv 修飾のない算術型
  - cv 修飾のない `StaticModint` / `DynamicModint`
  - この制約を再帰的に満たす型を要素とする `std::pair` / `std::tuple` / `std::array`

### 補足

- `std::pair` / `std::tuple` / `std::array` を指定した場合、加算は各要素ごとに行われます。
- `std::pair` / `std::tuple` / `std::array` は入れ子にできます。例えば `std::pair<int, std::pair<int, int>>` も指定できます。

## コンストラクタ

```cpp
DualFenwickTree::DualFenwickTree();                         // (1)
DualFenwickTree::DualFenwickTree(int n);                    // (2)
DualFenwickTree::DualFenwickTree(const std::vector<T>& a);  // (3)
```

- (1): 長さ $0$ の数列を構築します。
- (2): 長さ $n$ の数列を構築します。初期値はすべて `T{}` です。
- (3): 配列 `a` を初期値として長さ $n$ の数列を構築します。

### 制約

- (2): $0 \leq n < 2^{30}$
- (3): $\lvert a \rvert < 2^{30}$

### 計算量

- (1): $O(1)$
- (2), (3): $O(n)$

## add

```cpp
void DualFenwickTree::add(int p, const T& x);         // (1)
void DualFenwickTree::add(int l, int r, const T& x);  // (2)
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
void DualFenwickTree::set(int p, const T& x);
```

$a_p$ の値を $x$ に変更します。

### 制約

- $0 \leq p < n$

### 計算量

- $O(\log n)$

## get

```cpp
T DualFenwickTree::get(int p) const;
```

$a_p$ を返します。

### 制約

- $0 \leq p < n$

### 計算量

- $O(\log n)$

## size

```cpp
int DualFenwickTree::size() const;
```

数列の長さ $n$ を返します。

### 計算量

- $O(1)$

## 使用例

```cpp
#include <iostream>
#include <vector>

#include "library3372/data_structure/dual_fenwick_tree.hpp"

int main() {
  std::vector<long long> a = {3, 1, 4, 1, 5};
  library3372::DualFenwickTree<long long> fw(a);

  fw.add(1, 4, 2);
  std::cout << fw.get(2) << "\n";  // 6
  std::cout << fw.get(4) << "\n";  // 5

  fw.set(0, 10);
  std::cout << fw.get(0) << "\n";  // 10
  return 0;
}
```

## ベンチマーク

- 差分配列に `FenwickTree` を適用した場合と比べて全体で約 1.19 ～ 2.0 倍高速です。
- 区間加算と一点取得に特化しているため、同じ処理を行う `RangeAddRangeSum` と比べて全体で約 1.28 ～ 2.0 倍、`LazySegmentTree` と比べて全体で約 2.7 ～ 8.6 倍高速です。特に非 2 べき長の敵対的入力で `LazySegmentTree` との差が広がります。

## 関連項目

- [Fenwick Tree](https://github.com/prime3372/Library3372/blob/main/docs/data_structure/fenwick_tree.md)
- [Range Add Range Sum](https://github.com/prime3372/Library3372/blob/main/docs/data_structure/range_add_range_sum.md)
- [Lazy Segment Tree](https://github.com/prime3372/Library3372/blob/main/docs/data_structure/lazy_segment_tree.md)
- [Static Modint](https://github.com/prime3372/Library3372/blob/main/docs/math/static_modint.md)
- [Dynamic Modint](https://github.com/prime3372/Library3372/blob/main/docs/math/dynamic_modint.md)
