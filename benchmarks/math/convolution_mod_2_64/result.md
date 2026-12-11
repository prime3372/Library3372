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
| `library3372` | OK | 1.820 ms (1.00x) |
| `radix2_crt` | OK | 142.0 ms (78.0x) |
| `scalar` | OK | 3.118 ms (1.71x) |
| `naive` | OK | 3.032 ms (1.67x) |

## crossover_780

テストケース数 $T = 100$、長さ $N = 780$、 $M = 780$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 9.171 ms (1.00x) |
| `radix2_crt` | OK | 115.0 ms (12.5x) |
| `scalar` | OK | 14.10 ms (1.54x) |
| `naive` | OK | 15.57 ms (1.70x) |

## crossover_781

テストケース数 $T = 100$、長さ $N = 781$、 $M = 781$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 10.58 ms (1.00x) |
| `radix2_crt` | OK | 118.6 ms (11.2x) |
| `scalar` | OK | 32.35 ms (3.06x) |
| `naive` | OK | 15.37 ms (1.45x) |

## medium_2048

テストケース数 $T = 1$、長さ $N = 2048$、 $M = 2048$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 300.8 us (1.00x) |
| `radix2_crt` | OK | 2.399 ms (7.98x) |
| `scalar` | OK | 714.6 us (2.38x) |
| `naive` | OK | 899.3 us (2.99x) |

## medium

テストケース数 $T = 1$、長さ $N = 16384$、 $M = 16384$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.245 ms (1.00x) |
| `radix2_crt` | OK | 25.03 ms (11.1x) |
| `scalar` | OK | 6.710 ms (2.99x) |
| `naive` | OK | 84.30 ms (37.6x) |

## pow2_plus1_256k

テストケース数 $T = 1$、長さ $N = 262145$、 $M = 262145$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 64.44 ms (1.00x) |
| `radix2_crt` | OK | 1103 ms (17.1x) |
| `scalar` | OK | 280.4 ms (4.35x) |
| `naive` | SKIP | - |

## large_500k

テストケース数 $T = 1$、長さ $N = 5 \times 10^5$、 $M = 5 \times 10^5$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 88.63 ms (1.00x) |
| `radix2_crt` | OK | 1262 ms (14.2x) |
| `scalar` | OK | 281.6 ms (3.18x) |
| `naive` | SKIP | - |

## unbalanced_large

テストケース数 $T = 1$、長さ $N = 2 \times 10^6$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 122.6 ms (1.00x) |
| `radix2_crt` | OK | 2316 ms (18.9x) |
| `scalar` | OK | 121.1 ms (0.988x) |
| `naive` | OK | 112.0 ms (0.913x) |

## unbalanced_301

テストケース数 $T = 1$、長さ $N = 2 \times 10^6$、 $M = 301$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 188.3 ms (1.00x) |
| `radix2_crt` | OK | 2386 ms (12.7x) |
| `scalar` | OK | 616.4 ms (3.27x) |
| `naive` | SKIP | - |

## xlarge_2m

テストケース数 $T = 1$、長さ $N = 2 \times 10^6$、 $M = 2 \times 10^6$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 401.0 ms (1.00x) |
| `radix2_crt` | OK | 5361 ms (13.4x) |
| `scalar` | OK | 1271 ms (3.17x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
