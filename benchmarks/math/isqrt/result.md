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
| `library3372` | OK | 5.365 ms (1.00x) |
| `sqrtl` | OK | 5.569 ms (1.04x) |
| `newton` | OK | 22.85 ms (4.26x) |
| `library3372_kth_root` | OK | 5.688 ms (1.06x) |
| `binary_search` | OK | 45.39 ms (8.46x) |

## mixed_32_64

クエリ数 $Q = 1000000$、値域 $[0, 8589934592]$ のランダムな非負整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.788 ms (1.00x) |
| `sqrtl` | OK | 5.778 ms (0.998x) |
| `newton` | OK | 22.56 ms (3.90x) |
| `library3372_kth_root` | OK | 5.872 ms (1.01x) |
| `binary_search` | OK | 46.35 ms (8.01x) |

## random_64bit

クエリ数 $Q = 1000000$、値域 $[0, 9223372036854775807]$ のランダムな非負整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.700 ms (1.00x) |
| `sqrtl` | OK | 5.799 ms (1.02x) |
| `newton` | OK | 25.51 ms (4.48x) |
| `library3372_kth_root` | OK | 5.867 ms (1.03x) |
| `binary_search` | OK | 45.38 ms (7.96x) |

## large_64bit

クエリ数 $Q = 1000000$、値域 $[4611686018427387904, 9223372036854775807]$ のランダムな非負整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.680 ms (1.00x) |
| `sqrtl` | OK | 5.901 ms (1.04x) |
| `newton` | OK | 25.96 ms (4.57x) |
| `library3372_kth_root` | OK | 5.864 ms (1.03x) |
| `binary_search` | OK | 45.28 ms (7.97x) |

## near_squares_64bit

クエリ数 $Q = 1000000$ で、平方数とその前後の値を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.705 ms (1.00x) |
| `sqrtl` | OK | 5.754 ms (1.01x) |
| `newton` | OK | 28.03 ms (4.91x) |
| `library3372_kth_root` | OK | 5.909 ms (1.04x) |
| `binary_search` | OK | 45.11 ms (7.91x) |

## random_128bit

クエリ数 $Q = 1000000$、値域 $[0, 170141183460469231731687303715884105727]$ のランダムな非負整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 17.79 ms (1.00x) |
| `sqrtl` | SKIP | - |
| `newton` | OK | 34.39 ms (1.93x) |
| `library3372_kth_root` | OK | 15.79 ms (0.888x) |
| `binary_search` | OK | 294.6 ms (16.6x) |

## large_128bit

クエリ数 $Q = 1000000$、値域 $[18446744073709551616, 170141183460469231731687303715884105727]$ のランダムな非負整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 18.02 ms (1.00x) |
| `sqrtl` | SKIP | - |
| `newton` | OK | 35.41 ms (1.97x) |
| `library3372_kth_root` | OK | 15.61 ms (0.867x) |
| `binary_search` | OK | 298.5 ms (16.6x) |

## near_squares_128bit

クエリ数 $Q = 1000000$ で、平方数とその前後の値を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 26.38 ms (1.00x) |
| `sqrtl` | SKIP | - |
| `newton` | OK | 36.35 ms (1.38x) |
| `library3372_kth_root` | OK | 24.45 ms (0.927x) |
| `binary_search` | OK | 299.3 ms (11.3x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
