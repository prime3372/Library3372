# lowest_common_ancestor

## 問題文

$N$ 頂点 $M$ 辺の森と頂点 $R$ が与えられます。頂点 $R$ を含む連結成分のみを、頂点 $R$ を根とする根付き木とみなします。

以下の $Q$ 個のクエリを順に処理してください。

- `0 u v`: `lca(u, v)` の結果を記録する。
- `1 u v r`: `lca(u, v, r)` の結果を記録する。
- `2 u v`: `dist(u, v)` の結果を記録する。
- `3 u v w`: `on_path(u, v, w)` の結果を記録する。`true` なら `1`、`false` なら `0` を記録する。
- `4 v k`: `up(v, k)` の結果を記録する。
- `5 u v k`: `jump(u, v, k)` の結果を記録する。

## 制約

- $1 \leq N \leq 5 \times 10^5$
- $0 \leq M \leq N - 1$
- $1 \leq Q \leq 2 \times 10^6$
- $0 \leq R < N$
- 入力グラフは森をなす
- クエリで指定される頂点 $u$、$v$、$w$、$r$ はすべて頂点 $R$ と同じ連結成分に属する
- $0 \leq k \leq N$

## 入力

```plaintext
N M Q R
u_0 v_0
u_1 v_1
...
u_{M-1} v_{M-1}
query_0
query_1
...
query_{Q-1}
```

## 出力

`library3372/internal/hash/hash_combine.hpp` の `hash_combine` を用いて、以下の手順で計算した 64 bit 符号なし整数値 `ans_hash` を出力する。

1. `ans_hash = 0` と初期化する。
2. 各クエリの結果 `res` を順に `ans_hash = hash_combine(ans_hash, (unsigned long long)(res + 1))` として結合する。
