# enumerate_quotients

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::enumerate_quotients` による実装です。 |
| `simple_64bit` | 64 bit 除算をそのまま行う一般的な実装です。 |
| `naive` | $x = 1, \dots, A_i$ をすべて試す素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## very_small

クエリ数 $Q = 10000$、値域 $[0, 10000]$ のランダムな整数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 10.54 ms (1.00x) |
| `simple_64bit` | OK | 17.51 ms (1.66x) |
| `naive` | OK | 132.5 ms (12.6x) |

## small_many

クエリ数 $Q = 20000$、値域 $[0, 1000000]$ のランダムな整数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 225.5 ms (1.00x) |
| `simple_64bit` | OK | 332.0 ms (1.47x) |
| `naive` | SKIP | - |

## medium_32bit

クエリ数 $Q = 300$、値域 $[100000000, 4294967295]$ のランダムな整数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 230.2 ms (1.00x) |
| `simple_64bit` | OK | 359.8 ms (1.56x) |
| `naive` | SKIP | - |

## mixed_32_64

クエリ数 $Q = 400$、値域 $[4294967200, 4294967400]$ のランダムな整数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 475.0 ms (1.00x) |
| `simple_64bit` | OK | 934.1 ms (1.97x) |
| `naive` | SKIP | - |

## medium_64bit

クエリ数 $Q = 200$、値域 $[4294967296, 10000000000]$ のランダムな整数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 317.3 ms (1.00x) |
| `simple_64bit` | OK | 773.7 ms (2.44x) |
| `naive` | SKIP | - |

## large_single

クエリ数 $Q = 1$、値域 $[10000000000000, 10000000000000]$ のランダムな整数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 65.85 ms (1.00x) |
| `simple_64bit` | OK | 149.0 ms (2.26x) |
| `naive` | SKIP | - |

## large_single_1e14

クエリ数 $Q = 1$、値域 $[100000000000000, 100000000000000]$ のランダムな整数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 193.3 ms (1.00x) |
| `simple_64bit` | OK | 511.4 ms (2.64x) |
| `naive` | SKIP | - |

## squares_and_near

クエリ数 $Q = 300$ で、平方数とその前後の整数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 250.1 ms (1.00x) |
| `simple_64bit` | OK | 378.7 ms (1.51x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
