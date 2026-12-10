# Heavy-Light Decomposition

森の各連結成分の HLD を $O(n)$ で構築し、部分木に対応する半開区間を $O(1)$ で、パスに対応する $O(\log n)$ 個の半開区間を $O(\log n)$ で列挙するクラスです。Segment Tree や Fenwick Tree などの区間クエリを扱うデータ構造と併用することで、パスクエリや部分木クエリを処理できます。

## コンストラクタ

```cpp
HeavyLightDecomposition::HeavyLightDecomposition();       // (1)
HeavyLightDecomposition::HeavyLightDecomposition(int n);  // (2)
```

- (1): $0$ 頂点 $0$ 辺のグラフで初期化します。
- (2): $n$ 頂点 $0$ 辺のグラフで初期化します。

### 制約

- (2): $0 \leq n \leq 2^{30}$

### 計算量

- (1): $O(1)$
- (2): $O(n)$

## add_edge

```cpp
int HeavyLightDecomposition::add_edge(int u, int v);
```

頂点 $u$ と頂点 $v$ を結ぶ無向辺を追加し、その辺の番号を返します。辺の番号は追加順に $0$ から割り当てられます。

### 制約

- $0 \leq u < n$
- $0 \leq v < n$
- 辺を追加した後のグラフに閉路はない
- 頂点 $u, v$ は `build` 済みでない

### 計算量

- 償却 $O(1)$

## build

```cpp
void HeavyLightDecomposition::build();          // (1)
void HeavyLightDecomposition::build(int root);  // (2)
```

- (1): これまでの `build` で指定されていない連結成分の各頂点に対して HLD 上の番号を割り当てます。各連結成分でどの頂点が根になるかは未定義です。
- (2): 頂点 $\mathrm{root}$ を含む連結成分の各頂点に対し、 $\mathrm{root}$ を根として HLD 上の番号を割り当てます。

これまでの `build` で処理した頂点数を $k$、今回の `build` で処理する頂点数を $k'$ とすると、今回の `build` で処理する各頂点には $k$ 以上 $k + k'$ 未満の番号が割り当てられます。

### 制約

- (2): $0 \leq \mathrm{root} < n$
- (2): 頂点 $\mathrm{root}$ は `build` 済みでない

### 計算量

- 新たに番号を割り当てた頂点の数を $c$ として償却 $O(c)$

### 補足

- 未処理の辺を取り込むコストは `add_edge` の償却計算量に含まれます。

## id

```cpp
int HeavyLightDecomposition::id(int v) const;
```

頂点 $v$ に割り当てられた HLD 上の番号を返します。

### 制約

- $0 \leq v < n$
- 頂点 $v$ は `build` 済みである

### 計算量

- $O(1)$

## vertex

```cpp
int HeavyLightDecomposition::vertex(int i) const;
```

HLD 上で番号 $i$ が割り当てられている頂点を返します。

### 制約

- `build` 済みの頂点数を $k$ として $0 \leq i < k$

### 計算量

- $O(1)$

## edge_id

```cpp
int HeavyLightDecomposition::edge_id(int i) const;
```

辺 $i$ に対応する HLD 上の番号を返します。各辺は根から遠い端点に割り当てられた番号と対応します。

### 制約

- 辺の数を $m$ として $0 \leq i < m$
- 辺 $i$ の端点は `build` 済みである

### 計算量

- $O(1)$

## parent

```cpp
int HeavyLightDecomposition::parent(int v) const;
```

頂点 $v$ の親を返します。 $v$ が連結成分の根である場合は `-1` を返します。

### 制約

- $0 \leq v < n$
- 頂点 $v$ は `build` 済みである

### 計算量

- $O(1)$

## head

```cpp
int HeavyLightDecomposition::head(int v) const;
```

頂点 $v$ が属する heavy path のうち、最も根に近い頂点の番号を返します。

### 制約

- $0 \leq v < n$
- 頂点 $v$ は `build` 済みである

### 計算量

- $O(1)$

## climb

```cpp
int HeavyLightDecomposition::climb(int v) const;
```

`head(v)` の親を返します。`head(v)` が連結成分の根である場合は `-1` を返します。

