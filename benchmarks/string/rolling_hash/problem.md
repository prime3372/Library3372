# rolling_hash

## 問題文

長さ $N$ の整数列 $A = (A_0, A_1, \dots, A_{N - 1})$ が与えられます。以下の $Q$ 個のクエリを順に処理してください。

- `0 l_1 r_1 l_2 r_2`: 2 つの連続部分列 $A_{l_1}, \dots, A_{r_1 - 1}$ と $A_{l_2}, \dots, A_{r_2 - 1}$ が等しいか判定し、等しければ $1$、そうでなければ $0$ を記録します。
- `1 l_1 r_1 l_2 r_2`: 2 つの連続部分列 $A_{l_1}, \dots, A_{r_1 - 1}$ と $A_{l_2}, \dots, A_{r_2 - 1}$ の最長共通接頭辞の長さを記録します。

## 制約

- $1 \leq N \leq 10^6$
- $1 \leq Q \leq 10^6$
- $-10^{18} \leq A_j \leq 10^{18}$
- $0 \leq l_1 \leq r_1 \leq N$
- $0 \leq l_2 \leq r_2 \leq N$
- 入力はすべて整数

## 入力

```plaintext
N Q
A_0 A_1 ... A_{N-1}
query_0
query_1
...
query_{Q-1}
```

## 出力

`library3372/internal/hash/hash_combine.hpp` の `hash_combine` を用いて、以下の手順で計算した 64 bit 符号なし整数値 `ans_hash` を出力する。

1. `ans_hash = 0ULL` と初期化する。
2. $i = 0, 1, \dots, Q - 1$ の順に $i$ 番目のクエリの答え $\mathrm{ans}_i$ を `ans_hash = hash_combine(ans_hash, (unsigned long long)ans_i)` で結合する。
