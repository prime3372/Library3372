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
| `library3372` | OK | 3.167 ms (1.00x) |
| `library3372_upper` | OK | 3.165 ms (1.000x) |
| `library3372_string` | OK | 2.982 ms (0.941x) |
| `standard_sais` | OK | 11.13 ms (3.52x) |
| `scalar` | OK | 3.229 ms (1.02x) |
| `radix_doubling` | OK | 4.376 ms (1.38x) |
| `doubling` | OK | 4.587 ms (1.45x) |
| `naive` | OK | 3.680 ms (1.16x) |

## crossover_33

テストケース数 $T = 5000$、長さ $N = 33$、文字種数 $26$ で、素朴法から SA-IS への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 3.827 ms (1.00x) |
| `library3372_upper` | OK | 3.860 ms (1.01x) |
| `library3372_string` | OK | 4.326 ms (1.13x) |
| `standard_sais` | OK | 11.38 ms (2.97x) |
| `scalar` | OK | 4.634 ms (1.21x) |
| `radix_doubling` | OK | 4.542 ms (1.19x) |
| `doubling` | OK | 4.779 ms (1.25x) |
| `naive` | OK | 3.820 ms (0.998x) |

## random_small

テストケース数 $T = 50$、長さ $N = 2000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.788 ms (1.00x) |
| `library3372_upper` | OK | 1.897 ms (1.06x) |
| `library3372_string` | OK | 1.763 ms (0.986x) |
| `standard_sais` | OK | 6.265 ms (3.50x) |
| `scalar` | OK | 2.572 ms (1.44x) |
| `radix_doubling` | OK | 5.477 ms (3.06x) |
| `doubling` | OK | 8.415 ms (4.71x) |
| `naive` | OK | 6.271 ms (3.51x) |

## random_ascii_large

長さ $N = 1000000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 20.08 ms (1.00x) |
| `library3372_upper` | OK | 20.70 ms (1.03x) |
| `library3372_string` | OK | 18.69 ms (0.931x) |
| `standard_sais` | OK | 88.24 ms (4.39x) |
| `scalar` | OK | 27.87 ms (1.39x) |
| `radix_doubling` | OK | 131.3 ms (6.54x) |
| `doubling` | OK | 187.9 ms (9.36x) |
| `naive` | SKIP | - |

## random_ascii_2m

長さ $N = 2000000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 47.23 ms (1.00x) |
| `library3372_upper` | OK | 48.07 ms (1.02x) |
| `library3372_string` | OK | 46.95 ms (0.994x) |
| `standard_sais` | OK | 203.7 ms (4.31x) |
| `scalar` | OK | 65.99 ms (1.40x) |
| `radix_doubling` | OK | 334.1 ms (7.07x) |
| `doubling` | OK | 454.4 ms (9.62x) |
| `naive` | SKIP | - |

## random_binary_large

長さ $N = 1000000$、文字種数 $2$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 20.61 ms (1.00x) |
| `library3372_upper` | OK | 21.07 ms (1.02x) |
| `library3372_string` | OK | 19.53 ms (0.948x) |
| `standard_sais` | OK | 71.22 ms (3.46x) |
| `scalar` | OK | 28.53 ms (1.38x) |
| `radix_doubling` | OK | 108.7 ms (5.27x) |
| `doubling` | OK | 228.5 ms (11.1x) |
| `naive` | SKIP | - |

## medium_sigma_large

長さ $N = 1000000$、文字種数 $1000$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 23.80 ms (1.00x) |
| `library3372_upper` | OK | 23.67 ms (0.995x) |
| `library3372_string` | SKIP | - |
| `standard_sais` | OK | 106.7 ms (4.48x) |
| `scalar` | OK | 30.58 ms (1.28x) |
| `radix_doubling` | OK | 115.3 ms (4.84x) |
| `doubling` | OK | 134.2 ms (5.64x) |
| `naive` | SKIP | - |

## random_1e9_large

長さ $N = 500000$、文字種数 $10^9$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 8.027 ms (1.00x) |
| `library3372_upper` | OK | 8.192 ms (1.02x) |
| `library3372_string` | SKIP | - |
| `standard_sais` | OK | 68.42 ms (8.52x) |
| `scalar` | OK | 8.518 ms (1.06x) |
| `radix_doubling` | OK | 45.72 ms (5.70x) |
| `doubling` | OK | 40.11 ms (5.00x) |
| `naive` | SKIP | - |

## dup_prefix_large

長さ $N = 500000$ で、接頭辞が重複しやすいブロック列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 13.44 ms (1.00x) |
| `library3372_upper` | OK | 13.38 ms (0.996x) |
| `library3372_string` | SKIP | - |
| `standard_sais` | OK | 10.95 ms (0.815x) |
| `scalar` | OK | 13.96 ms (1.04x) |
| `radix_doubling` | OK | 64.45 ms (4.80x) |
| `doubling` | OK | 184.2 ms (13.7x) |
| `naive` | SKIP | - |

## fibonacci_large

長さ $N = 1000000$ のフィボナッチ文字列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 13.83 ms (1.00x) |
| `library3372_upper` | OK | 13.29 ms (0.960x) |
| `library3372_string` | OK | 11.69 ms (0.845x) |
| `standard_sais` | OK | 42.66 ms (3.08x) |
| `scalar` | OK | 15.48 ms (1.12x) |
| `radix_doubling` | OK | 208.0 ms (15.0x) |
| `doubling` | OK | 592.7 ms (42.8x) |
| `naive` | SKIP | - |

## thue_morse_large

長さ $N = 1000000$ の Thue-Morse 列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 12.19 ms (1.00x) |
| `library3372_upper` | OK | 13.07 ms (1.07x) |
| `library3372_string` | OK | 11.03 ms (0.905x) |
| `standard_sais` | OK | 40.94 ms (3.36x) |
| `scalar` | OK | 14.59 ms (1.20x) |
| `radix_doubling` | OK | 294.2 ms (24.1x) |
| `doubling` | OK | 832.5 ms (68.3x) |
| `naive` | SKIP | - |

## periodic_large

長さ $N = 1000000$、周期 $7$ の周期的な列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 7.320 ms (1.00x) |
| `library3372_upper` | OK | 7.274 ms (0.994x) |
| `library3372_string` | OK | 6.227 ms (0.851x) |
| `standard_sais` | OK | 30.49 ms (4.16x) |
| `scalar` | OK | 9.648 ms (1.32x) |
| `radix_doubling` | OK | 146.2 ms (20.0x) |
| `doubling` | OK | 489.5 ms (66.9x) |
| `naive` | SKIP | - |

## all_equal_large

長さ $N = 1000000$ で、すべて同じ要素からなる列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.143 ms (1.00x) |
| `library3372_upper` | OK | 8.108 ms (3.78x) |
| `library3372_string` | OK | 6.941 ms (3.24x) |
| `standard_sais` | OK | 24.21 ms (11.3x) |
| `scalar` | OK | 2.650 ms (1.24x) |
| `radix_doubling` | OK | 92.86 ms (43.3x) |
| `doubling` | OK | 423.2 ms (197x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
