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
| `library3372` | OK | 4.66 us (1.00x) |
| `library3372_string` | OK | 5.15 us (1.11x) |
| `standard_z` | OK | 5.49 us (1.18x) |
| `library3372_rolling_hash` | OK | 36.08 us (7.74x) |
| `naive` | OK | 4.75 us (1.02x) |

## random_ascii_large

長さ $N = 2000000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.482 ms (1.00x) |
| `library3372_string` | OK | 4.914 ms (0.896x) |
| `standard_z` | OK | 5.977 ms (1.09x) |
| `library3372_rolling_hash` | OK | 36.09 ms (6.58x) |
| `naive` | SKIP | - |

## random_binary_large

長さ $N = 2000000$、文字種数 $2$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 11.67 ms (1.00x) |
| `library3372_string` | OK | 10.80 ms (0.926x) |
| `standard_z` | OK | 12.89 ms (1.10x) |
| `library3372_rolling_hash` | OK | 64.67 ms (5.54x) |
| `naive` | SKIP | - |

## biased_binary_large

長さ $N = 2000000$ で、出現文字が 1 種類に大きく偏った二値列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 8.111 ms (1.00x) |
| `library3372_string` | OK | 7.688 ms (0.948x) |
| `standard_z` | OK | 9.993 ms (1.23x) |
| `library3372_rolling_hash` | OK | 91.14 ms (11.2x) |
| `naive` | SKIP | - |

## random_1e9_large

長さ $N = 1000000$、文字種数 $10^9$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.452 ms (1.00x) |
| `library3372_string` | SKIP | - |
| `standard_z` | OK | 2.725 ms (1.11x) |
| `library3372_rolling_hash` | OK | 15.66 ms (6.39x) |
| `naive` | SKIP | - |

## fibonacci_large

長さ $N = 2000000$ のフィボナッチ文字列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.708 ms (1.00x) |
| `library3372_string` | OK | 5.187 ms (0.909x) |
| `standard_z` | OK | 9.603 ms (1.68x) |
| `library3372_rolling_hash` | OK | 70.03 ms (12.3x) |
| `naive` | SKIP | - |

## thue_morse_large

長さ $N = 2000000$ の Thue-Morse 列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.768 ms (1.00x) |
| `library3372_string` | OK | 5.166 ms (0.896x) |
| `standard_z` | OK | 9.777 ms (1.70x) |
| `library3372_rolling_hash` | OK | 63.67 ms (11.0x) |
| `naive` | SKIP | - |

## periodic_large

長さ $N = 2000000$、周期 $7$ の周期的な列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.879 ms (1.00x) |
| `library3372_string` | OK | 5.524 ms (0.940x) |
| `standard_z` | OK | 9.537 ms (1.62x) |
| `library3372_rolling_hash` | OK | 32.42 ms (5.51x) |
| `naive` | SKIP | - |

## all_equal_large

長さ $N = 2000000$ で、すべて同じ要素からなる列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 6.882 ms (1.00x) |
| `library3372_string` | OK | 6.456 ms (0.938x) |
| `standard_z` | OK | 9.726 ms (1.41x) |
| `library3372_rolling_hash` | OK | 42.20 ms (6.13x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
