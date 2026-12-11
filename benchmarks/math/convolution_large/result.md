# convolution_large

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::convolution_arbitrary_mod` による実装です。 |
| `library3372_convolution` | `library3372::convolution` による実装です。 |
| `scalar` | SIMD を使用しないスカラー版 NTT による実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## large_2m

長さ $N = 2 \times 10^6$、 $M = 2 \times 10^6$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 178.0 ms (1.00x) |
| `library3372_convolution` | OK | 51.79 ms (0.291x) |
| `scalar` | OK | 505.4 ms (2.84x) |

## large_5m

長さ $N = 5 \times 10^6$、 $M = 5 \times 10^6$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 699.1 ms (1.00x) |
| `library3372_convolution` | SKIP | - |
| `scalar` | OK | 2220 ms (3.18x) |

## pow2_plus1_4m

長さ $N = 4194305$、 $M = 4194305$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 610.2 ms (1.00x) |
| `library3372_convolution` | SKIP | - |
| `scalar` | OK | 2027 ms (3.32x) |

## unbalanced_large

長さ $N = 10^7$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 642.3 ms (1.00x) |
| `library3372_convolution` | SKIP | - |
| `scalar` | OK | 2096 ms (3.26x) |

## naive_fallback_large

長さ $N = 10^7$、 $M = 50$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 337.3 ms (1.00x) |
| `library3372_convolution` | SKIP | - |
| `scalar` | OK | 336.3 ms (0.997x) |

## xlarge_10m

長さ $N = 10^7$、 $M = 10^7$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1466 ms (1.00x) |
| `library3372_convolution` | SKIP | - |
| `scalar` | OK | 6311 ms (4.30x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
