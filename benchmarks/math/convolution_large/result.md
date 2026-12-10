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

長さ $N = 2000000$、 $M = 2000000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 173.9 ms (1.00x) |
| `library3372_convolution` | OK | 49.86 ms (0.287x) |
| `scalar` | OK | 493.5 ms (2.84x) |

## large_5m

長さ $N = 5000000$、 $M = 5000000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 631.3 ms (1.00x) |
| `library3372_convolution` | SKIP | - |
| `scalar` | OK | 1994 ms (3.16x) |

## pow2_plus1_4m

長さ $N = 4194305$、 $M = 4194305$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 578.3 ms (1.00x) |
| `library3372_convolution` | SKIP | - |
| `scalar` | OK | 1969 ms (3.40x) |

## unbalanced_large

長さ $N = 10000000$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 649.0 ms (1.00x) |
| `library3372_convolution` | SKIP | - |
| `scalar` | OK | 2067 ms (3.18x) |

## naive_fallback_large

長さ $N = 10000000$、 $M = 60$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 671.7 ms (1.00x) |
| `library3372_convolution` | SKIP | - |
| `scalar` | OK | 2057 ms (3.06x) |

## xlarge_10m

長さ $N = 10000000$、 $M = 10000000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1397 ms (1.00x) |
| `library3372_convolution` | SKIP | - |
| `scalar` | OK | 6228 ms (4.46x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
