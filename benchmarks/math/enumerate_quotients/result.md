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
| `library3372` | OK | 10.28 ms (1.00x) |
| `simple_64bit` | OK | 16.95 ms (1.65x) |
| `naive` | OK | 129.9 ms (12.6x) |

## small_many

クエリ数 $Q = 20000$、値域 $[0, 1000000]$ のランダムな整数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 224.7 ms (1.00x) |
| `simple_64bit` | OK | 324.0 ms (1.44x) |
| `naive` | SKIP | - |

## medium_32bit

クエリ数 $Q = 300$、値域 $[100000000, 4294967295]$ のランダムな整数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 228.6 ms (1.00x) |
| `simple_64bit` | OK | 337.5 ms (1.48x) |
| `naive` | SKIP | - |

## mixed_32_64

クエリ数 $Q = 400$、値域 $[4294967200, 4294967400]$ のランダムな整数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 466.2 ms (1.00x) |
| `simple_64bit` | OK | 1057 ms (2.27x) |
| `naive` | SKIP | - |

## medium_64bit

クエリ数 $Q = 200$、値域 $[4294967296, 10000000000]$ のランダムな整数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 317.1 ms (1.00x) |
| `simple_64bit` | OK | 746.4 ms (2.35x) |
| `naive` | SKIP | - |

## large_single

クエリ数 $Q = 1$、値域 $[10000000000000, 10000000000000]$ のランダムな整数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 59.08 ms (1.00x) |
| `simple_64bit` | OK | 144.8 ms (2.45x) |
| `naive` | SKIP | - |

## large_single_1e14

クエリ数 $Q = 1$、値域 $[100000000000000, 100000000000000]$ のランダムな整数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 187.5 ms (1.00x) |
| `simple_64bit` | OK | 507.0 ms (2.70x) |
| `naive` | SKIP | - |

## squares_and_near

クエリ数 $Q = 300$ で、平方数とその前後の整数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 254.1 ms (1.00x) |
| `simple_64bit` | OK | 384.9 ms (1.51x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
