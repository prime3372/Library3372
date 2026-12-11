# Topological Sort

有向グラフのトポロジカルソートを $O(n + m)$ で行うクラスです。

## コンストラクタ

```cpp
TopologicalSort::TopologicalSort();       // (1)
TopologicalSort::TopologicalSort(int n);  // (2)
```

- (1): $0$ 頂点 $0$ 辺の有向グラフで初期化します。
- (2): $n$ 頂点 $0$ 辺の有向グラフで初期化します。

### 制約

- (2): $0 \leq n \leq 2^{31} - 2$

### 計算量

- $O(1)$

## add_edge

```cpp
void TopologicalSort::add_edge(int from, int to);
```

頂点 $\mathrm{from}$ から頂点 $\mathrm{to}$ への有向辺を追加します。

### 制約

- $0 \leq \mathrm{from} < n$
- $0 \leq \mathrm{to} < n$
- 辺の総数が $2^{31} - 1$ 以下

### 計算量

- 償却 $O(1)$

## sort

```cpp
std::optional<std::vector<int>> TopologicalSort::sort() const;
```

任意のトポロジカル順序を 1 つ求め、頂点番号の配列として返します。グラフに有向閉路が存在しトポロジカル順序が存在しない場合は `std::nullopt` を返します。

返される配列を $p$ とすると、 $p$ は $0, 1, \dots, n - 1$ の順列であり、すべての有向辺 $(u, v)$ について $p$ の中で $u$ は $v$ より前に現れます。

### 計算量

- $O(n + m)$

### 補足

- $n = 0$ のときは空の配列を持つ `std::optional` を返します。
- 自己辺を含む場合はトポロジカル順序が存在しないものとして `std::nullopt` を返します。

## 使用例

```cpp
#include <iostream>

#include "library3372/graph/topological_sort.hpp"

int main() {
  library3372::TopologicalSort g(4);
  g.add_edge(2, 0);
  g.add_edge(1, 3);
  g.add_edge(2, 3);

  if (auto order = g.sort()) {
    for (int v : *order) {
      std::cout << v << " ";
    }
    std::cout << "\n";  // 2 1 3 0
  }

  g.add_edge(3, 2);
  std::cout << g.sort().has_value() << "\n";  // 0
  return 0;
}
```

## 関連項目

- [Lexicographical Topological Sort](https://github.com/prime3372/Library3372/blob/main/docs/graph/lexicographical_topological_sort.md)
- [Strongly Connected Components](https://github.com/prime3372/Library3372/blob/main/docs/graph/strongly_connected_components.md)
- [Cycle Detection](https://github.com/prime3372/Library3372/blob/main/docs/graph/cycle_detection.md)
