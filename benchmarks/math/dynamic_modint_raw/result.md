# dynamic_modint_raw

| 解答プログラム | 説明 |
| --- | --- |
| `library3372_dynamic_modint_raw` | `DynamicModint::raw` を用いる実装です。 |
| `library3372_dynamic_modint_constructor` | 毎回剰余を取る通常のコンストラクタを用いる実装です。 |
| `raw_u32` | 通常の 32 bit 符号なし整数で同等の計算を行う比較実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## cache_small

配列長 $N = 4096$、反復回数 $K = 100000$ のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_dynamic_modint_raw` | OK | 117.9 ms (1.00x) |
| `library3372_dynamic_modint_constructor` | OK | 350.8 ms (2.97x) |
| `raw_u32` | OK | 24.75 ms (0.210x) |

## medium

配列長 $N = 100000$、反復回数 $K = 4000$ のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_dynamic_modint_raw` | OK | 118.8 ms (1.00x) |
| `library3372_dynamic_modint_constructor` | OK | 348.3 ms (2.93x) |
| `raw_u32` | OK | 37.25 ms (0.314x) |

## large

配列長 $N = 1000000$、反復回数 $K = 400$ のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_dynamic_modint_raw` | OK | 131.5 ms (1.00x) |
| `library3372_dynamic_modint_constructor` | OK | 354.5 ms (2.70x) |
| `raw_u32` | OK | 80.92 ms (0.615x) |

## xlarge_bw

配列長 $N = 10000000$、反復回数 $K = 40$ のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_dynamic_modint_raw` | OK | 246.0 ms (1.00x) |
| `library3372_dynamic_modint_constructor` | OK | 386.4 ms (1.57x) |
| `raw_u32` | OK | 199.7 ms (0.812x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
