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
| `library3372` | OK | 1.490 ms (1.00x) |
| `library3372_int` | OK | 1.526 ms (1.02x) |
| `radix2_ntt` | OK | 16.78 ms (11.3x) |
| `scalar` | OK | 1.549 ms (1.04x) |
| `library3372_convolution_arbitrary_mod` | OK | 1.447 ms (0.972x) |
| `naive` | OK | 1.604 ms (1.08x) |

## crossover_21

テストケース数 $T = 5000$、長さ $N = 21$、 $M = 21$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.856 ms (1.00x) |
| `library3372_int` | OK | 1.898 ms (1.02x) |
| `radix2_ntt` | OK | 16.44 ms (8.86x) |
| `scalar` | OK | 4.217 ms (2.27x) |
| `library3372_convolution_arbitrary_mod` | OK | 1.601 ms (0.863x) |
| `naive` | OK | 1.684 ms (0.907x) |

## crossover_61

テストケース数 $T = 2000$、長さ $N = 61$、 $M = 61$ の小規模なランダム数列を反復するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.402 ms (1.00x) |
| `library3372_int` | OK | 1.491 ms (1.06x) |
| `radix2_ntt` | OK | 11.68 ms (8.33x) |
| `scalar` | OK | 3.657 ms (2.61x) |
| `library3372_convolution_arbitrary_mod` | OK | 2.659 ms (1.90x) |
| `naive` | OK | 4.190 ms (2.99x) |

## medium_2048

長さ $N = 2048$、 $M = 2048$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 38.15 us (1.00x) |
| `library3372_int` | OK | 38.71 us (1.01x) |
| `radix2_ntt` | OK | 257.2 us (6.74x) |
| `scalar` | OK | 94.18 us (2.47x) |
| `library3372_convolution_arbitrary_mod` | OK | 137.3 us (3.60x) |
| `naive` | OK | 2.050 ms (53.7x) |

## medium

長さ $N = 16384$、 $M = 16384$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 319.6 us (1.00x) |
| `library3372_int` | OK | 315.4 us (0.987x) |
| `radix2_ntt` | OK | 2.680 ms (8.38x) |
| `scalar` | OK | 953.0 us (2.98x) |
| `library3372_convolution_arbitrary_mod` | OK | 1.122 ms (3.51x) |
| `naive` | SKIP | - |

## pow2_plus1_256k

長さ $N = 262145$、 $M = 262145$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 11.75 ms (1.00x) |
| `library3372_int` | OK | 11.51 ms (0.979x) |
| `radix2_ntt` | OK | 129.0 ms (11.0x) |
| `scalar` | OK | 36.84 ms (3.13x) |
| `library3372_convolution_arbitrary_mod` | OK | 33.81 ms (2.88x) |
| `naive` | SKIP | - |

## large_500k

長さ $N = 500000$、 $M = 500000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 12.69 ms (1.00x) |
| `library3372_int` | OK | 12.87 ms (1.01x) |
| `radix2_ntt` | OK | 128.1 ms (10.1x) |
| `scalar` | OK | 38.48 ms (3.03x) |
| `library3372_convolution_arbitrary_mod` | OK | 41.90 ms (3.30x) |
| `naive` | SKIP | - |

## unbalanced_large

長さ $N = 2000000$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 25.55 ms (1.00x) |
| `library3372_int` | OK | 26.54 ms (1.04x) |
| `radix2_ntt` | OK | 269.2 ms (10.5x) |
| `scalar` | OK | 81.97 ms (3.21x) |
| `library3372_convolution_arbitrary_mod` | OK | 85.16 ms (3.33x) |
| `naive` | SKIP | - |

## xlarge_2m

長さ $N = 2000000$、 $M = 2000000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 52.82 ms (1.00x) |
| `library3372_int` | OK | 54.52 ms (1.03x) |
| `radix2_ntt` | OK | 577.1 ms (10.9x) |
| `scalar` | OK | 162.2 ms (3.07x) |
| `library3372_convolution_arbitrary_mod` | OK | 176.6 ms (3.34x) |
| `naive` | SKIP | - |

## max_4m

長さ $N = 4194304$、 $M = 4194304$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 103.5 ms (1.00x) |
| `library3372_int` | OK | 106.6 ms (1.03x) |
| `radix2_ntt` | OK | 1297 ms (12.5x) |
| `scalar` | OK | 360.4 ms (3.48x) |
| `library3372_convolution_arbitrary_mod` | OK | 382.0 ms (3.69x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
