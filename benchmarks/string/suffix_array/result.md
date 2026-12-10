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
| `library3372` | OK | 3.112 ms (1.00x) |
| `library3372_upper` | OK | 3.143 ms (1.01x) |
| `library3372_string` | OK | 3.011 ms (0.968x) |
| `standard_sais` | OK | 11.38 ms (3.66x) |
| `scalar` | OK | 3.254 ms (1.05x) |
| `radix_doubling` | OK | 4.492 ms (1.44x) |
| `doubling` | OK | 4.640 ms (1.49x) |
| `naive` | OK | 3.754 ms (1.21x) |

## crossover_33

テストケース数 $T = 5000$、長さ $N = 33$、文字種数 $26$ で、素朴法から SA-IS への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 3.891 ms (1.00x) |
| `library3372_upper` | OK | 3.951 ms (1.02x) |
| `library3372_string` | OK | 4.405 ms (1.13x) |
| `standard_sais` | OK | 11.81 ms (3.04x) |
| `scalar` | OK | 4.725 ms (1.21x) |
| `radix_doubling` | OK | 4.693 ms (1.21x) |
| `doubling` | OK | 4.968 ms (1.28x) |
| `naive` | OK | 3.986 ms (1.02x) |

## random_small

テストケース数 $T = 50$、長さ $N = 2000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.813 ms (1.00x) |
| `library3372_upper` | OK | 1.945 ms (1.07x) |
| `library3372_string` | OK | 1.787 ms (0.986x) |
| `standard_sais` | OK | 6.376 ms (3.52x) |
| `scalar` | OK | 2.616 ms (1.44x) |
| `radix_doubling` | OK | 5.558 ms (3.06x) |
| `doubling` | OK | 8.597 ms (4.74x) |
| `naive` | OK | 6.362 ms (3.51x) |

## random_ascii_large

長さ $N = 1000000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 20.64 ms (1.00x) |
| `library3372_upper` | OK | 20.40 ms (0.988x) |
| `library3372_string` | OK | 18.94 ms (0.917x) |
| `standard_sais` | OK | 87.55 ms (4.24x) |
| `scalar` | OK | 27.72 ms (1.34x) |
| `radix_doubling` | OK | 131.2 ms (6.36x) |
| `doubling` | OK | 193.5 ms (9.37x) |
| `naive` | SKIP | - |

## random_ascii_2m

長さ $N = 2000000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 50.89 ms (1.00x) |
| `library3372_upper` | OK | 50.22 ms (0.987x) |
| `library3372_string` | OK | 47.74 ms (0.938x) |
| `standard_sais` | OK | 210.1 ms (4.13x) |
| `scalar` | OK | 68.12 ms (1.34x) |
| `radix_doubling` | OK | 340.6 ms (6.69x) |
| `doubling` | OK | 479.6 ms (9.42x) |
| `naive` | SKIP | - |

## random_binary_large

長さ $N = 1000000$、文字種数 $2$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 22.09 ms (1.00x) |
| `library3372_upper` | OK | 22.20 ms (1.00x) |
| `library3372_string` | OK | 20.18 ms (0.913x) |
| `standard_sais` | OK | 74.47 ms (3.37x) |
| `scalar` | OK | 29.71 ms (1.34x) |
| `radix_doubling` | OK | 114.2 ms (5.17x) |
| `doubling` | OK | 247.8 ms (11.2x) |
| `naive` | SKIP | - |

## medium_sigma_large

長さ $N = 1000000$、文字種数 $1000$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 30.43 ms (1.00x) |
| `library3372_upper` | OK | 27.31 ms (0.897x) |
| `library3372_string` | SKIP | - |
| `standard_sais` | OK | 118.6 ms (3.90x) |
| `scalar` | OK | 34.19 ms (1.12x) |
| `radix_doubling` | OK | 122.6 ms (4.03x) |
| `doubling` | OK | 145.6 ms (4.78x) |
| `naive` | SKIP | - |

## random_1e9_large

長さ $N = 500000$、文字種数 $10^9$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 8.906 ms (1.00x) |
| `library3372_upper` | OK | 8.731 ms (0.980x) |
| `library3372_string` | SKIP | - |
| `standard_sais` | OK | 73.76 ms (8.28x) |
| `scalar` | OK | 9.087 ms (1.02x) |
| `radix_doubling` | OK | 48.69 ms (5.47x) |
| `doubling` | OK | 41.81 ms (4.69x) |
| `naive` | SKIP | - |

## dup_prefix_large

長さ $N = 500000$ で、接頭辞が重複しやすいブロック列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 14.23 ms (1.00x) |
| `library3372_upper` | OK | 14.37 ms (1.01x) |
| `library3372_string` | SKIP | - |
| `standard_sais` | OK | 11.88 ms (0.835x) |
| `scalar` | OK | 15.89 ms (1.12x) |
| `radix_doubling` | OK | 68.16 ms (4.79x) |
| `doubling` | OK | 198.5 ms (13.9x) |
| `naive` | SKIP | - |

## fibonacci_large

長さ $N = 1000000$ のフィボナッチ文字列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 13.71 ms (1.00x) |
| `library3372_upper` | OK | 14.58 ms (1.06x) |
| `library3372_string` | OK | 12.42 ms (0.906x) |
| `standard_sais` | OK | 43.75 ms (3.19x) |
| `scalar` | OK | 16.73 ms (1.22x) |
| `radix_doubling` | OK | 215.4 ms (15.7x) |
| `doubling` | OK | 630.0 ms (45.9x) |
| `naive` | SKIP | - |

## thue_morse_large

長さ $N = 1000000$ の Thue-Morse 列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 12.79 ms (1.00x) |
| `library3372_upper` | OK | 12.93 ms (1.01x) |
| `library3372_string` | OK | 11.14 ms (0.871x) |
| `standard_sais` | OK | 42.69 ms (3.34x) |
| `scalar` | OK | 14.88 ms (1.16x) |
| `radix_doubling` | OK | 301.6 ms (23.6x) |
| `doubling` | OK | 849.3 ms (66.4x) |
| `naive` | SKIP | - |

## periodic_large

長さ $N = 1000000$、周期 $7$ の周期的な列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 7.745 ms (1.00x) |
| `library3372_upper` | OK | 8.060 ms (1.04x) |
| `library3372_string` | OK | 6.784 ms (0.876x) |
| `standard_sais` | OK | 33.17 ms (4.28x) |
| `scalar` | OK | 10.33 ms (1.33x) |
| `radix_doubling` | OK | 154.8 ms (20.0x) |
| `doubling` | OK | 517.2 ms (66.8x) |
| `naive` | SKIP | - |

## all_equal_large

長さ $N = 1000000$ で、すべて同じ要素からなる列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.180 ms (1.00x) |
| `library3372_upper` | OK | 8.274 ms (3.80x) |
| `library3372_string` | OK | 7.001 ms (3.21x) |
| `standard_sais` | OK | 24.49 ms (11.2x) |
| `scalar` | OK | 2.706 ms (1.24x) |
| `radix_doubling` | OK | 93.43 ms (42.9x) |
| `doubling` | OK | 431.1 ms (198x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
