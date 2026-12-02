# Heavy-Light Decomposition

森の HLD (Heavy-Light Decomposition) を $O(n)$ で構築し、部分木やパスに対応する半開区間を列挙するクラスです。

## コンストラクタ

```cpp
HeavyLightDecomposition::HeavyLightDecomposition();       // (1)
HeavyLightDecomposition::HeavyLightDecomposition(int n);  // (2)
```

- (1): $0$ 頂点 $0$ 辺のグラフで初期化します。
- (2): $n$ 頂点 $0$ 辺のグラフで初期化します。

### 制約

- (2): $n \geq 0$

### 計算量

- $O(1)$

## add_edge

```cpp
int HeavyLightDecomposition::add_edge(int u, int v);
```

頂点 `u` と頂点 `v` を結ぶ無向辺を追加し、その辺の番号を返します。辺の番号は追加順に $0$ から割り当てられます。

### 制約

- $0 \leq u < n$
- $0 \leq v < n$
- 辺を追加後のグラフに閉路はない

### 計算量

- 償却 $O(1)$

## build

```cpp
void HeavyLightDecomposition::build();          // (1)
void HeavyLightDecomposition::build(int root);  // (2)
```

- (1): 森全体の各連結成分を、成分内のいずれかの頂点を根として分解します。
- (2): 頂点 `root` を含む連結成分のみを、`root` を根として分解します。

訪問対象の頂点数を $k$ とすると、訪問された各頂点には $0$ 以上 $k$ 未満の番号が割り当てられます。

### 制約

- 現在のグラフは森
- (2): $0 \leq \mathrm{root} < n$

### 計算量

- $O(n)$

## idx

```cpp
int HeavyLightDecomposition::idx(int v) const;
```

頂点 `v` に割り当てられた HLD 上の番号を返します。

### 制約

- `build` を 1 回以上呼んでいて、直前に `build` を呼んでから `add_edge` を呼んでいない
- $0 \leq v < n$
- 頂点 `v` が直近の `build` で訪問されている

### 計算量

- $O(1)$

## vertex

```cpp
int HeavyLightDecomposition::vertex(int i) const;
```

HLD 上で番号 `i` が割り当てられている頂点を返します。

### 制約

- `build` を 1 回以上呼んでいて、直前に `build` を呼んでから `add_edge` を呼んでいない
- 直近の `build` で訪問された頂点数を $k$ として $0 \leq i < k$

### 計算量

- $O(1)$

## edge_idx

```cpp
int HeavyLightDecomposition::edge_idx(int i) const;
```

辺 `i` に対応する HLD 上の番号を返します。各辺は根から遠い端点に割り当てられた番号と対応します。

### 制約

- `build` を 1 回以上呼んでいて、直前に `build` を呼んでから `add_edge` を呼んでいない
- 辺の数を $m$ として $0 \leq i < m$
- 辺 `i` の端点が直近の `build` で訪問されている

### 計算量

- $O(1)$

## parent

```cpp
int HeavyLightDecomposition::parent(int v) const;
```

頂点 `v` の親を返します。`v` が連結成分の根である場合は `-1` を返します。

### 制約

- `build` を 1 回以上呼んでいて、直前に `build` を呼んでから `add_edge` を呼んでいない
- $0 \leq v < n$
- 頂点 `v` が直近の `build` で訪問されている

### 計算量

- $O(1)$

## head

```cpp
int HeavyLightDecomposition::head(int v) const;
```

頂点 `v` が属する heavy path のうち、最も根に近い頂点の番号を返します。

### 制約

- `build` を 1 回以上呼んでいて、直前に `build` を呼んでから `add_edge` を呼んでいない
- $0 \leq v < n$
- 頂点 `v` が直近の `build` で訪問されている

### 計算量

- $O(1)$

## head_parent

```cpp
int HeavyLightDecomposition::head_parent(int v) const;
```

`head(v)` の親を返します。`head(v)` が連結成分の根である場合は `-1` を返します。

### 制約

