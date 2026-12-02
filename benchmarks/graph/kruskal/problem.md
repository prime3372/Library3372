# kruskal

## 問題文

$N$ 頂点 $M$ 辺の重み付き無向グラフが与えられます。最小全域森を構成する辺の本数 $K$ と、最小全域森のコストの総和 $C$ を求めてください。

## 制約

- $1 \leq N \leq 10^6$
- $0 \leq M \leq 2 \times 10^6$
- $0 \leq u_i, v_i < N$
- $-10^9 \leq w_i \leq 10^9$
- 最小全域森のコストおよび構築過程の部分和が符号付き 64 bit 整数型に収まる

## 入力

```plaintext
N M
u_0 v_0 w_0
u_1 v_1 w_1
...
u_{M-1} v_{M-1} w_{M-1}
```

## 出力

`library3372/internal/hash/hash_combine.hpp` の `hash_combine` を用いて、以下の手順で計算した 64 bit 符号なし整数値 `ans_hash` を出力する。

1. `ans_hash = hash_combine(0ULL, (unsigned long long)K)` と初期化する。
2. `ans_hash = hash_combine(ans_hash, (unsigned long long)C)` とする。
