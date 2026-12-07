# heavy_light_decomposition

## 問題文

$N$ 頂点の根付き木が与えられます。頂点には $0, 1, \dots, N - 1$ の番号が付けられており、根は頂点 $0$ で、 $i$ 番目の辺は頂点 $u_i$ と頂点 $v_i$ を結びます。

初期状態で各頂点 $v$ には 1 次関数 $f_v(x) = a_v x + b_v \pmod{998244353}$ が、各辺 $e$ には 1 次関数 $g_e(x) = c_e x + d_e \pmod{998244353}$ が割り当てられています。以下の $Q$ 個のクエリを順に処理してください。

- `0 v a b`: $f_v(x)$ を $ax + b$ に変更する。
- `1 e c d`: $g_e(x)$ を $cx + d$ に変更する。
- `2 u v x`: 頂点 $u$ から頂点 $v$ へのパス上の頂点列 $(w_0, w_1, \dots, w_k)$ に対し、 $f_{w_k}(\dots f_{w_1}(f_{w_0}(x)) \dots) \bmod 998244353$ を記録する。
- `3 u v x`: 頂点 $u$ から頂点 $v$ へのパス上の辺列 $(e_0, e_1, \dots, e_{k-1})$ に対し、 $g_{e_{k-1}}(\dots g_{e_1}(g_{e_0}(x)) \dots) \bmod 998244353$ を記録する。ただし $u = v$ のときは $x \bmod 998244353$ とする。

## 制約

- $1 \leq N \leq 5 \times 10^5$
- $1 \leq Q \leq 5 \times 10^5$
- $0 \leq u_i, v_i < N$
- 入力されるグラフは木
- $0 \leq a_v, b_v, c_e, d_e < 998244353$
- タイプ `0` のクエリについて
  - $0 \leq v < N$
  - $0 \leq a, b < 998244353$
- タイプ `1` のクエリについて
  - $0 \leq e < N - 1$
  - $0 \leq c, d < 998244353$
- タイプ `2`, `3` のクエリについて
  - $0 \leq u, v < N$
  - $0 \leq x < 998244353$

## 入力

```plaintext
N Q
u_0 v_0
u_1 v_1
...
u_{N-2} v_{N-2}
a_0 b_0
...
a_{N-1} b_{N-1}
c_0 d_0
...
c_{N-2} d_{N-2}
query_0
query_1
...
query_{Q-1}
```

## 出力

`library3372/internal/hash/hash_combine.hpp` の `hash_combine` を用いて、以下の手順で計算した 64 bit 符号なし整数値 `ans_hash` を出力する。

1. `ans_hash = 0` と初期化する。
2. クエリ `2`, `3` の記録結果を順に `ans_hash = hash_combine(ans_hash, (unsigned long long)res)` として結合する。
