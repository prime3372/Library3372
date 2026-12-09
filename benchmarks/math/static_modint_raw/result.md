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
| `library3372_static_modint_raw` | OK | 57.01 ms (1.00x) |
| `library3372_static_modint_constructor` | OK | 101.7 ms (1.78x) |
| `raw_u32` | OK | 25.62 ms (0.449x) |

## medium

配列長 $N = 100000$、反復回数 $K = 4000$ のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint_raw` | OK | 55.85 ms (1.00x) |
| `library3372_static_modint_constructor` | OK | 110.7 ms (1.98x) |
| `raw_u32` | OK | 37.41 ms (0.670x) |

## large

配列長 $N = 1000000$、反復回数 $K = 400$ のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint_raw` | OK | 74.81 ms (1.00x) |
| `library3372_static_modint_constructor` | OK | 104.4 ms (1.39x) |
| `raw_u32` | OK | 78.58 ms (1.05x) |

## xlarge_bw

配列長 $N = 10000000$、反復回数 $K = 40$ のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint_raw` | OK | 203.6 ms (1.00x) |
| `library3372_static_modint_constructor` | OK | 212.4 ms (1.04x) |
| `raw_u32` | OK | 192.3 ms (0.944x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
