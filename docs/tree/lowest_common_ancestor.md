# Lowest Common Ancestor

森の各連結成分における最小共通祖先クエリを構築 $O(n)$ クエリあたり $O(1)$ で処理するクラスです。頂点間距離やレベル祖先などのクエリにも対応します。

## コンストラクタ

```cpp
LowestCommonAncestor::LowestCommonAncestor();       // (1)
LowestCommonAncestor::LowestCommonAncestor(int n);  // (2)
```

- (1): $0$ 頂点 $0$ 辺のグラフで初期化します。
- (2): $n$ 頂点 $0$ 辺のグラフで初期化します。

### 制約

- (2): $n \geq 0$

### 計算量

- (1): $O(1)$
- (2): $O(n)$

## add_edge

```cpp
void LowestCommonAncestor::add_edge(int u, int v);
```

頂点 $u$ と頂点 $v$ を結ぶ無向辺を追加します。

### 制約

- $0 \leq u < n$
- $0 \leq v < n$
- 辺を追加した後のグラフに閉路はない

### 計算量

- 償却 $O(1)$

## build

```cpp
void LowestCommonAncestor::build(int root);
```

頂点 $\mathrm{root}$ を根として $\mathrm{root}$ を含む連結成分を前処理します。

### 制約

- $0 \leq \mathrm{root} < n$

### 計算量

- 頂点 $\mathrm{root}$ を含む連結成分の頂点数を $k$ として $O(k)$

### 補足

- `build` 済みの連結成分に対して `add_edge` で辺を追加した場合、その連結成分に対して再度 `build` を呼ぶまで、その連結成分に属する頂点へのクエリは利用できません。

## lca

```cpp
int LowestCommonAncestor::lca(int u, int v) const;            // (1)
int LowestCommonAncestor::lca(int u, int v, int root) const;  // (2)
```

- (1): 頂点 $u$ と頂点 $v$ の最小共通祖先を返します。
- (2): 頂点 $\mathrm{root}$ を根とみなしたときの、頂点 $u$ と頂点 $v$ の最小共通祖先を返します。

### 制約

- $0 \leq u < n$
- $0 \leq v < n$
- (2): $0 \leq \mathrm{root} < n$
- 頂点 $u, v, \mathrm{root}$ は同じ連結成分に属する
- 頂点 $u, v, \mathrm{root}$ を含む連結成分は最新の状態で `build` 済みである

### 計算量

- $O(1)$

## dist

```cpp
int LowestCommonAncestor::dist(int u, int v) const;
```

頂点 $u$ と頂点 $v$ を結ぶ単純パスに含まれる辺数を返します。

### 制約

- $0 \leq u < n$
- $0 \leq v < n$
- 頂点 $u, v$ は同じ連結成分に属する
- 頂点 $u, v$ を含む連結成分は最新の状態で `build` 済みである

### 計算量

- $O(1)$

## up

```cpp
int LowestCommonAncestor::up(int v, int k) const;
```

頂点 $v$ から根に向かって $k$ 辺進んだ頂点を返します。 $k = 0$ のときは $v$ を返し、 $k$ が `depth(v)` より大きい場合は `-1` を返します。

### 制約

- $0 \leq v < n$
- $k \geq 0$
- 頂点 $v$ を含む連結成分は最新の状態で `build` 済みである

### 計算量

- $O(\log n)$

## jump

```cpp
int LowestCommonAncestor::jump(int u, int v, int k) const;
```

頂点 $u$ から頂点 $v$ へ向かう単純パス上で、 $u$ から $k$ 辺進んだ頂点を返します。 $k = 0$ のときは $u$ を返し、 $k$ が `dist(u, v)` より大きい場合は `-1` を返します。

### 制約

- $0 \leq u < n$
- $0 \leq v < n$
- $k \geq 0$
- 頂点 $u, v$ は同じ連結成分に属する
- 頂点 $u, v$ を含む連結成分は最新の状態で `build` 済みである

### 計算量

- $O(\log n)$

## parent

```cpp
int LowestCommonAncestor::parent(int v) const;
```

頂点 $v$ の親を返します。 $v$ が連結成分の根である場合は `-1` を返します。

### 制約

- $0 \leq v < n$
- 頂点 $v$ を含む連結成分は最新の状態で `build` 済みである

### 計算量

- $O(1)$

## depth

```cpp
int LowestCommonAncestor::depth(int v) const;
```

連結成分の根から頂点 $v$ までの辺数を返します。

### 制約

- $0 \leq v < n$
- 頂点 $v$ を含む連結成分は最新の状態で `build` 済みである

### 計算量

- $O(1)$

## is_ancestor

```cpp
bool LowestCommonAncestor::is_ancestor(int u, int v) const;
```

頂点 $u$ が頂点 $v$ の祖先であるかを返します。 $u = v$ のときは `true` を返します。

### 制約

- $0 \leq u < n$
- $0 \leq v < n$
- 頂点 $u, v$ は同じ連結成分に属する
- 頂点 $u, v$ を含む連結成分は最新の状態で `build` 済みである

### 計算量

- $O(1)$

## on_path

```cpp
bool LowestCommonAncestor::on_path(int u, int v, int w) const;
```

頂点 $u$ が頂点 $v, w$ を結ぶ単純パス上にあるかを返します。 $u = v$ または $u = w$ のときは `true` を返します。

### 制約

- $0 \leq u < n$
- $0 \leq v < n$
- $0 \leq w < n$
- 頂点 $u, v, w$ は同じ連結成分に属する
- 頂点 $u, v, w$ を含む連結成分は最新の状態で `build` 済みである

### 計算量

- $O(1)$

## 使用例

```cpp
#include <iostream>

#include "library3372/tree/lowest_common_ancestor.hpp"

int main() {
  library3372::LowestCommonAncestor lca(5);
  lca.add_edge(0, 1);
  lca.add_edge(0, 2);
  lca.add_edge(1, 3);
  lca.add_edge(1, 4);
  lca.build(0);

  std::cout << lca.lca(3, 4) << "\n";      // 1
  std::cout << lca.lca(3, 4, 3) << "\n";   // 3
  std::cout << lca.dist(3, 2) << "\n";     // 3
  std::cout << lca.jump(3, 2, 2) << "\n";  // 0
  std::cout << lca.up(3, 2) << "\n";       // 0
  return 0;
}
```

## ベンチマーク

- `root` が `build` で指定した根と一致する場合、`lca(u, v)` を用いる方が任意根の `lca(u, v, root)` より全体として高速に動作します。
- 祖先判定を多用する場合は、`is_ancestor(u, v)` を用いる方が `lca(u, v) == u` で判定するより全体で約 1.30 倍高速です。一方、`on_path(u, v, w)` は距離の和の等号判定と全体としてほぼ同等の速度です。
- 同じクエリ $O(1)$ の Euler Tour + Sparse Table や標準的な Schieber-Vishkin 系実装と比べ、ランダム木・二分木・パスグラフ・毛虫グラフ・スターグラフのすべてで全体で約 1.46 ～ 4.1 倍高速です。
- クエリ計算量が $O(\log n)$ の実装に対しても、木の形状やクエリ種別によっては定数倍の違いで逆転する場合があります。要素数 $5 \times 10^5$ 規模でも、パスグラフでは HL 分解の方が高速になり、スターグラフや `up` クエリ中心の入力では Binary Lifting の方が高速になります。
