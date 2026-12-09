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

テストケース数 $T = 5000$、長さ $N = 32$、文字種数 26 のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 3.090 ms (1.00x) |
| `library3372_upper` | OK | 3.170 ms (1.03x) |
| `library3372_string` | OK | 3.068 ms (0.993x) |
| `standard_sais` | OK | 11.35 ms (3.67x) |
| `scalar` | OK | 3.259 ms (1.05x) |
| `radix_doubling` | OK | 4.501 ms (1.46x) |
| `doubling` | OK | 4.669 ms (1.51x) |
| `naive` | OK | 3.778 ms (1.22x) |

## crossover_33

テストケース数 $T = 5000$、長さ $N = 33$、文字種数 26 で、素朴法から SA-IS への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 3.990 ms (1.00x) |
| `library3372_upper` | OK | 3.930 ms (0.985x) |
| `library3372_string` | OK | 4.404 ms (1.10x) |
| `standard_sais` | OK | 11.74 ms (2.94x) |
| `scalar` | OK | 4.705 ms (1.18x) |
| `radix_doubling` | OK | 4.664 ms (1.17x) |
| `doubling` | OK | 4.940 ms (1.24x) |
| `naive` | OK | 3.915 ms (0.981x) |

## random_small

テストケース数 $T = 50$、長さ $N = 2000$、文字種数 26 のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.783 ms (1.00x) |
| `library3372_upper` | OK | 1.925 ms (1.08x) |
| `library3372_string` | OK | 1.761 ms (0.987x) |
| `standard_sais` | OK | 6.329 ms (3.55x) |
| `scalar` | OK | 2.593 ms (1.45x) |
| `radix_doubling` | OK | 5.568 ms (3.12x) |
| `doubling` | OK | 8.457 ms (4.74x) |
| `naive` | OK | 6.348 ms (3.56x) |

## random_ascii_large

長さ $N = 1000000$、文字種数 26 のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 20.91 ms (1.00x) |
| `library3372_upper` | OK | 20.57 ms (0.983x) |
| `library3372_string` | OK | 19.94 ms (0.954x) |
| `standard_sais` | OK | 91.63 ms (4.38x) |
| `scalar` | OK | 28.41 ms (1.36x) |
| `radix_doubling` | OK | 130.4 ms (6.24x) |
| `doubling` | OK | 188.9 ms (9.03x) |
| `naive` | SKIP | - |

## random_ascii_2m

長さ $N = 2000000$、文字種数 26 のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 44.19 ms (1.00x) |
| `library3372_upper` | OK | 44.64 ms (1.01x) |
| `library3372_string` | OK | 41.01 ms (0.928x) |
| `standard_sais` | OK | 206.5 ms (4.67x) |
| `scalar` | OK | 61.41 ms (1.39x) |
| `radix_doubling` | OK | 318.7 ms (7.21x) |
| `doubling` | OK | 463.7 ms (10.5x) |
| `naive` | SKIP | - |

## random_binary_large

長さ $N = 1000000$、文字種数 2 のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 20.99 ms (1.00x) |
| `library3372_upper` | OK | 21.25 ms (1.01x) |
| `library3372_string` | OK | 20.01 ms (0.954x) |
| `standard_sais` | OK | 69.98 ms (3.33x) |
| `scalar` | OK | 28.91 ms (1.38x) |
| `radix_doubling` | OK | 122.1 ms (5.82x) |
| `doubling` | OK | 233.2 ms (11.1x) |
| `naive` | SKIP | - |

## medium_sigma_large

長さ $N = 1000000$、文字種数 1000 のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 23.96 ms (1.00x) |
| `library3372_upper` | OK | 24.66 ms (1.03x) |
| `library3372_string` | SKIP | - |
| `standard_sais` | OK | 107.8 ms (4.50x) |
| `scalar` | OK | 32.78 ms (1.37x) |
| `radix_doubling` | OK | 130.9 ms (5.46x) |
| `doubling` | OK | 159.5 ms (6.66x) |
| `naive` | SKIP | - |

## random_1e9_large

長さ $N = 500000$、文字種数 1000000000 のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 8.433 ms (1.00x) |
| `library3372_upper` | OK | 8.504 ms (1.01x) |
| `library3372_string` | SKIP | - |
| `standard_sais` | OK | 69.70 ms (8.27x) |
| `scalar` | OK | 8.493 ms (1.01x) |
| `radix_doubling` | OK | 45.73 ms (5.42x) |
| `doubling` | OK | 38.81 ms (4.60x) |
| `naive` | SKIP | - |

## dup_prefix_large

長さ $N = 500000$ で、接頭辞が重複しやすいブロック列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 13.51 ms (1.00x) |
| `library3372_upper` | OK | 13.57 ms (1.00x) |
| `library3372_string` | SKIP | - |
| `standard_sais` | OK | 11.39 ms (0.843x) |
| `scalar` | OK | 14.28 ms (1.06x) |
| `radix_doubling` | OK | 61.74 ms (4.57x) |
| `doubling` | OK | 181.9 ms (13.5x) |
| `naive` | SKIP | - |

## fibonacci_large

長さ $N = 1000000$ のフィボナッチ文字列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 12.89 ms (1.00x) |
| `library3372_upper` | OK | 13.23 ms (1.03x) |
| `library3372_string` | OK | 12.11 ms (0.940x) |
| `standard_sais` | OK | 42.78 ms (3.32x) |
| `scalar` | OK | 16.20 ms (1.26x) |
| `radix_doubling` | OK | 206.2 ms (16.0x) |
| `doubling` | OK | 593.0 ms (46.0x) |
| `naive` | SKIP | - |

## thue_morse_large

長さ $N = 1000000$ の Thue-Morse 列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 12.21 ms (1.00x) |
| `library3372_upper` | OK | 12.65 ms (1.04x) |
| `library3372_string` | OK | 11.38 ms (0.932x) |
| `standard_sais` | OK | 41.33 ms (3.39x) |
| `scalar` | OK | 14.88 ms (1.22x) |
| `radix_doubling` | OK | 292.0 ms (23.9x) |
| `doubling` | OK | 828.6 ms (67.9x) |
| `naive` | SKIP | - |

## periodic_large

長さ $N = 1000000$、周期 7 の周期的な列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 7.136 ms (1.00x) |
| `library3372_upper` | OK | 7.421 ms (1.04x) |
| `library3372_string` | OK | 6.297 ms (0.882x) |
| `standard_sais` | OK | 31.03 ms (4.35x) |
| `scalar` | OK | 9.738 ms (1.36x) |
| `radix_doubling` | OK | 142.4 ms (20.0x) |
| `doubling` | OK | 474.3 ms (66.5x) |
| `naive` | SKIP | - |

## all_equal_large

長さ $N = 1000000$ で、すべて同じ要素からなる列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.338 ms (1.00x) |
| `library3372_upper` | OK | 8.489 ms (3.63x) |
| `library3372_string` | OK | 7.285 ms (3.12x) |
| `standard_sais` | OK | 24.66 ms (10.5x) |
| `scalar` | OK | 2.878 ms (1.23x) |
| `radix_doubling` | OK | 91.41 ms (39.1x) |
| `doubling` | OK | 429.2 ms (184x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
