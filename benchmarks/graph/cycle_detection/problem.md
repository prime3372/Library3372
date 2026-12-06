# cycle_detection

## 問題文

$N$ 頂点 $M$ 辺のグラフが与えられます。 $D = 1$ のときは有向グラフ、 $D = 0$ のときは無向グラフとして、単純閉路を 1 つ検出してください。

## 制約

- $1 \leq N \leq 10^6$
- $0 \leq M \leq 2 \times 10^6$
- $D \in \lbrace 0, 1 \rbrace$
- $0 \leq u_i, v_i < N$

## 入力

```plaintext
N M D
u_0 v_0
u_1 v_1
...
u_{M-1} v_{M-1}
```

## 出力

単純閉路が存在する場合は `1`、存在しない場合は `0` を出力する。
