# z_algorithm

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::z_algorithm` による実装です。 |
| `library3372_string` | `std::string` 版の `library3372::z_algorithm` による実装です。 |
| `standard_z` | 標準的な Z-algorithm の実装です。 |
| `library3372_rolling_hash` | `library3372::RollingHash` の二分探索で求める $O(N \log N)$ 時間の実装です。 |
| `naive` | 各開始位置について先頭から直接比較する素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## random_small

長さ $N = 2000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 4.21 us (1.00x) |
| `library3372_string` | OK | 4.71 us (1.12x) |
| `standard_z` | OK | 4.98 us (1.18x) |
| `library3372_rolling_hash` | OK | 32.95 us (7.83x) |
| `naive` | OK | 4.31 us (1.03x) |

## random_ascii_large

長さ $N = 2 \times 10^6$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.365 ms (1.00x) |
| `library3372_string` | OK | 4.887 ms (0.911x) |
| `standard_z` | OK | 6.026 ms (1.12x) |
| `library3372_rolling_hash` | OK | 37.52 ms (6.99x) |
| `naive` | SKIP | - |

## random_binary_large

長さ $N = 2 \times 10^6$、文字種数 $2$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 11.83 ms (1.00x) |
| `library3372_string` | OK | 10.89 ms (0.921x) |
| `standard_z` | OK | 12.89 ms (1.09x) |
| `library3372_rolling_hash` | OK | 66.68 ms (5.64x) |
| `naive` | SKIP | - |

## biased_binary_large

長さ $N = 2 \times 10^6$ で、出現文字が 1 種類に大きく偏った二値列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 8.045 ms (1.00x) |
| `library3372_string` | OK | 7.612 ms (0.946x) |
| `standard_z` | OK | 9.894 ms (1.23x) |
| `library3372_rolling_hash` | OK | 93.06 ms (11.6x) |
| `naive` | SKIP | - |

## random_1e9_large

長さ $N = 10^6$、文字種数 $10^9$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.330 ms (1.00x) |
| `library3372_string` | SKIP | - |
| `standard_z` | OK | 2.649 ms (1.14x) |
| `library3372_rolling_hash` | OK | 16.00 ms (6.87x) |
| `naive` | SKIP | - |

## fibonacci_large

長さ $N = 2 \times 10^6$ のフィボナッチ文字列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.687 ms (1.00x) |
| `library3372_string` | OK | 5.249 ms (0.923x) |
| `standard_z` | OK | 9.608 ms (1.69x) |
| `library3372_rolling_hash` | OK | 72.33 ms (12.7x) |
| `naive` | SKIP | - |

## thue_morse_large

長さ $N = 2 \times 10^6$ の Thue-Morse 列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.769 ms (1.00x) |
| `library3372_string` | OK | 5.184 ms (0.899x) |
| `standard_z` | OK | 9.858 ms (1.71x) |
| `library3372_rolling_hash` | OK | 64.87 ms (11.2x) |
| `naive` | SKIP | - |

## periodic_large

長さ $N = 2 \times 10^6$、周期 $7$ の周期的な列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.654 ms (1.00x) |
| `library3372_string` | OK | 5.442 ms (0.963x) |
| `standard_z` | OK | 9.477 ms (1.68x) |
| `library3372_rolling_hash` | OK | 33.60 ms (5.94x) |
| `naive` | SKIP | - |

## all_equal_large

長さ $N = 2 \times 10^6$ で、すべて同じ要素からなる列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 6.660 ms (1.00x) |
| `library3372_string` | OK | 6.301 ms (0.946x) |
| `standard_z` | OK | 9.490 ms (1.42x) |
| `library3372_rolling_hash` | OK | 42.21 ms (6.34x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
