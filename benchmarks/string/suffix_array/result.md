# suffix_array

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::suffix_array` による実装です。 |
| `library3372_upper` | 値の上限 `upper` を指定した `library3372::suffix_array` による実装です。 |
| `library3372_string` | `std::string` 版の `library3372::suffix_array` による実装です。 |
| `standard_sais` | 一般的な SA-IS の実装です。 |
| `scalar` | 標準的な非並列版 SA-IS の実装です。 |
| `radix_doubling` | 基数ソートを用いたダブリングによる実装です。 |
| `doubling` | `std::sort` を用いたダブリングによる実装です。 |
| `naive` | 全接尾辞を直接比較してソートする素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## small_32

テストケース数 $T = 5000$、長さ $N = 32$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 3.086 ms (1.00x) |
| `library3372_upper` | OK | 3.150 ms (1.02x) |
| `library3372_string` | OK | 2.995 ms (0.971x) |
| `standard_sais` | OK | 11.00 ms (3.56x) |
| `scalar` | OK | 3.180 ms (1.03x) |
| `radix_doubling` | OK | 4.285 ms (1.39x) |
| `doubling` | OK | 4.559 ms (1.48x) |
| `naive` | OK | 3.688 ms (1.20x) |

## crossover_33

テストケース数 $T = 5000$、長さ $N = 33$、文字種数 $26$ で、素朴法から SA-IS への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 3.708 ms (1.00x) |
| `library3372_upper` | OK | 3.755 ms (1.01x) |
| `library3372_string` | OK | 4.220 ms (1.14x) |
| `standard_sais` | OK | 11.21 ms (3.02x) |
| `scalar` | OK | 4.549 ms (1.23x) |
| `radix_doubling` | OK | 4.411 ms (1.19x) |
| `doubling` | OK | 4.692 ms (1.27x) |
| `naive` | OK | 3.807 ms (1.03x) |

## random_small

テストケース数 $T = 50$、長さ $N = 2000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.740 ms (1.00x) |
| `library3372_upper` | OK | 1.865 ms (1.07x) |
| `library3372_string` | OK | 1.723 ms (0.990x) |
| `standard_sais` | OK | 6.120 ms (3.52x) |
| `scalar` | OK | 2.540 ms (1.46x) |
| `radix_doubling` | OK | 5.382 ms (3.09x) |
| `doubling` | OK | 8.190 ms (4.71x) |
| `naive` | OK | 6.174 ms (3.55x) |

## random_ascii_large

テストケース数 $T = 1$、長さ $N = 1000000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 20.09 ms (1.00x) |
| `library3372_upper` | OK | 20.23 ms (1.01x) |
| `library3372_string` | OK | 18.58 ms (0.925x) |
| `standard_sais` | OK | 86.27 ms (4.29x) |
| `scalar` | OK | 27.33 ms (1.36x) |
| `radix_doubling` | OK | 126.4 ms (6.29x) |
| `doubling` | OK | 182.5 ms (9.08x) |
| `naive` | SKIP | - |

## random_ascii_2m

テストケース数 $T = 1$、長さ $N = 2000000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 47.19 ms (1.00x) |
| `library3372_upper` | OK | 46.87 ms (0.993x) |
| `library3372_string` | OK | 44.10 ms (0.935x) |
| `standard_sais` | OK | 196.6 ms (4.17x) |
| `scalar` | OK | 64.01 ms (1.36x) |
| `radix_doubling` | OK | 332.4 ms (7.04x) |
| `doubling` | OK | 450.8 ms (9.55x) |
| `naive` | SKIP | - |

## random_ascii_10m

テストケース数 $T = 1$、長さ $N = 10000000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 417.7 ms (1.00x) |
| `library3372_upper` | OK | 393.3 ms (0.942x) |
| `library3372_string` | OK | 390.7 ms (0.935x) |
| `standard_sais` | OK | 1736 ms (4.16x) |
| `scalar` | OK | 560.4 ms (1.34x) |
| `radix_doubling` | OK | 3255 ms (7.79x) |
| `doubling` | OK | 5938 ms (14.2x) |
| `naive` | SKIP | - |

## random_binary_large

テストケース数 $T = 1$、長さ $N = 1000000$、文字種数 $2$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 21.05 ms (1.00x) |
| `library3372_upper` | OK | 20.57 ms (0.977x) |
| `library3372_string` | OK | 19.54 ms (0.928x) |
| `standard_sais` | OK | 68.34 ms (3.25x) |
| `scalar` | OK | 28.91 ms (1.37x) |
| `radix_doubling` | OK | 106.7 ms (5.07x) |
| `doubling` | OK | 235.8 ms (11.2x) |
| `naive` | SKIP | - |

## medium_sigma_large

テストケース数 $T = 1$、長さ $N = 1000000$、文字種数 $1000$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 23.67 ms (1.00x) |
| `library3372_upper` | OK | 23.38 ms (0.988x) |
| `library3372_string` | SKIP | - |
| `standard_sais` | OK | 108.5 ms (4.59x) |
| `scalar` | OK | 29.93 ms (1.26x) |
| `radix_doubling` | OK | 115.0 ms (4.86x) |
| `doubling` | OK | 136.4 ms (5.77x) |
| `naive` | SKIP | - |

## random_1e9_large

テストケース数 $T = 1$、長さ $N = 1000000$、文字種数 $10^9$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 48.14 ms (1.00x) |
| `library3372_upper` | OK | 48.51 ms (1.01x) |
| `library3372_string` | SKIP | - |
| `standard_sais` | OK | 151.1 ms (3.14x) |
| `scalar` | OK | 52.40 ms (1.09x) |
| `radix_doubling` | OK | 102.2 ms (2.12x) |
| `doubling` | OK | 84.28 ms (1.75x) |
| `naive` | SKIP | - |

## dup_prefix_large

テストケース数 $T = 1$、長さ $N = 1000000$ で、接頭辞が重複しやすいブロック列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 26.97 ms (1.00x) |
| `library3372_upper` | OK | 27.70 ms (1.03x) |
| `library3372_string` | SKIP | - |
| `standard_sais` | OK | 23.54 ms (0.873x) |
| `scalar` | OK | 29.14 ms (1.08x) |
| `radix_doubling` | OK | 137.5 ms (5.10x) |
| `doubling` | OK | 410.5 ms (15.2x) |
| `naive` | SKIP | - |

## fibonacci_large

テストケース数 $T = 1$、長さ $N = 1000000$ のフィボナッチ文字列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 12.66 ms (1.00x) |
| `library3372_upper` | OK | 12.83 ms (1.01x) |
| `library3372_string` | OK | 11.76 ms (0.929x) |
| `standard_sais` | OK | 40.42 ms (3.19x) |
| `scalar` | OK | 15.76 ms (1.25x) |
| `radix_doubling` | OK | 205.4 ms (16.2x) |
| `doubling` | OK | 589.5 ms (46.6x) |
| `naive` | SKIP | - |

## thue_morse_large

テストケース数 $T = 1$、長さ $N = 1000000$ の Thue-Morse 列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 11.92 ms (1.00x) |
| `library3372_upper` | OK | 12.03 ms (1.01x) |
| `library3372_string` | OK | 10.76 ms (0.902x) |
| `standard_sais` | OK | 39.64 ms (3.32x) |
| `scalar` | OK | 14.16 ms (1.19x) |
| `radix_doubling` | OK | 279.2 ms (23.4x) |
| `doubling` | OK | 806.6 ms (67.7x) |
| `naive` | SKIP | - |

## periodic_large

テストケース数 $T = 1$、長さ $N = 1000000$、周期 $7$ の周期的な列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 7.181 ms (1.00x) |
| `library3372_upper` | OK | 7.222 ms (1.01x) |
| `library3372_string` | OK | 6.162 ms (0.858x) |
| `standard_sais` | OK | 29.98 ms (4.17x) |
| `scalar` | OK | 9.451 ms (1.32x) |
| `radix_doubling` | OK | 140.4 ms (19.6x) |
| `doubling` | OK | 470.9 ms (65.6x) |
| `naive` | SKIP | - |

## all_equal_large

テストケース数 $T = 1$、長さ $N = 1000000$ で、すべて同じ要素からなる列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.089 ms (1.00x) |
| `library3372_upper` | OK | 7.978 ms (3.82x) |
| `library3372_string` | OK | 6.818 ms (3.26x) |
| `standard_sais` | OK | 23.66 ms (11.3x) |
| `scalar` | OK | 2.582 ms (1.24x) |
| `radix_doubling` | OK | 90.58 ms (43.4x) |
| `doubling` | OK | 421.5 ms (202x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
