# floor_sum

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::floor_sum` による実装です。 |
| `acl_int128` | AtCoder Library 方式の実装です。 |
| `naive` | $k = 0, \dots, N_i - 1$ を直接足し合わせる素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## random_small

クエリ数 $Q = 10000$ で、パラメータ上限が $1000$ 程度のランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 599.0 us (1.00x) |
| `acl_int128` | OK | 1.060 ms (1.77x) |
| `naive` | OK | 12.92 ms (21.6x) |

## random_32bit

クエリ数 $Q = 10^6$ で、パラメータ上限が $2147483647$ 程度のランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 153.3 ms (1.00x) |
| `acl_int128` | OK | 295.0 ms (1.92x) |
| `naive` | SKIP | - |

## random_64bit

クエリ数 $Q = 5 \times 10^5$ で、パラメータ上限が $9223372036854775807$ 程度のランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 159.8 ms (1.00x) |
| `acl_int128` | OK | 289.9 ms (1.81x) |
| `naive` | SKIP | - |

## fibonacci_32bit

クエリ数 $Q = 10^6$ で、ユークリッドの互除法に似た再帰の深さが大きくなるフィボナッチ数ベースの入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 195.9 ms (1.00x) |
| `acl_int128` | OK | 597.2 ms (3.05x) |
| `naive` | SKIP | - |

## fibonacci_64bit

クエリ数 $Q = 5 \times 10^5$ で、ユークリッドの互除法に似た再帰の深さが大きくなるフィボナッチ数ベースの入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 233.8 ms (1.00x) |
| `acl_int128` | OK | 623.5 ms (2.67x) |
| `naive` | SKIP | - |

## normalized_64bit

クエリ数 $Q = 5 \times 10^5$ で、 $A_i, B_i$ が正規化済みの大きな 64 bit 入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 158.5 ms (1.00x) |
| `acl_int128` | OK | 275.9 ms (1.74x) |
| `naive` | SKIP | - |

## edge_cases

クエリ数 $Q = 10^5$ で、 $N = 0$ や負の $A_i, B_i$ などの境界値を含むケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 23.65 ms (1.00x) |
| `acl_int128` | OK | 41.13 ms (1.74x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
