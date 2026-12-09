# disjoint_sparse_table_heavy_op

## 問題文

長さ $N$ の配列 $F_0, F_1, \dots, F_{N-1}$ があります。各要素 $F_i$ は $K$ 個の一次関数の組 $(f_{i,0}, f_{i,1}, \dots, f_{i,K-1})$ であり、各一次関数は $f_{i,j}(x) = (a_{i,j} x + b_{i,j}) \bmod 998244353$ で与えられます。

以下の $Q$ 個のクエリに答えてください。

- `l r`: 各 $j = 0, 1, \dots, K - 1$ について、合成関数 $g_j(x) = (f_{r - 1, j} \circ \dots \circ f_{l + 1, j} \circ f_{l, j})(x) = (c_j x + d_j) \bmod 998244353$ の係数 $(c_j, d_j)$ を求める。ただし $l = r$ のときはすべての $j$ について $(1, 0)$ とする。

## 制約

- $1 \leq N \leq 2 \times 10^5$
- $1 \leq Q \leq 10^6$
- $K \in \lbrace 1, 2, 4, 8, 16, 32, 64 \rbrace$
- $0 \leq a_{i,j}, b_{i,j} < 998244353$
- $0 \leq l \leq r \leq N$

## 入力

```plaintext
N Q K
a_{0,0} b_{0,0} a_{0,1} b_{0,1} ... a_{0,K-1} b_{0,K-1}
a_{1,0} b_{1,0} a_{1,1} b_{1,1} ... a_{1,K-1} b_{1,K-1}
...
a_{N-1,0} b_{N-1,0} a_{N-1,1} b_{N-1,1} ... a_{N-1,K-1} b_{N-1,K-1}
l_0 r_0
l_1 r_1
...
l_{Q-1} r_{Q-1}
```

## 出力

`library3372/internal/hash/hash_combine.hpp` の `hash_combine` を用いて、以下の手順で計算した 64 bit 符号なし整数値 `ans_hash` を出力する。

1. `ans_hash = 0` と初期化する。
2. 各クエリについて、 $j = 0, 1, \dots, K - 1$ の順に以下の通り結合する。
   - `ans_hash = hash_combine(ans_hash, (unsigned long long)c_j)`
   - `ans_hash = hash_combine(ans_hash, (unsigned long long)d_j)`
