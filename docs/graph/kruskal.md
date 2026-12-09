# Kruskal

無向重み付きグラフの最小全域森および最大全域森を求めるクラスです。頂点数と辺数をそれぞれ $n, m$ として $O(n + m \log m)$ で構築します。

## テンプレート引数

```cpp
template <typename Weight>
class Kruskal;
```

辺の重みおよび全域森のコストの総和を表す型 `Weight` を指定します。

### 制約

- `Weight` は `bool` を除く cv 修飾のない算術型

## メンバ型

### BuildResult

```cpp
struct BuildResult {
  Weight cost;
  std::vector<int> edge_ids;
};
```

`build_min` および `build_max` の実行結果を表す構造体です。

- `cost`: 選択された辺の重みの総和
- `edge_ids`: 選択された辺の番号の配列

## コンストラクタ

```cpp
Kruskal::Kruskal();       // (1)
Kruskal::Kruskal(int n);  // (2)
```

- (1): $0$ 頂点 $0$ 辺の無向グラフで初期化します。
- (2): $n$ 頂点 $0$ 辺の無向グラフで初期化します。

### 制約

- (2): $n \geq 0$

### 計算量

- $O(1)$

## add_edge

```cpp
int Kruskal::add_edge(int u, int v, Weight w);
```

頂点 $u$ と頂点 $v$ を結ぶ重み $w$ の無向辺を追加し、その辺の番号を返します。辺の番号は追加順に $0$ から割り当てられます。

### 制約

- $0 \leq u < n$
- $0 \leq v < n$
- `Weight` が浮動小数点数型のとき、`w` は有限値
- 辺の総数が $2^{31} - 1$ 以下

### 計算量

- 償却 $O(1)$

## build_min

```cpp
BuildResult Kruskal::build_min() const;
```

最小全域森を求め、結果を `BuildResult` として返します。

### 制約

- `Weight` が整数型のとき、以下が `Weight` で表現可能な範囲に収まる
  - 最小全域森に含まれる辺の重みの総和
  - 最小全域森に含まれる重みが負の辺の重みの総和
- `Weight` が浮動小数点数型のとき、最小全域森に含まれる辺の重みの絶対値の総和が有限値に収まる

### 計算量

- $O(n + m \log m)$

## build_max

```cpp
BuildResult Kruskal::build_max() const;
```

最大全域森を求め、結果を `BuildResult` として返します。

### 制約

- `Weight` が整数型のとき、以下が `Weight` で表現可能な範囲に収まる
  - 最大全域森に含まれる辺の重みの総和
  - 最大全域森に含まれる重みが正の辺の重みの総和
- `Weight` が浮動小数点数型のとき、最大全域森に含まれる辺の重みの絶対値の総和が有限値に収まる

### 計算量

- $O(n + m \log m)$

## 使用例

```cpp
#include <iostream>

#include "library3372/graph/kruskal.hpp"

int main() {
  library3372::Kruskal<long long> g(4);
  g.add_edge(0, 1, 3);
  g.add_edge(1, 2, 1);
  g.add_edge(2, 3, 4);
  g.add_edge(0, 2, 2);
  g.add_edge(1, 3, -2);

  auto mn = g.build_min();
  std::cout << mn.cost << "\n";  // 1
  for (int i = 0; i < (int)mn.edge_ids.size(); ++i) {
    std::cout << mn.edge_ids[i] << " ";  // 4 1 3
  }
  std::cout << "\n";

  auto mx = g.build_max();
  std::cout << mx.cost << "\n";  // 9
  for (int i = 0; i < (int)mx.edge_ids.size(); ++i) {
    std::cout << mx.edge_ids[i] << " ";  // 2 0 3
  }
  std::cout << "\n";
  return 0;
}
```

## 関連項目

- [Union Find](https://github.com/prime3372/Library3372/blob/main/docs/data_structure/union_find.md)
