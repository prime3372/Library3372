# Dijkstra

非負重み付きグラフの単一始点および多始点の最短経路を $O((n + m) \log n)$ で求めるクラスです。頂点数と辺数をそれぞれ $n, m$ としています。

## テンプレート引数

```cpp
template <bool is_directed, typename Cost, Cost inf>
class Dijkstra;
```

- `is_directed`: 有向グラフであれば `true`、無向グラフであれば `false` を指定します。
- `Cost`: 辺の重みおよび最短距離を表す型を指定します。
- `inf`: 到達不能を表す無限大の値を指定します。

### 制約

- `Cost` は `bool` を除く cv 修飾のない整数型
- $\mathrm{inf} > 0$

## メンバ型

### Result

```cpp
struct Result {
  std::vector<Cost> dist;
  std::vector<int> prev;
};
```

`solve` の実行結果を表す構造体です。

- `dist`: 始点から各頂点への最短距離を格納した長さ $n$ の配列で、到達不能な頂点には `inf` が入ります。
- `prev`: 最短経路木における各頂点の親頂点を格納した長さ $n$ の配列で、始点および到達不能な頂点には `-1` が入ります。

### PathResult

```cpp
struct PathResult {
  Cost dist;
  std::vector<int> path;
};
```

`shortest_path` の実行結果を表す構造体です。

- `dist`: 始点から終点への最短距離で、到達不能な場合は `inf` が入ります。
- `path`: 始点から終点への最短経路上の頂点を順に並べた配列で、到達不能な場合は空配列となります。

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
void Dijkstra::add_edge(int from, int to, Cost cost);
```

頂点 `from` から頂点 `to` へ重み `cost` の辺を追加します。`is_directed` が `true` の場合は有向辺、`false` の場合は無向辺を追加します。

### 制約

- $0 \leq \mathrm{from} < n$
- $0 \leq \mathrm{to} < n$
- $0 \leq \mathrm{cost} < \mathrm{inf}$

### 計算量

- 償却 $O(1)$

## solve

```cpp
Result Dijkstra::solve(int s);                            // (1)
Result Dijkstra::solve(const std::vector<int>& sources);  // (2)
```

各頂点への最短距離と最短経路木を求め、結果を `Result` として返します。

- (1): 頂点 `s` を始点として全頂点への最短経路を求めます。
- (2): `sources` に含まれる各頂点を始点として全頂点への最短経路を求めます。

### 制約

- (1): $0 \leq s < n$
- (2): `sources` の各要素 $s$ について $0 \leq s < n$
- 始点から到達可能な任意の頂点について、最短距離が $\mathrm{inf}$ 未満

### 計算量

- $O((n + m) \log n)$
- すべての辺の重みが $1$ 以下のとき $O(n + m)$

## shortest_path

```cpp
PathResult Dijkstra::shortest_path(int s, int t);                            // (1)
PathResult Dijkstra::shortest_path(const std::vector<int>& sources, int t);  // (2)
```

始点から終点 `t` への最短距離と最短経路を求め、結果を `PathResult` として返します。

- (1): 頂点 `s` から頂点 `t` への最短経路を求めます。
- (2): `sources` に含まれる頂点から頂点 `t` への最短経路のうち最小のものを求めます。

### 制約

- $0 \leq t < n$
- (1): $0 \leq s < n$
- (2): `sources` の各要素 $s$ について $0 \leq s < n$
- 始点から終点 `t` まで到達可能な場合、その最短距離が $\mathrm{inf}$ 未満

### 計算量

- $O((n + m) \log n)$
- すべての辺の重みが $1$ 以下のとき $O(n + m)$

## 使用例

```cpp
#include <iostream>

#include "library3372/graph/dijkstra.hpp"

int main() {
  constexpr long long inf = 1000000000000000000LL;
  library3372::Dijkstra<true, long long, inf> g(5);
  g.add_edge(0, 1, 2);
  g.add_edge(0, 2, 5);
  g.add_edge(1, 2, 1);
  g.add_edge(1, 3, 4);
  g.add_edge(2, 3, 2);

  auto res = g.solve(0);
  for (int v = 0; v < 5; ++v) {
    std::cout << (res.dist[v] == inf ? -1 : res.dist[v])
              << (v == 4 ? "\n" : " ");
  }
  // 0 2 3 5 -1

  auto [d, path] = g.shortest_path(0, 3);
  std::cout << d << "\n";  // 5
  for (int i = 0; i < (int)path.size(); ++i) {
    std::cout << path[i] << (i + 1 == (int)path.size() ? "\n" : " -> ");
  }
  // 0 -> 1 -> 2 -> 3
  return 0;
}
```
