# rolling_hash_whole

| 解答プログラム | 説明 |
| --- | --- |
| `library3372_rolling_hash_hash` | `library3372::RollingHash::hash` を用いて配列を確保せず列全体のハッシュ値を計算する実装です。 |
| `library3372_rolling_hash_get` | `library3372::RollingHash` のインスタンスを構築して `get(0, L)` を呼ぶ実装です。 |
| `naive` | 列全体を先頭から順に比較する素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## short_many

ペア数 $T = 100000$、列長 $L = 16$ で、列全体の一致判定を行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_rolling_hash_hash` | OK | 18.26 ms (1.00x) |
| `library3372_rolling_hash_get` | OK | 22.70 ms (1.24x) |
| `naive` | OK | 1.968 ms (0.108x) |

## medium

ペア数 $T = 2000$、列長 $L = 1000$ で、列全体の一致判定を行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_rolling_hash_hash` | OK | 16.80 ms (1.00x) |
| `library3372_rolling_hash_get` | OK | 25.02 ms (1.49x) |
| `naive` | OK | 1.218 ms (0.0725x) |

## long_few

ペア数 $T = 20$、列長 $L = 100000$ で、列全体の一致判定を行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_rolling_hash_hash` | OK | 20.92 ms (1.00x) |
| `library3372_rolling_hash_get` | OK | 38.56 ms (1.84x) |
| `naive` | OK | 1.204 ms (0.0576x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
