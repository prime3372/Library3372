# Dijkstra

非負重み付き有向グラフの単一始点および多始点の最短経路を $O((n + m) \log n)$ で求めるクラスです。

## テンプレート引数

```cpp
template <typename Cost, Cost inf>
class Dijkstra;
```

- `Cost`: 辺の重みおよび最短距離を表す型を指定します。
- `inf`: 到達不能を表す無限大の値を指定します。

### 制約

- `Cost` は `bool` を除く cv 修飾のない整数型
- $\mathrm{inf} > 0$

## メンバ型

### Path

```cpp
struct Path {
  Cost dist;
  std::vector<int> vertices;
  std::vector<int> edges;
};
```

`path` の実行結果を表す構造体です。

- `dist`: 始点から終点への最短距離です。
- `vertices`: 始点から終点への最短経路上の頂点を順に並べた配列です。
- `edges`: 始点から終点への最短経路上の辺を順に並べた配列です。

## コンストラクタ

```cpp
Dijkstra::Dijkstra();       // (1)
Dijkstra::Dijkstra(int n);  // (2)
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
int Dijkstra::add_edge(int from, int to, Cost cost);
```

頂点 $\mathrm{from}$ から頂点 $\mathrm{to}$ へ重み $\mathrm{cost}$ の辺を追加し、その辺の番号を返します。辺の番号は追加順に $0$ から割り当てられます。

### 制約

- $0 \leq \mathrm{from} < n$
- $0 \leq \mathrm{to} < n$
- $0 \leq \mathrm{cost} < \mathrm{inf}$

### 計算量

- 償却 $O(1)$

## build

```cpp
void Dijkstra::build(int s);                            // (1)
void Dijkstra::build(const std::vector<int>& sources);  // (2)
```

始点を指定して最短経路を前計算します。

- (1): 始点として頂点 $s$ を指定します。
- (2): 始点として `sources` に含まれる全頂点を指定します。この場合、`sources` に含まれる頂点から 1 つ選んで出発できるときの最短経路が求まります。`sources` が空の場合はすべての頂点を到達不可能として扱います。

### 制約

- (1): $0 \leq s < n$
- (2): `sources` の各要素 $s$ について $0 \leq s < n$
- 始点から到達可能な任意の頂点について、最短距離が $\mathrm{inf}$ 未満

### 計算量

- 辺の数を $m$ として $O((n + m) \log n)$
- すべての辺の重みが $1$ 以下のとき $O(n + m)$

### 補足

- `build` を呼んでから `add_edge` を呼んだ場合、再度 `build` を呼ぶまで最短経路クエリは利用できません。

## dist

```cpp
Cost Dijkstra::dist(int v) const;
```

始点から頂点 $v$ への最短距離を返します。始点から $v$ に到達不可能な場合は $\mathrm{inf}$ を返します。

### 制約

- $0 \leq v < n$
- グラフは最新の状態で `build` 済みである

### 計算量

- $O(1)$

## path

```cpp
std::optional<Path> Dijkstra::path(int v) const;
```

始点から頂点 $v$ への最短経路の 1 つを返します。始点から $v$ に到達不可能な場合は `std::nullopt` を返します。

始点から $v$ に到達可能な場合、最短経路上の辺の数 $l$ について以下が成り立ちます。

- `vertices` の要素数は $l + 1$ である
- `edges` の要素数は $l$ である
- `vertices` に含まれる頂点番号は互いに異なる
- `edges` に含まれる辺番号は互いに異なる
- $0 \leq i < l$ について `edges[i]` は頂点 `vertices[i]` から頂点 `vertices[i + 1]` への辺である
- `vertices[0]` は始点である
- `vertices[l]` は $v$ である

### 制約

- $0 \leq v < n$
- グラフは最新の状態で `build` 済みである

### 計算量

- $O(l)$

## prev

```cpp
int Dijkstra::prev(int v) const;
```

最短経路木における頂点 $v$ の親を返します。始点から $v$ に到達不可能な場合は `-1` を返します。 $v$ が始点のときは $v$ 自身を返します。

### 制約

- $0 \leq v < n$
- グラフは最新の状態で `build` 済みである

### 計算量

- $O(1)$

## 使用例

```cpp
#include <iostream>

#include "library3372/graph/dijkstra.hpp"

int main() {
  constexpr long long inf = 1000000000000000000LL;
  library3372::Dijkstra<long long, inf> g(5);
  g.add_edge(0, 1, 2);
  g.add_edge(0, 2, 5);
  g.add_edge(1, 2, 1);
  g.add_edge(1, 3, 4);
  g.add_edge(2, 3, 2);

  g.build(0);
  for (int v = 0; v < 5; ++v) {
    std::cout << g.dist(v) << " ";  // 0 2 3 5 1000000000000000000
  }
  std::cout << "\n";

  if (auto path = g.path(3)) {
    auto [d, vertices, edges] = *path;
    std::cout << d << "\n";  // 5
    for (int i = 0; i < (int)vertices.size(); ++i) {
      std::cout << vertices[i] << (i + 1 == (int)vertices.size() ? "\n" : " -> ");
    }
    // 0 -> 1 -> 2 -> 3
  }
  return 0;
}
```

## ベンチマーク

- `std::priority_queue` のみを用いる通常の Dijkstra 法と比べ、優先度付きキューの更新回数が多くなる敵対的グラフや密なランダムグラフでは全体で最大約 1.94 倍高速です。一方で、距離幅が大きいコーナーケースや最大ヒープへの敵対的入力、小規模・疎グラフ、格子グラフでは `std::priority_queue` 単体の方が全体で約 1.1 ～ 1.37 倍高速になります。
- 重みが $0$・ $1$ のみや小重みのグラフ、到達不能頂点が多い密グラフ、SPFA に対する最悪入力でも安定して高速に動作します。一方、頂点数が極めて少ない密グラフや最大ヒープへの敵対的入力では、 $O(n^2)$ の線形探索の方が定数倍の軽さから高速になる場合があります。
