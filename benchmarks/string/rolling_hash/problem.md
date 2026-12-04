# rolling_hash

## 問題文

長さ $N$ の整数列 $A = (A_0, A_1, \dots, A_{N - 1})$ と、$Q$ 個のクエリが与えられます。$i$ 番目 ($0 \leq i < Q$) のクエリは $(t_i, l_{1,i}, r_{1,i}, l_{2,i}, r_{2,i})$ で表され、以下のように処理します。

- $t_i = 0$ のとき、部分列 $A[l_{1,i}..r_{1,i})$ と $A[l_{2,i}..r_{2,i})$ が等しいか判定し、等しければ $1$、そうでなければ $0$ を答えとします。
- $t_i = 1$ のとき、部分列 $A[l_{1,i}..r_{1,i})$ と $A[l_{2,i}..r_{2,i})$ の最長共通接頭辞の長さを答えとします。

## 制約

- $1 \leq N \leq 10^6$
- $1 \leq Q \leq 10^6$
- $-10^{18} \leq A_j \leq 10^{18}$
- $t_i \in \lbrace 0, 1 \rbrace$
- $0 \leq l_{1,i} \leq r_{1,i} \leq N$
- $0 \leq l_{2,i} \leq r_{2,i} \leq N$
- 入力はすべて整数

## 入力

```plaintext
N Q
A_0 A_1 ... A_{N-1}
t_0 l1_0 r1_0 l2_0 r2_0
t_1 l1_1 r1_1 l2_1 r2_1
...
t_{Q-1} l1_{Q-1} r1_{Q-1} l2_{Q-1} r2_{Q-1}
```

## 出力

`library3372/internal/hash/hash_combine.hpp` の `hash_combine` を用いて、以下の手順で計算した 64 bit 符号なし整数値 `ans_hash` を出力する。

1. `ans_hash = 0ULL` と初期化する。
2. $i = 0, 1, \dots, Q - 1$ の順に、$i$ 番目のクエリの答え $\mathrm{ans}_i$ を `ans_hash = hash_combine(ans_hash, (unsigned long long)ans_i)` で結合する。
