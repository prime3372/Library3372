# Tree Diameter

重みなし森の各連結成分の直径を $O(n)$ で求めるクラスです。直径パスの復元や中心の取得などにも対応します。

## コンストラクタ

```cpp
TreeDiameter::TreeDiameter();       // (1)
TreeDiameter::TreeDiameter(int n);  // (2)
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
int TreeDiameter::add_edge(int u, int v);
```

頂点 `u` と頂点 `v` を結ぶ無向辺を追加し、その辺の番号を返します。辺の番号は追加順に $0$ から割り当てられます。

### 制約

- $0 \leq u < n$
- $0 \leq v < n$
- $u \neq v$
- 辺を追加した後のグラフに閉路はない

### 計算量

- 償却 $O(1)$

### 補足

- すでに構築済みの連結成分に対して `add_edge` で辺を追加した場合、その連結成分に対して再度 `build` を呼ぶまで、その連結成分に属する頂点へのクエリは利用できません。

## build

```cpp
void TreeDiameter::build();       // (1)
void TreeDiameter::build(int v);  // (2)
```

- (1): 現在のグラフの状態で `build` 済みでない連結成分をすべて前処理します。
- (2): 頂点 `v` を含む連結成分を前処理します。すでに現在のグラフの状態で `build` 済みである場合は何も行いません。

### 制約

- (2): $0 \leq v < n$

### 計算量

- (1): すべての頂点が現在のグラフの状態で `build` 済みである場合は $O(1)$、そうでなければ新たに前処理する頂点数を $c$ として償却 $O(c)$
- (2): 頂点 `v` が現在のグラフの状態で `build` 済みである場合は $O(1)$、そうでなければ頂点 `v` を含む連結成分の頂点数を $k$ として償却 $O(k)$

## diameter

```cpp
int TreeDiameter::diameter(int v) const;
```

頂点 `v` が属する連結成分の直径を返します。

### 制約

- $0 \leq v < n$
- 頂点 `v` は現在のグラフの状態で `build` 済みである

### 計算量

- $O(1)$

## endpoints

```cpp
std::pair<int, int> TreeDiameter::endpoints(int v) const;
```

頂点 `v` が属する連結成分の直径をなす両端点の組を返します。直径を実現する頂点対が複数ある場合、どの組が選ばれるかは未定義です。

### 制約

- $0 \leq v < n$
- 頂点 `v` は現在のグラフの状態で `build` 済みである

### 計算量

- $O(1)$

## path_vertex

```cpp
std::vector<int> TreeDiameter::path_vertex(int v) const;
```

頂点 `v` が属する連結成分の直径パス上の頂点番号列を返します。返される列は `endpoints(v)` が返す最初の端点から 2 番目の端点へ向かう順になります。

### 制約

- $0 \leq v < n$
- 頂点 `v` は現在のグラフの状態で `build` 済みである

### 計算量

- 直径を $d$ として $O(d)$

## path_edge

```cpp
std::vector<int> TreeDiameter::path_edge(int v) const;
```

頂点 `v` が属する連結成分の直径パス上の辺番号列を返します。返される列は `path_vertex(v)` と同じ向きに沿った辺の並びになります。

### 制約

- $0 \leq v < n$
- 頂点 `v` は現在のグラフの状態で `build` 済みである

### 計算量

- 直径を $d$ として $O(d)$

## eccentricity

```cpp
int TreeDiameter::eccentricity(int v) const;
```

頂点 `v` が属する連結成分において、頂点 `v` から最も遠い頂点までの辺数を返します。

### 制約

- $0 \leq v < n$
- 頂点 `v` は現在のグラフの状態で `build` 済みである

### 計算量

- $O(1)$

## farthest

```cpp
int TreeDiameter::farthest(int v) const;
```

頂点 `v` が属する連結成分において、頂点 `v` からの距離が `eccentricity(v)` と一致する頂点を 1 つ返します。該当する頂点が複数ある場合、どの頂点が選ばれるかは未定義です。

### 制約

- $0 \leq v < n$
- 頂点 `v` は現在のグラフの状態で `build` 済みである

### 計算量

- $O(1)$

## centers

```cpp
std::vector<int> TreeDiameter::centers(int v) const;
```

頂点 `v` が属する連結成分において、離心数が最小となる中心の頂点番号をすべて返します。中心の個数は直径が偶数のとき $1$ 個、奇数のとき $2$ 個です。$2$ 個の中心を返す場合は `path_vertex(v)` と同じ向きに並びます。

### 制約

- $0 \leq v < n$
- 頂点 `v` は現在のグラフの状態で `build` 済みである

### 計算量

- $O(1)$

## endpoint_groups

```cpp
std::vector<std::vector<int>> TreeDiameter::endpoint_groups(int v) const;
```

頂点 `v` が属する連結成分において、直径の端点となり得る頂点をグループに分けて返します。連結成分の頂点数が $2$ 個以上のときは互いに素な非空グループ列を返し、異なるグループから $1$ つずつ選んだ頂点対の集合が、ちょうど直径をなす頂点対全体と一致します。連結成分の頂点数が $1$ 個のときは、その頂点のみからなるグループを $1$ つ返します。

### 制約

- $0 \leq v < n$
- 頂点 `v` は現在のグラフの状態で `build` 済みである

### 計算量

- 頂点 `v` を含む連結成分の頂点数を $k$ として $O(k)$

### 補足

- グループ間の並び順および各グループ内の頂点の並び順は未定義です。

## 使用例

```cpp
#include <iostream>

#include "library3372/tree/tree_diameter.hpp"

int main() {
  library3372::TreeDiameter td(6);
  td.add_edge(0, 1);
  td.add_edge(1, 2);
  td.add_edge(1, 3);
  td.add_edge(4, 5);
  td.build(0);

  std::cout << td.diameter(0) << "\n";                 // 2
  std::cout << td.eccentricity(0) << "\n";             // 2
  std::cout << td.centers(0)[0] << "\n";               // 1
  std::cout << td.endpoint_groups(0).size() << "\n";   // 3

  td.build(4);
  std::cout << td.diameter(4) << "\n";                 // 1
  std::cout << td.centers(4).size() << "\n";           // 2
  return 0;
}
```
