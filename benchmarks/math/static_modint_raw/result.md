# static_modint_raw

| 解答プログラム | 説明 |
| --- | --- |
| `library3372_static_modint_raw` | `StaticModint::raw` を用いる実装です。 |
| `library3372_static_modint_constructor` | 毎回剰余を取る通常のコンストラクタを用いる実装です。 |
| `raw_u32` | 通常の 32 bit 符号なし整数で同等の計算を行う比較実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## cache_small

配列長 $N = 4096$、反復回数 $K = 100000$ のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint_raw` | OK | 53.57 ms (1.00x) |
| `library3372_static_modint_constructor` | OK | 103.4 ms (1.93x) |
| `raw_u32` | OK | 23.63 ms (0.441x) |

## medium

配列長 $N = 100000$、反復回数 $K = 4000$ のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint_raw` | OK | 54.87 ms (1.00x) |
| `library3372_static_modint_constructor` | OK | 99.89 ms (1.82x) |
| `raw_u32` | OK | 34.98 ms (0.638x) |

## large

配列長 $N = 1000000$、反復回数 $K = 400$ のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint_raw` | OK | 74.09 ms (1.00x) |
| `library3372_static_modint_constructor` | OK | 104.3 ms (1.41x) |
| `raw_u32` | OK | 78.88 ms (1.06x) |

## xlarge_bw

配列長 $N = 10000000$、反復回数 $K = 40$ のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint_raw` | OK | 202.8 ms (1.00x) |
| `library3372_static_modint_constructor` | OK | 211.7 ms (1.04x) |
| `raw_u32` | OK | 191.2 ms (0.943x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
