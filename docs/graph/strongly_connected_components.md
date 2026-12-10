# Strongly Connected Components

有向グラフの強連結成分分解を $O(n + m)$ で行うクラスです。

## メンバ型

### BuildResult

```cpp
struct BuildResult {
  std::vector<int> ids;
  std::vector<std::vector<int>> groups;
};
```

`build` の実行結果を表す構造体です。

- `ids`: 各頂点が属する強連結成分の番号の配列
- `groups`: 強連結成分ごとの頂点番号の配列をまとめた配列

## コンストラクタ

```cpp
StronglyConnectedComponents::StronglyConnectedComponents();       // (1)
StronglyConnectedComponents::StronglyConnectedComponents(int n);  // (2)
```

- (1): $0$ 頂点 $0$ 辺の有向グラフで初期化します。
- (2): $n$ 頂点 $0$ 辺の有向グラフで初期化します。

### 制約

- (2): $0 \leq n \leq 2^{31} - 2$

### 計算量

- $O(1)$

## add_edge

```cpp
void StronglyConnectedComponents::add_edge(int from, int to);
```

頂点 $\mathrm{from}$ から頂点 $\mathrm{to}$ への有向辺を追加します。

### 制約

- $0 \leq \mathrm{from} < n$
- $0 \leq \mathrm{to} < n$
- 辺の総数が $2^{31} - 1$ 以下

### 計算量

- 償却 $O(1)$

## build

```cpp
BuildResult StronglyConnectedComponents::build() const;
```

強連結成分分解を行い、結果を `BuildResult` として返します。

強連結成分の個数を $k$ とすると、`ids` と `groups` について以下が成り立ちます。

- 各頂点 $v$ について $0 \leq \mathrm{ids}[v] < k$
- 頂点 $u$ から頂点 $v$ に到達可能 $\implies \mathrm{ids}[u] \leq \mathrm{ids}[v]$
- `groups` の $i$ 番目の要素には `ids` で番号 $i$ が割り当てられた頂点が昇順に格納される

### 計算量

- $O(n + m)$

## build_ids

```cpp
std::vector<int> StronglyConnectedComponents::build_ids() const;
```

強連結成分分解を行い、`build().ids` と同じ配列のみを返します。

### 計算量

- $O(n + m)$

## build_groups

```cpp
std::vector<std::vector<int>> StronglyConnectedComponents::build_groups() const;
```

強連結成分分解を行い、`build().groups` と同じ配列のみを返します。

### 計算量

- $O(n + m)$

## 使用例

```cpp
#include <iostream>

#include "library3372/graph/strongly_connected_components.hpp"

int main() {
  library3372::StronglyConnectedComponents g(4);
  g.add_edge(0, 1);
  g.add_edge(1, 0);
  g.add_edge(1, 2);
  g.add_edge(2, 3);

  auto [id, groups] = g.build();
  std::cout << groups.size() << "\n";  // 3

  std::cout << (id[0] == id[1]) << "\n";  // 1
  std::cout << (id[0] < id[2]) << "\n";   // 1
  std::cout << (id[2] < id[3]) << "\n";   // 1

  for (const auto& comp : groups) {
    for (int v : comp) {
      std::cout << v << " ";
    }
    std::cout << "\n";
  }
  // 0 1
  // 2
  // 3
  return 0;
}
```

## ベンチマーク

- 強連結成分の頂点一覧が不要な場合は、`build_ids()` を用いる方が `build()` より全体で約 1.1 ～ 1.6 倍高速です。特に疎なグラフや純粋な DAG で差が出やすく、全体が 1 つの強連結成分になるグラフではほぼ同等になります。

## 関連項目

- [Cycle Detection](https://github.com/prime3372/Library3372/blob/main/docs/graph/cycle_detection.md)
- [2-SAT](https://github.com/prime3372/Library3372/blob/main/docs/graph/two_sat.md)
