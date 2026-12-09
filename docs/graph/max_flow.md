# Max Flow

有向グラフの最大フローと最小カットを求めるクラスです。頂点数と辺数を $n, m$ として、最大フローと最小カットの計算を $O(n^2 \sqrt{m})$ で行えます。辺の容量の総和が $O(m)$ の場合は $O((n + m)\sqrt{m})$ まで軽くなります。なお、このクラスではフローを流した後の辺の追加はできないので注意してください。

## テンプレート引数

```cpp
template <typename Cap>
class MaxFlow;
```

辺の容量および流量を表す型 `Cap` を指定します。

### 制約

- `Cap` は `bool` を除く cv 修飾のない整数型

## メンバ型

### Edge

```cpp
struct Edge {
  int from;
  int to;
  Cap cap;
  Cap flow;
};
```

グラフに追加された有向辺の情報を表す構造体です。

- `from`: 始点
- `to`: 終点
- `cap`: 辺の容量
- `flow`: 現在の流量

## コンストラクタ

```cpp
MaxFlow::MaxFlow();       // (1)
MaxFlow::MaxFlow(int n);  // (2)
```

- (1): $0$ 頂点 $0$ 辺の有向グラフで初期化します。
- (2): $n$ 頂点 $0$ 辺の有向グラフで初期化します。

### 制約

- (2): $n \geq 0$

### 計算量

- $O(1)$

## add_edge

```cpp
int MaxFlow::add_edge(int from, int to, Cap cap);
```

頂点 $\mathrm{from}$ から頂点 $\mathrm{to}$ へ容量が $\mathrm{cap}$ で初期流量が $0$ の有向辺を追加し、その辺の番号を返します。辺の番号は追加順に $0$ から割り当てられます。

### 制約

- $0 \leq \mathrm{from} < n$
- $0 \leq \mathrm{to} < n$
- $\mathrm{cap} \geq 0$
- `flow` を一度も呼び出していない

### 計算量

- 償却 $O(1)$

## flow

```cpp
Cap MaxFlow::flow(int s, int t);
```

頂点 $s$ から頂点 $t$ への最大流量を計算して返します。

### 制約

- $0 \leq s < n$
- $0 \leq t < n$
- $s \neq t$
- 頂点 $s$ から頂点 $t$ への最大流量が `Cap` の最大値以下

### 計算量

- $O(n^2 \sqrt{m})$
- 辺の容量の総和を $C$ として $O((n + m + C)\sqrt{C})$
- すべての辺の容量が $1$ 以下であり、
  - 多重辺がないとき $O((n + m)\min(m^{1/2}, n^{2/3}))$
  - $s, t$ 以外の各頂点について、残余グラフ上の入次数または出次数が $1$ 以下のとき $O((n + m)\sqrt{n})$

### 補足

- 前回と同じ始点と終点の組に対して `flow` を呼び出した場合、結果を再利用して $O(1)$ で返します。
- 異なる始点と終点の組に対して `flow` を呼び出した場合、それ以前のフローを破棄して再計算します。

## get_edge

```cpp
Edge MaxFlow::get_edge(int i) const;
```

番号 $i$ の辺の現在の状態を返します。

### 制約

- $0 \leq i < m$

### 計算量

- $O(1)$

## edges

```cpp
std::vector<Edge> MaxFlow::edges() const;
```

追加されたすべての辺の現在の状態を番号順に並べた配列を返します。

### 計算量

- $O(m)$

## min_cut

```cpp
std::vector<bool> MaxFlow::min_cut(int s, int t) const;
```

直前に `flow(s, t)` を呼んでいることを仮定して最小カットを計算します。現在の残余グラフ上で頂点 $s$ から到達可能な頂点を `true`、そうでない頂点を `false` とした長さ $n$ の真偽値配列を返します。

### 制約

- $0 \leq s < n$
- $0 \leq t < n$
- $s \neq t$
- `flow` を 1 回以上呼んでいて、直前の `flow` の呼び出しが `flow(s, t)` の形である

### 計算量

- $O(n + m)$

## 使用例

```cpp
#include <iostream>

#include "library3372/graph/max_flow.hpp"

int main() {
  library3372::MaxFlow<int> mf(4);
  mf.add_edge(0, 1, 3);
  mf.add_edge(0, 2, 2);
  mf.add_edge(1, 2, 1);
  mf.add_edge(1, 3, 2);
  mf.add_edge(2, 3, 3);

  std::cout << mf.flow(0, 3) << "\n";  // 5

  for (auto e : mf.edges()) {
    std::cout << e.from << " -> " << e.to << " (" << e.flow << " / " << e.cap << ")\n";
  }
  // 0 -> 1 (3 / 3)
  // 0 -> 2 (2 / 2)
  // 1 -> 2 (1 / 1)
  // 1 -> 3 (2 / 2)
  // 2 -> 3 (3 / 3)

  auto cut = mf.min_cut(0, 3);
  for (int v = 0; v < 4; ++v) {
    std::cout << cut[v] << " ";  // 1 0 0 0
  }
  std::cout << "\n";
  return 0;
}
```

## ベンチマーク

- 標準的な Dinic 法が最悪計算量に近づく増加パス探索回数の多いグラフでは本ライブラリが大きく優位に立ち、二部グラフや単位容量の長いパス、多層ネットワーク、非連結グラフでも安定して高速に動作します。
- 一方で、Push-Relabel 系に対する最悪ケースやランダム密グラフ、格子グラフ、現在弧最適化への敵対的入力では、定数倍や探索特性の違いから標準的な Dinic 法の方が高速になります。
