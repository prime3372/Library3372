# convolution

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::convolution` の `StaticModint` 版による実装です。 |
| `library3372_int` | `library3372::convolution` の整数型配列版による実装です。 |
| `radix2_ntt` | 一般的な Radix-2 NTT による実装です。 |
| `scalar` | SIMD を使用しないスカラー版 NTT による実装です。 |
| `library3372_convolution_arbitrary_mod` | `library3372::convolution_arbitrary_mod` を用いた実装です。 |
| `naive` | 2 重ループによる $O(NM)$ 時間の素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |


## small

テストケース数 $T = 5000$、長さ $N = 20$、 $M = 20$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.362 ms (1.00x) |
| `library3372_int` | OK | 1.443 ms (1.06x) |
| `radix2_ntt` | OK | 16.04 ms (11.8x) |
| `scalar` | OK | 1.370 ms (1.01x) |
| `library3372_convolution_arbitrary_mod` | OK | 1.388 ms (1.02x) |
| `naive` | OK | 1.553 ms (1.14x) |

## crossover_21

テストケース数 $T = 5000$、長さ $N = 21$、 $M = 21$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.786 ms (1.00x) |
| `library3372_int` | OK | 1.846 ms (1.03x) |
| `radix2_ntt` | OK | 16.05 ms (8.99x) |
| `scalar` | OK | 4.084 ms (2.29x) |
| `library3372_convolution_arbitrary_mod` | OK | 1.551 ms (0.868x) |
| `naive` | OK | 1.674 ms (0.938x) |

## crossover_61

テストケース数 $T = 2000$、長さ $N = 61$、 $M = 61$ の小規模なランダム数列を反復するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.433 ms (1.00x) |
| `library3372_int` | OK | 1.489 ms (1.04x) |
| `radix2_ntt` | OK | 11.61 ms (8.11x) |
| `scalar` | OK | 3.656 ms (2.55x) |
| `library3372_convolution_arbitrary_mod` | OK | 2.605 ms (1.82x) |
| `naive` | OK | 4.207 ms (2.94x) |

## medium_2048

テストケース数 $T = 1$、長さ $N = 2048$、 $M = 2048$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 40.40 us (1.00x) |
| `library3372_int` | OK | 41.22 us (1.02x) |
| `radix2_ntt` | OK | 268.7 us (6.65x) |
| `scalar` | OK | 97.30 us (2.41x) |
| `library3372_convolution_arbitrary_mod` | OK | 148.2 us (3.67x) |
| `naive` | OK | 2.105 ms (52.1x) |

## medium

テストケース数 $T = 1$、長さ $N = 16384$、 $M = 16384$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 324.4 us (1.00x) |
| `library3372_int` | OK | 324.6 us (1.00x) |
| `radix2_ntt` | OK | 2.736 ms (8.43x) |
| `scalar` | OK | 969.1 us (2.99x) |
| `library3372_convolution_arbitrary_mod` | OK | 1.154 ms (3.56x) |
| `naive` | SKIP | - |

## pow2_plus1_256k

テストケース数 $T = 1$、長さ $N = 262145$、 $M = 262145$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 11.46 ms (1.00x) |
| `library3372_int` | OK | 11.41 ms (0.996x) |
| `radix2_ntt` | OK | 125.0 ms (10.9x) |
| `scalar` | OK | 36.09 ms (3.15x) |
| `library3372_convolution_arbitrary_mod` | OK | 32.37 ms (2.83x) |
| `naive` | SKIP | - |

## large_500k

テストケース数 $T = 1$、長さ $N = 5 \times 10^5$、 $M = 5 \times 10^5$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 12.71 ms (1.00x) |
| `library3372_int` | OK | 12.77 ms (1.00x) |
| `radix2_ntt` | OK | 123.3 ms (9.70x) |
| `scalar` | OK | 37.77 ms (2.97x) |
| `library3372_convolution_arbitrary_mod` | OK | 41.48 ms (3.26x) |
| `naive` | SKIP | - |

## unbalanced_large

テストケース数 $T = 1$、長さ $N = 2 \times 10^6$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 24.82 ms (1.00x) |
| `library3372_int` | OK | 25.00 ms (1.01x) |
| `radix2_ntt` | OK | 254.6 ms (10.3x) |
| `scalar` | OK | 80.23 ms (3.23x) |
| `library3372_convolution_arbitrary_mod` | OK | 83.30 ms (3.36x) |
| `naive` | SKIP | - |

## xlarge_2m

テストケース数 $T = 1$、長さ $N = 2 \times 10^6$、 $M = 2 \times 10^6$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 52.92 ms (1.00x) |
| `library3372_int` | OK | 53.92 ms (1.02x) |
| `radix2_ntt` | OK | 529.5 ms (10.0x) |
| `scalar` | OK | 160.2 ms (3.03x) |
| `library3372_convolution_arbitrary_mod` | OK | 179.0 ms (3.38x) |
| `naive` | SKIP | - |

## max_4m

テストケース数 $T = 1$、長さ $N = 4194304$、 $M = 4194304$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 104.4 ms (1.00x) |
| `library3372_int` | OK | 104.8 ms (1.00x) |
| `radix2_ntt` | OK | 1217 ms (11.7x) |
| `scalar` | OK | 343.8 ms (3.29x) |
| `library3372_convolution_arbitrary_mod` | OK | 357.5 ms (3.42x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
