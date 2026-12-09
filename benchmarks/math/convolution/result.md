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
| `library3372` | OK | 1.411 ms (1.00x) |
| `library3372_int` | OK | 1.464 ms (1.04x) |
| `radix2_ntt` | OK | 16.41 ms (11.6x) |
| `scalar` | OK | 1.414 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 1.556 ms (1.10x) |
| `naive` | OK | 1.588 ms (1.13x) |

## crossover_21

テストケース数 $T = 5000$、長さ $N = 21$、 $M = 21$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.779 ms (1.00x) |
| `library3372_int` | OK | 1.864 ms (1.05x) |
| `radix2_ntt` | OK | 15.88 ms (8.93x) |
| `scalar` | OK | 4.101 ms (2.31x) |
| `library3372_convolution_arbitrary_mod` | OK | 1.666 ms (0.936x) |
| `naive` | OK | 1.637 ms (0.920x) |

## crossover_61

テストケース数 $T = 2000$、長さ $N = 61$、 $M = 61$ の小規模なランダム数列を反復するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.441 ms (1.00x) |
| `library3372_int` | OK | 1.516 ms (1.05x) |
| `radix2_ntt` | OK | 11.97 ms (8.31x) |
| `scalar` | OK | 3.712 ms (2.58x) |
| `library3372_convolution_arbitrary_mod` | OK | 6.785 ms (4.71x) |
| `naive` | OK | 4.290 ms (2.98x) |

## medium_2048

長さ $N = 2048$、 $M = 2048$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 37.30 us (1.00x) |
| `library3372_int` | OK | 37.68 us (1.01x) |
| `radix2_ntt` | OK | 252.7 us (6.78x) |
| `scalar` | OK | 93.35 us (2.50x) |
| `library3372_convolution_arbitrary_mod` | OK | 135.6 us (3.63x) |
| `naive` | OK | 2.021 ms (54.2x) |

## medium

長さ $N = 16384$、 $M = 16384$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 307.4 us (1.00x) |
| `library3372_int` | OK | 308.6 us (1.00x) |
| `radix2_ntt` | OK | 2.613 ms (8.50x) |
| `scalar` | OK | 929.7 us (3.02x) |
| `library3372_convolution_arbitrary_mod` | OK | 1.091 ms (3.55x) |
| `naive` | SKIP | - |

## pow2_plus1_256k

長さ $N = 262145$、 $M = 262145$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 11.75 ms (1.00x) |
| `library3372_int` | OK | 11.11 ms (0.946x) |
| `radix2_ntt` | OK | 120.6 ms (10.3x) |
| `scalar` | OK | 36.11 ms (3.07x) |
| `library3372_convolution_arbitrary_mod` | OK | 31.74 ms (2.70x) |
| `naive` | SKIP | - |

## large_500k

長さ $N = 500000$、 $M = 500000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 12.28 ms (1.00x) |
| `library3372_int` | OK | 12.14 ms (0.989x) |
| `radix2_ntt` | OK | 119.8 ms (9.76x) |
| `scalar` | OK | 36.05 ms (2.94x) |
| `library3372_convolution_arbitrary_mod` | OK | 39.36 ms (3.21x) |
| `naive` | SKIP | - |

## unbalanced_large

長さ $N = 2000000$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 24.55 ms (1.00x) |
| `library3372_int` | OK | 24.23 ms (0.987x) |
| `radix2_ntt` | OK | 257.8 ms (10.5x) |
| `scalar` | OK | 79.32 ms (3.23x) |
| `library3372_convolution_arbitrary_mod` | OK | 82.48 ms (3.36x) |
| `naive` | SKIP | - |

## xlarge_2m

長さ $N = 2000000$、 $M = 2000000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 51.92 ms (1.00x) |
| `library3372_int` | OK | 52.28 ms (1.01x) |
| `radix2_ntt` | OK | 538.4 ms (10.4x) |
| `scalar` | OK | 155.2 ms (2.99x) |
| `library3372_convolution_arbitrary_mod` | OK | 169.9 ms (3.27x) |
| `naive` | SKIP | - |

## max_4m

長さ $N = 4194304$、 $M = 4194304$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 101.1 ms (1.00x) |
| `library3372_int` | OK | 102.5 ms (1.01x) |
| `radix2_ntt` | OK | 1206 ms (11.9x) |
| `scalar` | OK | 342.3 ms (3.38x) |
| `library3372_convolution_arbitrary_mod` | OK | 355.7 ms (3.52x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
