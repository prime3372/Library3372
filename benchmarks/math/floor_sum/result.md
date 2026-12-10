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
| `library3372` | OK | 554.0 us (1.00x) |
| `acl_int128` | OK | 986.7 us (1.78x) |
| `naive` | OK | 12.49 ms (22.6x) |

## random_32bit

クエリ数 $Q = 1000000$ で、パラメータ上限が $2147483647$ 程度のランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 145.6 ms (1.00x) |
| `acl_int128` | OK | 294.5 ms (2.02x) |
| `naive` | SKIP | - |

## random_64bit

クエリ数 $Q = 500000$ で、パラメータ上限が $9223372036854775807$ 程度のランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 162.2 ms (1.00x) |
| `acl_int128` | OK | 283.9 ms (1.75x) |
| `naive` | SKIP | - |

## fibonacci_32bit

クエリ数 $Q = 1000000$ で、ユークリッドの互除法に似た再帰の深さが大きくなるフィボナッチ数ベースの入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 196.3 ms (1.00x) |
| `acl_int128` | OK | 579.8 ms (2.95x) |
| `naive` | SKIP | - |

## fibonacci_64bit

クエリ数 $Q = 500000$ で、ユークリッドの互除法に似た再帰の深さが大きくなるフィボナッチ数ベースの入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 225.9 ms (1.00x) |
| `acl_int128` | OK | 626.8 ms (2.77x) |
| `naive` | SKIP | - |

## normalized_64bit

クエリ数 $Q = 500000$ で、 $A_i, B_i$ が正規化済みの大きな 64 bit 入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 153.4 ms (1.00x) |
| `acl_int128` | OK | 286.3 ms (1.87x) |
| `naive` | SKIP | - |

## edge_cases

クエリ数 $Q = 100000$ で、 $N = 0$ や負の $A_i, B_i$ などの境界値を含むケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 23.43 ms (1.00x) |
| `acl_int128` | OK | 42.41 ms (1.81x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
