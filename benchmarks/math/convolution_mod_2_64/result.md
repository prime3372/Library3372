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
| `library3372` | OK | 1.709 ms (1.00x) |
| `radix2_crt` | OK | 143.6 ms (84.0x) |
| `scalar` | OK | 3.007 ms (1.76x) |
| `naive` | OK | 2.963 ms (1.73x) |

## crossover_600

テストケース数 $T = 100$、長さ $N = 600$、 $M = 600$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.940 ms (1.00x) |
| `radix2_crt` | OK | 117.7 ms (19.8x) |
| `scalar` | OK | 8.294 ms (1.40x) |
| `naive` | OK | 9.160 ms (1.54x) |

## crossover_601

テストケース数 $T = 100$、長さ $N = 601$、 $M = 601$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 8.388 ms (1.00x) |
| `radix2_crt` | OK | 112.6 ms (13.4x) |
| `scalar` | OK | 29.82 ms (3.55x) |
| `naive` | OK | 8.930 ms (1.06x) |

## medium_2048

長さ $N = 2048$、 $M = 2048$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 305.5 us (1.00x) |
| `radix2_crt` | OK | 2.545 ms (8.33x) |
| `scalar` | OK | 749.5 us (2.45x) |
| `naive` | OK | 962.0 us (3.15x) |

## medium

長さ $N = 16384$、 $M = 16384$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.286 ms (1.00x) |
| `radix2_crt` | OK | 25.58 ms (11.2x) |
| `scalar` | OK | 6.961 ms (3.05x) |
| `naive` | OK | 85.99 ms (37.6x) |

## pow2_plus1_256k

長さ $N = 262145$、 $M = 262145$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 64.05 ms (1.00x) |
| `radix2_crt` | OK | 1171 ms (18.3x) |
| `scalar` | OK | 270.3 ms (4.22x) |
| `naive` | SKIP | - |

## large_500k

長さ $N = 500000$、 $M = 500000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 87.72 ms (1.00x) |
| `radix2_crt` | OK | 1127 ms (12.8x) |
| `scalar` | OK | 292.2 ms (3.33x) |
| `naive` | SKIP | - |

## unbalanced_large

長さ $N = 2000000$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 122.8 ms (1.00x) |
| `radix2_crt` | OK | 2348 ms (19.1x) |
| `scalar` | OK | 125.5 ms (1.02x) |
| `naive` | OK | 119.0 ms (0.968x) |

## unbalanced_301

長さ $N = 2000000$、 $M = 301$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 177.3 ms (1.00x) |
| `radix2_crt` | OK | 2488 ms (14.0x) |
| `scalar` | OK | 635.0 ms (3.58x) |
| `naive` | SKIP | - |

## xlarge_2m

長さ $N = 2000000$、 $M = 2000000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 372.2 ms (1.00x) |
| `radix2_crt` | OK | 4964 ms (13.3x) |
| `scalar` | OK | 1280 ms (3.44x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