- `build` を 1 回以上呼んでいて、直前に `build` を呼んでから `add_edge` を呼んでいない
- $0 \leq v < n$
- 頂点 `v` が直近の `build` で訪問されている

### 計算量

- $O(1)$

## subtree

```cpp
std::pair<int, int> HeavyLightDecomposition::subtree(int v) const;
```

頂点 `v` を根とする部分木に含まれる全頂点に対応する半開区間 `[l, r)` を返します。

### 制約

- `build` を 1 回以上呼んでいて、直前に `build` を呼んでから `add_edge` を呼んでいない
- $0 \leq v < n$
- 頂点 `v` が直近の `build` で訪問されている

### 計算量

- $O(1)$

## path_vertex

```cpp
template <typename F>
void HeavyLightDecomposition::path_vertex(int u, int v, F f) const;
```

頂点 `u` から頂点 `v` への単純パスに含まれる全頂点を覆う半開区間列に分解し、`u` から `v` へ向かう順にコールバック関数 `f` を呼び出します。`f` が呼び出される回数は $O(\log n)$ 回であり、各回で渡される区間は互いに素です。

`f` は次のいずれかの形式で呼び出し可能である必要があります。なお、$k$ は直近の `build` で訪問された頂点数です。

- `f(l, r)`: $0 \leq l < r \leq k$ を満たす半開区間 `[l, r)` を渡します。
- `f(l, r, rev)`: 半開区間 `[l, r)` に加え、区間を逆向きに辿るかを表す真偽値 `rev` を渡します。`rev` が `true` のときは $r - 1$ から $l$ への順、`false` のときは $l$ から $r - 1$ への順が `u` から `v` へのパス順に対応します。

### 制約

- `build` を 1 回以上呼んでいて、最後に `build` を呼んでから `add_edge` を呼んでいない
- $0 \leq u < n$
- $0 \leq v < n$
- 頂点 `u` と頂点 `v` が直近の `build` で訪問されており、同じ連結成分に属する
- `f` は `f(int, int)` または `f(int, int, bool)` の形で呼び出し可能

### 計算量

- $O(\log n)$

## path_edge

```cpp
template <typename F>
void HeavyLightDecomposition::path_edge(int u, int v, F f) const;
```

頂点 `u` から頂点 `v` への単純パスに含まれる全辺を覆う半開区間列に分解し、`u` から `v` へ向かう順にコールバック関数 `f` を呼び出します。`f` が呼び出される回数は $O(\log n)$ 回であり、各回で渡される区間は互いに素です。

`f` の呼び出し形式は `path_vertex` と同じです。

### 制約

- `build` を 1 回以上呼んでいて、最後に `build` を呼んでから `add_edge` を呼んでいない
- $0 \leq u < n$
- $0 \leq v < n$
- 頂点 `u` と頂点 `v` が直近の `build` で訪問されており、同じ連結成分に属する
- `f` は `f(int, int)` または `f(int, int, bool)` の形で呼び出し可能

### 計算量

- $O(\log n)$

## size

```cpp
int HeavyLightDecomposition::size() const;
```

頂点数 $n$ を返します。

### 計算量

- $O(1)$

## 使用例

```cpp
#include <iostream>
#include <vector>

#include "library3372/data_structure/fenwick_tree.hpp"
#include "library3372/tree/heavy_light_decomposition.hpp"

int main() {
  int n = 5;
  library3372::HeavyLightDecomposition hld(n);
  hld.add_edge(0, 1);
  hld.add_edge(0, 2);
  hld.add_edge(1, 3);
  hld.add_edge(1, 4);
  hld.build(0);

  std::vector<long long> a = {10, 20, 30, 40, 50};
  library3372::FenwickTree<long long> ft(n);
  for (int v = 0; v < n; ++v) {
    ft.add(hld.idx(v), a[v]);
  }

  long long path_sum = 0;
  hld.path_vertex(3, 2, [&](int l, int r) { path_sum += ft.sum(l, r); });
  std::cout << path_sum << "\n";  // 100

  auto [sl, sr] = hld.subtree(1);
  std::cout << ft.sum(sl, sr) << "\n";  // 110
  return 0;
}
```
