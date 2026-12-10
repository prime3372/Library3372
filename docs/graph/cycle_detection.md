# Cycle Detection

閉路検出を行うクラスです。有向グラフでは $O(n + m)$、無向グラフでは $O(n + m \alpha(n))$ で閉路を検出します。

## テンプレート引数

```cpp
template <bool is_directed>
class CycleDetection;
```

グラフが有向であるかを `is_directed` で指定します。`true` を指定すると有向グラフ、`false` を指定すると無向グラフとして扱います。

## メンバ型

### Cycle

```cpp
struct Cycle {
  int len;
  std::vector<int> vertices;
  std::vector<int> edges;
};
```

検出された閉路を表す構造体です。

- `len`: 閉路の長さ
- `vertices`: 閉路を構成する頂点番号の配列
- `edges`: 閉路を構成する辺番号の配列

## コンストラクタ

```cpp
CycleDetection::CycleDetection();       // (1)
CycleDetection::CycleDetection(int n);  // (2)
```

- (1): $0$ 頂点 $0$ 辺のグラフで初期化します。
- (2): $n$ 頂点 $0$ 辺のグラフで初期化します。

### 制約

- (2): `is_directed` が `true` のとき $0 \leq n < 2^{31} - 1$
- (2): `is_directed` が `false` のとき $0 \leq n \leq 2^{30}$

### 計算量

- $O(1)$

## add_edge

```cpp
int CycleDetection::add_edge(int u, int v);
```

頂点 $u$ から頂点 $v$ への辺を追加し、その辺の番号を返します。`is_directed` が `true` の場合は有向辺、`false` の場合は無向辺を追加します。辺の番号は追加順に $0$ から割り当てられます。

### 制約

- $0 \leq u < n$
- $0 \leq v < n$
- 辺の総数が $2^{31} - 1$ 以下

### 計算量

- 償却 $O(1)$

## detect

```cpp
std::optional<Cycle> CycleDetection::detect() const;
```

グラフ内の任意の単純閉路を 1 つ検出して返します。閉路が存在しない場合は `std::nullopt` を返します。

閉路が見つかった場合、閉路の長さ $l$ について以下が成り立ちます。

- `len` は $l$ に等しい
- `vertices` と `edges` の要素数はともに $l$ である
- `vertices` に含まれる頂点番号は互いに異なる
- `edges` に含まれる辺番号は互いに異なる
- $0 \leq i < l$ について `edges[i]` は頂点 `vertices[i]` と頂点 `vertices[(i + 1) % l]` を結ぶ辺である
  - `is_directed` が `true` の場合は `vertices[i]` から `vertices[(i + 1) % l]` へ向かう有向辺である

### 計算量

- `is_directed` が `true` のときは $O(n + m)$
- `is_directed` が `false` のときは $O(n + m \alpha(n))$

### 補足

- 自己辺は長さ $1$ の閉路として検出されます。
- 無向グラフにおける多重辺や、有向グラフにおける互いに逆向きの辺は、長さ $2$ の閉路として検出されます。

## 使用例

```cpp
#include <iostream>

#include "library3372/graph/cycle_detection.hpp"

int main() {
  library3372::CycleDetection<true> g(4);
  g.add_edge(0, 1);
  g.add_edge(1, 2);
  g.add_edge(2, 3);
  g.add_edge(3, 1);

  if (auto cycle = g.detect()) {
    std::cout << cycle->len << "\n";  // 3
    for (int i = 0; i < cycle->len; ++i) {
      std::cout << cycle->vertices[i] << " ";  // 1 2 3
    }
    std::cout << "\n";
    for (int i = 0; i < cycle->len; ++i) {
      std::cout << cycle->edges[i] << " ";  // 1 2 3
    }
    std::cout << "\n";
  }
  return 0;
}
```

## 関連項目

- [Union Find](https://github.com/prime3372/Library3372/blob/main/docs/data_structure/union_find.md)
- [Strongly Connected Components](https://github.com/prime3372/Library3372/blob/main/docs/graph/strongly_connected_components.md)
