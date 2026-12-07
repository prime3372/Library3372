# z_algorithm

## 問題文

長さ $N$ の非負整数列 $A = (A_0, A_1, \dots, A_{N - 1})$ が与えられます。すべての $0 \leq i < N$ について $A$ と $(A_i, A_{i + 1}, \dots, A_{N - 1})$ の最長共通接頭辞の長さ $Z_i$ を求めてください。

## 制約

- $1 \leq N \leq 2 \times 10^6$
- $0 \leq A_i \leq 10^9$
- 入力はすべて整数

## 入力

```plaintext
N
A_0 A_1 ... A_{N-1}
```

## 出力

初期値 $h = 0$ から始め、 $i = 0, 1, \dots, N - 1$ の順に `library3372/internal/hash/hash_combine.hpp` の `hash_combine(h, Z_i)` を適用して得られる 64 bit 符号なし整数を出力してください。
