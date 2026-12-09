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
| `library3372` | OK | 1.746 ms (1.00x) |
| `radix2_crt` | OK | 144.4 ms (82.7x) |
| `scalar` | OK | 3.043 ms (1.74x) |
| `naive` | OK | 2.934 ms (1.68x) |

## crossover_600

テストケース数 $T = 100$、長さ $N = 600$、 $M = 600$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.578 ms (1.00x) |
| `radix2_crt` | OK | 115.9 ms (20.8x) |
| `scalar` | OK | 8.314 ms (1.49x) |
| `naive` | OK | 8.888 ms (1.59x) |

## crossover_601

テストケース数 $T = 100$、長さ $N = 601$、 $M = 601$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 8.616 ms (1.00x) |
| `radix2_crt` | OK | 115.3 ms (13.4x) |
| `scalar` | OK | 29.83 ms (3.46x) |
| `naive` | OK | 8.861 ms (1.03x) |

## medium_2048

長さ $N = 2048$、 $M = 2048$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 299.9 us (1.00x) |
| `radix2_crt` | OK | 2.533 ms (8.45x) |
| `scalar` | OK | 743.4 us (2.48x) |
| `naive` | OK | 961.2 us (3.21x) |

## medium

長さ $N = 16384$、 $M = 16384$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.284 ms (1.00x) |
| `radix2_crt` | OK | 25.03 ms (11.0x) |
| `scalar` | OK | 6.876 ms (3.01x) |
| `naive` | OK | 83.69 ms (36.6x) |

## pow2_plus1_256k

長さ $N = 262145$、 $M = 262145$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 59.86 ms (1.00x) |
| `radix2_crt` | OK | 1078 ms (18.0x) |
| `scalar` | OK | 259.2 ms (4.33x) |
| `naive` | SKIP | - |

## large_500k

長さ $N = 500000$、 $M = 500000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 85.65 ms (1.00x) |
| `radix2_crt` | OK | 1080 ms (12.6x) |
| `scalar` | OK | 275.9 ms (3.22x) |
| `naive` | SKIP | - |

## unbalanced_large

長さ $N = 2000000$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 120.7 ms (1.00x) |
| `radix2_crt` | OK | 2272 ms (18.8x) |
| `scalar` | OK | 118.1 ms (0.978x) |
| `naive` | OK | 111.1 ms (0.920x) |

## unbalanced_301

長さ $N = 2000000$、 $M = 301$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 167.8 ms (1.00x) |
| `radix2_crt` | OK | 2281 ms (13.6x) |
| `scalar` | OK | 577.8 ms (3.44x) |
| `naive` | SKIP | - |

## xlarge_2m

長さ $N = 2000000$、 $M = 2000000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 357.7 ms (1.00x) |
| `radix2_crt` | OK | 4867 ms (13.6x) |
| `scalar` | OK | 1205 ms (3.37x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
