# lcp_array

## 問題文

長さ $N$ の非負整数列 $A = (A_0, A_1, \dots, A_{N - 1})$ とその Suffix Array $\mathrm{sa} = (\mathrm{sa}_0, \mathrm{sa}_1, \dots, \mathrm{sa}_{N - 1})$ が与えられます。長さ $N - 1$ の LCP Array $\mathrm{lcp} = (\mathrm{lcp}_0, \mathrm{lcp}_1, \dots, \mathrm{lcp}_{N - 2})$ を求めてください。

すなわち、すべての $0 \leq i < N - 1$ について $(A_{\mathrm{sa}_i}, \dots, A_{N - 1})$ と $(A_{\mathrm{sa}_{i + 1}}, \dots, A_{N - 1})$ の最長共通接頭辞の長さ $\mathrm{lcp}_i$ を求めてください。

## 制約

- $1 \leq N \leq 2 \times 10^6$
- $0 \leq A_i \leq 10^9$
- $\mathrm{sa}$ は $A$ の Suffix Array
- 入力はすべて整数

## 入力

```plaintext
N
A_0 A_1 ... A_{N-1}
sa_0 sa_1 ... sa_{N-1}
```

## 出力

`library3372/internal/hash/hash_combine.hpp` の `hash_combine` を用いて、以下の手順で計算した 64 bit 符号なし整数値 `ans_hash` を出力する。

1. `ans_hash = 0ULL` と初期化する。
2. $i = 0, 1, \dots, N - 2$ の順に `ans_hash = hash_combine(ans_hash, (unsigned long long)lcp_i)` で結合する。
