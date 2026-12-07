# lowest_common_ancestor

## 問題文

$N$ 頂点の根付き木が与えられます。頂点には $0, 1, \dots, N - 1$ の番号が付けられており、根は頂点 $0$ で、 $i$ 番目の辺は頂点 $u_i$ と頂点 $v_i$ を結びます。

以下の $Q$ 個のクエリを順に処理してください。

- `0 u v`: 頂点 $u, v$ の LCA を記録する。
- `1 u v r`: 頂点 $r$ を根としたときの頂点 $u, v$ の LCA を記録する。
- `2 u v`: 頂点 $u, v$ を結ぶパスの長さを記録する。
- `3 u v w`: 頂点 $u$ が頂点 $v, w$ を結ぶパス上（端点を含む）にあるか記録する。`true` なら `1`、`false` なら `0` を記録する。
- `4 v k`: 頂点 $v$ から根に向かって $k$ 辺進んだときの頂点を記録する。
- `5 u v k`: 頂点 $u$ から頂点 $v$ に向かって $k$ 辺進んだときの頂点を記録する。

## 制約

- $1 \leq N \leq 5 \times 10^5$
- $1 \leq Q \leq 2 \times 10^6$
- $0 \leq u_i, v_i < N$
- 入力されるグラフは木
- $0 \leq u, v, w, r < N$
- タイプ `4` のクエリで、頂点 $0, v$ を結ぶパスの長さを $d$ として $0 \leq k \leq d$
- タイプ `5` のクエリで、頂点 $u, v$ を結ぶパスの長さを $d$ として $0 \leq k \leq d$

## 入力

```plaintext
N Q
u_0 v_0
u_1 v_1
...
u_{N-2} v_{N-2}
query_0
query_1
...
query_{Q-1}
```

## 出力

`library3372/internal/hash/hash_combine.hpp` の `hash_combine` を用いて、以下の手順で計算した 64 bit 符号なし整数値 `ans_hash` を出力する。

1. `ans_hash = 0` と初期化する。
2. 各クエリの結果 `res` を順に `ans_hash = hash_combine(ans_hash, (unsigned long long)res)` として結合する。