### 制約

- $0 \leq v < n$
- 頂点 $v$ は `build` 済みである

### 計算量

- $O(1)$

## path_vertex

```cpp
template <typename F>
void HeavyLightDecomposition::path_vertex(int u, int v, F f) const;
```

頂点 $u$ から頂点 $v$ への単純パスを各 heavy path に沿った連続した部分パスに分解し、それぞれの部分パス上の頂点の HLD 上の番号がなす半開区間 `[l, r)` を $u$ から $v$ へ向かう順にコールバック関数 `f` に渡します。`f` が呼び出される回数は $O(\log n)$ 回であり、各回で渡される区間は互いに素です。

`f` は次のいずれかの形式で呼び出し可能である必要があります。ここで $k$ は `build` 済みの頂点数です。

- `f(l, r)`: $0 \leq l < r \leq k$ を満たす半開区間 `[l, r)` を渡します。
- `f(l, r, rev)`: 半開区間 `[l, r)` に加え、区間内の HLD 上の番号を逆向きに辿るかを表す真偽値 `rev` を渡します。`rev` が `true` のときは $r - 1$ から $l$ への順、`false` のときは $l$ から $r - 1$ への順が、 $u$ から $v$ へのパス上の頂点の並びに対応します。

### 制約

- $0 \leq u < n$
- $0 \leq v < n$
- 頂点 $u, v$ は同じ連結成分に属する
- 頂点 $u, v$ は `build` 済みである
- `f` は `f(int, int)` または `f(int, int, bool)` の形で呼び出し可能

### 計算量

- `f` の計算時間を除き $O(\log n)$

## path_edge

```cpp
template <typename F>
void HeavyLightDecomposition::path_edge(int u, int v, F f) const;
```

各辺を根から遠い方の端点と対応付けると、頂点 $u$ から頂点 $v$ への単純パスに含まれる辺は、 $u$ と $v$ の最小共通祖先を除いたパス上の頂点と一対一に対応します。この頂点集合を各 heavy path に沿った連続した部分パスに分解し、それぞれの部分パス上の頂点の HLD 上の番号がなす半開区間 `[l, r)` を $u$ から $v$ へ向かう順にコールバック関数 `f` に渡します。`f` が呼び出される回数は $O(\log n)$ 回であり、各回で渡される区間は互いに素です。

`f` の呼び出し形式は `path_vertex` と同じです。

### 制約

- $0 \leq u < n$
- $0 \leq v < n$
- 頂点 $u, v$ は同じ連結成分に属する
- 頂点 $u, v$ は `build` 済みである
- `f` は `f(int, int)` または `f(int, int, bool)` の形で呼び出し可能

### 計算量

- `f` の計算時間を除き $O(\log n)$

## subtree

```cpp
std::pair<int, int> HeavyLightDecomposition::subtree(int v) const;
```

頂点 $v$ を根とする部分木に含まれる全頂点の HLD 上の番号がなす半開区間 `[l, r)` を返します。この区間には部分木内の各頂点 $w$ に対する `id(w)` がすべて含まれ、`l` は `id(v)` に一致します。

### 制約

- $0 \leq v < n$
- 頂点 $v$ は `build` 済みである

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
  library3372::FenwickTree<long long> fw(n);
  for (int v = 0; v < n; ++v) {
    fw.add(hld.id(v), a[v]);
  }

  long long path_sum = 0;
  hld.path_vertex(3, 2, [&](int l, int r) { path_sum += fw.sum(l, r); });
  std::cout << path_sum << "\n";  // 100

  auto [sl, sr] = hld.subtree(1);
  std::cout << fw.sum(sl, sr) << "\n";  // 110
  return 0;
}
```

## 関連項目

- [Fenwick Tree](https://github.com/prime3372/Library3372/blob/main/docs/data_structure/fenwick_tree.md)
- [Segment Tree](https://github.com/prime3372/Library3372/blob/main/docs/data_structure/segment_tree.md)
- [Lazy Segment Tree](https://github.com/prime3372/Library3372/blob/main/docs/data_structure/lazy_segment_tree.md)
