# isqrt

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::isqrt` による実装です。 |
| `sqrtl` | 標準ライブラリの `std::sqrtl` と補正を組み合わせた実装です。 |
| `newton` | ニュートン法による実装です。 |
| `library3372_kth_root` | `library3372::kth_root(A_i, 2)` を呼び出す実装です。 |
| `binary_search` | 二分探索による実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## random_32bit

クエリ数 $Q = 1000000$、値域 $[0, 2147483647]$ のランダムな非負整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.684 ms (1.00x) |
| `sqrtl` | OK | 5.754 ms (1.01x) |
| `newton` | OK | 23.16 ms (4.07x) |
| `library3372_kth_root` | OK | 5.938 ms (1.04x) |
| `binary_search` | OK | 46.51 ms (8.18x) |

## mixed_32_64

クエリ数 $Q = 1000000$、値域 $[0, 8589934592]$ のランダムな非負整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.776 ms (1.00x) |
| `sqrtl` | OK | 5.790 ms (1.00x) |
| `newton` | OK | 22.80 ms (3.95x) |
| `library3372_kth_root` | OK | 5.921 ms (1.03x) |
| `binary_search` | OK | 47.08 ms (8.15x) |

## random_64bit

クエリ数 $Q = 1000000$、値域 $[0, 9223372036854775807]$ のランダムな非負整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.682 ms (1.00x) |
| `sqrtl` | OK | 5.789 ms (1.02x) |
| `newton` | OK | 26.55 ms (4.67x) |
| `library3372_kth_root` | OK | 5.854 ms (1.03x) |
| `binary_search` | OK | 47.46 ms (8.35x) |

## large_64bit

クエリ数 $Q = 1000000$、値域 $[4611686018427387904, 9223372036854775807]$ のランダムな非負整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.712 ms (1.00x) |
| `sqrtl` | OK | 5.800 ms (1.02x) |
| `newton` | OK | 26.99 ms (4.72x) |
| `library3372_kth_root` | OK | 5.876 ms (1.03x) |
| `binary_search` | OK | 47.12 ms (8.25x) |

## near_squares_64bit

クエリ数 $Q = 1000000$ で、平方数とその前後の値を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.788 ms (1.00x) |
| `sqrtl` | OK | 5.951 ms (1.03x) |
| `newton` | OK | 28.98 ms (5.01x) |
| `library3372_kth_root` | OK | 5.884 ms (1.02x) |
| `binary_search` | OK | 46.84 ms (8.09x) |

## random_128bit

クエリ数 $Q = 1000000$、値域 $[0, 170141183460469231731687303715884105727]$ のランダムな非負整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 18.98 ms (1.00x) |
| `sqrtl` | SKIP | - |
| `newton` | OK | 34.44 ms (1.81x) |
| `library3372_kth_root` | OK | 15.75 ms (0.830x) |
| `binary_search` | OK | 300.7 ms (15.8x) |

## large_128bit

クエリ数 $Q = 1000000$、値域 $[18446744073709551616, 170141183460469231731687303715884105727]$ のランダムな非負整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 17.76 ms (1.00x) |
| `sqrtl` | SKIP | - |
| `newton` | OK | 35.26 ms (1.99x) |
| `library3372_kth_root` | OK | 15.95 ms (0.898x) |
| `binary_search` | OK | 305.3 ms (17.2x) |

## near_squares_128bit

クエリ数 $Q = 1000000$ で、平方数とその前後の値を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 27.24 ms (1.00x) |
| `sqrtl` | SKIP | - |
| `newton` | OK | 37.08 ms (1.36x) |
| `library3372_kth_root` | OK | 24.46 ms (0.898x) |
| `binary_search` | OK | 302.3 ms (11.1x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
