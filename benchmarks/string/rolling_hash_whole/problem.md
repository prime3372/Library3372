# rolling_hash_whole

## 問題文

長さ $L$ の整数列のペア $(A_i, B_i)$ が $T$ 組与えられます。各 $i = 0, 1, \dots, T - 1$ について、 $A_i$ と $B_i$ が列全体として一致する場合は $1$、そうでない場合は $0$ を記録してください。

## 制約

- $1 \leq T \leq 2 \times 10^5$
- $1 \leq L \leq 2 \times 10^5$
- $T \times L \leq 2 \times 10^6$
- $-10^{18} \leq A_{i, j}, B_{i, j} \leq 10^{18}$
- 入力はすべて整数

## 入力

```plaintext
T L
A_{0, 0} ... A_{0, L-1}
B_{0, 0} ... B_{0, L-1}
...
A_{T-1, 0} ... A_{T-1, L-1}
B_{T-1, 0} ... B_{T-1, L-1}
```

## 出力

`library3372/internal/hash/hash_combine.hpp` の `hash_combine` を用いて、以下の手順で計算した 64 bit 符号なし整数値 `ans_hash` を出力する。

1. `ans_hash = 0ULL` と初期化する。
2. $i = 0, 1, \dots, T - 1$ の順に $i$ 番目のペアの判定結果 $\mathrm{ans}_i$ を `ans_hash = hash_combine(ans_hash, (unsigned long long)ans_i)` で結合する。
