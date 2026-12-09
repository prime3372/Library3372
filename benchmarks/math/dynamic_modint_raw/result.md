# dynamic_modint_raw

| 解答プログラム | 説明 |
| --- | --- |
| `library3372_dynamic_modint_raw` | `DynamicModInt::raw` を用いる実装です。 |
| `library3372_dynamic_modint_constructor` | 毎回剰余を取る通常のコンストラクタを用いる実装です。 |
| `raw_u32` | 通常の 32 bit 符号なし整数で同等の計算を行う比較実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## cache_small

配列長 $N = 4096$、反復回数 $K = 100000$ のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_dynamic_modint_raw` | OK | 105.4 ms (1.00x) |
| `library3372_dynamic_modint_constructor` | OK | 340.8 ms (3.24x) |
| `raw_u32` | OK | 23.36 ms (0.222x) |

## medium

配列長 $N = 100000$、反復回数 $K = 4000$ のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_dynamic_modint_raw` | OK | 113.7 ms (1.00x) |
| `library3372_dynamic_modint_constructor` | OK | 327.4 ms (2.88x) |
| `raw_u32` | OK | 34.82 ms (0.306x) |

## large

配列長 $N = 1000000$、反復回数 $K = 400$ のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_dynamic_modint_raw` | OK | 120.0 ms (1.00x) |
| `library3372_dynamic_modint_constructor` | OK | 330.7 ms (2.75x) |
| `raw_u32` | OK | 77.26 ms (0.644x) |

## xlarge_bw

配列長 $N = 10000000$、反復回数 $K = 40$ のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_dynamic_modint_raw` | OK | 240.1 ms (1.00x) |
| `library3372_dynamic_modint_constructor` | OK | 382.1 ms (1.59x) |
| `raw_u32` | OK | 199.7 ms (0.832x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
