# dijkstra

## 問題文

$N$ 頂点 $M$ 辺の非負重み付き有向グラフが与えられます。 $i$ 番目 ($0 \leq i < M$) の辺は頂点 $u_i$ から頂点 $v_i$ へ向かい、重みは $c_i$ です。

頂点 $S$ から各頂点 $v$ ($0 \leq v < N$) への最短距離 $d_v$ を求めてください。到達不能な頂点については $d_v = -1$ とします。

## 制約

- $1 \leq N \leq 5 \times 10^5$
- $0 \leq M \leq 2 \times 10^6$
- $0 \leq S < N$
- $0 \leq u_i, v_i < N$
- $0 \leq c_i \leq 10^9$
- 入力はすべて整数

## 入力

```plaintext
N M S
u_0 v_0 c_0
u_1 v_1 c_1
...
u_{M-1} v_{M-1} c_{M-1}
```

## 出力

`library3372/internal/hash/hash_combine.hpp` の `hash_combine` を用いて、以下の手順で計算した 64 bit 符号なし整数値 `ans_hash` を出力する。

1. `ans_hash = 0ULL` と初期化する。
2. $v = 0, 1, \dots, N - 1$ の順に、$d_v = -1$ であれば `~0ULL`、そうでなければ `(unsigned long long)d_v` を `ans_hash = hash_combine(ans_hash, ...)` で結合する。
