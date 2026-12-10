# convolution_mod_2_64

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::convolution_mod_2_64` による実装です。 |
| `radix2_crt` | Radix-2 NTT と中国剰余定理による一般的な実装です。 |
| `scalar` | SIMD を使用しないスカラー版 CRT 畳み込みによる実装です。 |
| `naive` | 2 重ループによる $O(NM)$ 時間の素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |



## small

テストケース数 $T = 2000$、長さ $N = 60$、 $M = 60$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.779 ms (1.00x) |
| `radix2_crt` | OK | 136.3 ms (76.6x) |
| `scalar` | OK | 3.053 ms (1.72x) |
| `naive` | OK | 2.986 ms (1.68x) |

## crossover_600

テストケース数 $T = 100$、長さ $N = 600$、 $M = 600$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.495 ms (1.00x) |
| `radix2_crt` | OK | 108.6 ms (19.8x) |
| `scalar` | OK | 8.654 ms (1.57x) |
| `naive` | OK | 9.306 ms (1.69x) |

## crossover_601

テストケース数 $T = 100$、長さ $N = 601$、 $M = 601$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 8.653 ms (1.00x) |
| `radix2_crt` | OK | 107.5 ms (12.4x) |
| `scalar` | OK | 30.09 ms (3.48x) |
| `naive` | OK | 9.438 ms (1.09x) |

## medium_2048

長さ $N = 2048$、 $M = 2048$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 300.7 us (1.00x) |
| `radix2_crt` | OK | 2.528 ms (8.41x) |
| `scalar` | OK | 749.9 us (2.49x) |
| `naive` | OK | 965.4 us (3.21x) |

## medium

長さ $N = 16384$、 $M = 16384$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.313 ms (1.00x) |
| `radix2_crt` | OK | 25.15 ms (10.9x) |
| `scalar` | OK | 6.956 ms (3.01x) |
| `naive` | OK | 86.65 ms (37.5x) |

## pow2_plus1_256k

長さ $N = 262145$、 $M = 262145$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 62.64 ms (1.00x) |
| `radix2_crt` | OK | 1082 ms (17.3x) |
| `scalar` | OK | 263.5 ms (4.21x) |
| `naive` | SKIP | - |

## large_500k

長さ $N = 500000$、 $M = 500000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 85.62 ms (1.00x) |
| `radix2_crt` | OK | 1089 ms (12.7x) |
| `scalar` | OK | 295.4 ms (3.45x) |
| `naive` | SKIP | - |

## unbalanced_large

長さ $N = 2000000$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 115.1 ms (1.00x) |
| `radix2_crt` | OK | 2204 ms (19.1x) |
| `scalar` | OK | 120.7 ms (1.05x) |
| `naive` | OK | 118.4 ms (1.03x) |

## unbalanced_301

長さ $N = 2000000$、 $M = 301$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 175.0 ms (1.00x) |
| `radix2_crt` | OK | 2280 ms (13.0x) |
| `scalar` | OK | 600.9 ms (3.43x) |
| `naive` | SKIP | - |

## xlarge_2m

長さ $N = 2000000$、 $M = 2000000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 357.6 ms (1.00x) |
| `radix2_crt` | OK | 4715 ms (13.2x) |
| `scalar` | OK | 1198 ms (3.35x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
