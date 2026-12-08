# mod_inv

## 問題文

素数 $M$ と正整数 $N, K$、および長さ $N$ の正整数列 $A = (A_0, A_1, \dots, A_{N - 1})$ と非負整数列 $C = (C_0, C_1, \dots, C_{N - 1})$ が与えられます。

$r = 0, 1, \dots, K - 1$ の順に、すべての $i = 0, 1, \dots, N - 1$ に対して以下の更新を行います。

1. $A_i \leftarrow (A_i^{-1} + C_i) \bmod M$ とする。
2. 更新後の $A_i$ が $0$ の場合は $A_i \leftarrow 1$ とする。

最終的な数列 $A$ を求めてください。

## 制約

- $2 \leq M \leq 2^{31} - 1$
- $M$ は素数
- $1 \leq N \leq 10^6$
- $1 \leq K \leq 10^7$
- $N \cdot K \leq 10^7$
- $1 \leq A_i < M$
- $0 \leq C_i < M$
- 入力はすべて整数

## 入力

入力は以下の形式で標準入力から与えられます。

```plaintext
M N K
A_0 A_1 ... A_{N-1}
C_0 C_1 ... C_{N-1}
```

## 出力

初期値 $h = 0$ から始め、 $i = 0, 1, \dots, N - 1$ の順に `library3372/internal/hash/hash_combine.hpp` の `hash_combine(h, A_i)` を適用して得られる 64 bit 符号なし整数を出力してください。
