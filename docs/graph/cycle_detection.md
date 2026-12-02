# Cycle Detection

有向グラフでは $O(n + m)$、無向グラフでは $O(n + m \alpha(n))$ で閉路検出を行うクラスです。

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

- (2): $n \geq 0$

### 計算量

- (1): $O(1)$
- (2): $O(1)$

## add_edge

```cpp
int CycleDetection::add_edge(int u, int v);
```

`is_directed` が `true` の場合は頂点 `u` から頂点 `v` への有向辺、`false` の場合は頂点 `u` と頂点 `v` を結ぶ無向辺を追加し、その辺の番号を返します。辺の番号は追加順に $0$ から割り当てられます。

### 制約

- $0 \leq u < n$
- $0 \leq v < n$

### 計算量

- 償却 $O(1)$

## find

```cpp
std::optional<Cycle> CycleDetection::find() const;
```

グラフ内の任意の単純閉路を $1$ つ検出して返します。閉路が存在しない場合は `std::nullopt` を返します。

閉路が見つかった場合、長さ $k = \mathrm{len} \geq 1$ について以下が成り立ちます。

- `vertices` と `edges` の要素数はともに $k$ である
- `vertices` に含まれる頂点番号は互いに異なる
- `edges` に含まれる辺番号は互いに異なる
- すべての $0 \leq i < k$ について、`edges[i]` は頂点 `vertices[i]` と頂点 `vertices[(i + 1) % k]` を結ぶ辺である。`is_directed` が `true` の場合は `vertices[i]` から `vertices[(i + 1) % k]` へ向かう有向辺である

### 計算量

- `is_directed` が `true` のときは $O(n + m)$
- `is_directed` が `false` のときは $O(n + m \alpha(n))$

### 補足

- 自己辺は長さ $1$ の閉路として検出されます。
- 無向グラフにおける多重辺や、有向グラフにおける互いに逆向きの辺の対は、長さ $2$ の閉路として検出されます。

## 使用例

```cpp
#include <iostream>

#include "library3372/graph/cycle_detection.hpp"

int main() {
  library3372::CycleDetection<true> gd(4);
  gd.add_edge(0, 1);
  gd.add_edge(1, 2);
  gd.add_edge(2, 3);
  gd.add_edge(3, 1);

  if (auto cycle = gd.find()) {
    std::cout << cycle->len << "\n";  // 3
    for (int i = 0; i < cycle->len; ++i) {
      std::cout << cycle->vertices[i] << (i + 1 == cycle->len ? "\n" : " ");
    }
    // 1 2 3
    for (int i = 0; i < cycle->len; ++i) {
      std::cout << cycle->edges[i] << (i + 1 == cycle->len ? "\n" : " ");
    }
    // 1 2 3
  }

  library3372::CycleDetection<false> gu(3);
  gu.add_edge(0, 1);
  gu.add_edge(1, 2);
  std::cout << gu.find().has_value() << "\n";  // 0
  return 0;
}
```
