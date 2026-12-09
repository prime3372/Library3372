# heavy_light_decomposition_build

## 問題文

$N$ 頂点 $M$ 辺の森が与えられます。頂点には $0, 1, \dots, N - 1$ の番号が付けられており、 $i$ 番目の辺は頂点 $u_i$ と頂点 $v_i$ を結びます。

森には $C$ 個の連結成分があり、 $i$ 番目の連結成分の代表頂点 $r_i$ が与えられます。各連結成分について HLD を構築したのち、同じ連結成分に属する $Q$ 個の頂点対 $(a_j, b_j)$ について、 $a_j$ と $b_j$ を結ぶ単純パス上の頂点数を求めてください。

## 制約

- $1 \leq N \leq 5 \times 10^5$
- $0 \leq M < N$
- $1 \leq C \leq N$
- $1 \leq Q \leq 100$
- $0 \leq u_i, v_i, r_i, a_j, b_j < N$
- 入力されるグラフは森
- $r_0, r_1, \dots, r_{C-1}$ は各連結成分から 1 つずつ選ばれている
- 各 $j$ について $a_j$ と $b_j$ は同じ連結成分に属する

## 入力

```plaintext
N M C Q
u_0 v_0
...
u_{M-1} v_{M-1}
r_0 r_1 ... r_{C-1}
a_0 b_0
...
a_{Q-1} b_{Q-1}
```

## 出力

`library3372/internal/hash/hash_combine.hpp` の `hash_combine` を用いて、以下の手順で計算した 64 bit 符号なし整数値 `ans_hash` を出力する。

1. `ans_hash = 0ULL` と初期化する。
2. $j = 0, 1, \dots, Q - 1$ の順に、頂点 $a_j$ と頂点 $b_j$ を結ぶ単純パス上の頂点数 $c_j$ を `ans_hash = hash_combine(ans_hash, (unsigned long long)c_j)` で結合する。
