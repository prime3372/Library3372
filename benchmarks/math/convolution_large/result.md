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
| `library3372` | OK | 175.0 ms (1.00x) |
| `library3372_convolution` | OK | 52.53 ms (0.300x) |
| `scalar` | OK | 476.7 ms (2.72x) |

## large_5m

長さ $N = 5000000$、 $M = 5000000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 615.3 ms (1.00x) |
| `library3372_convolution` | SKIP | - |
| `scalar` | OK | 1913 ms (3.11x) |

## pow2_plus1_4m

長さ $N = 4194305$、 $M = 4194305$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 583.5 ms (1.00x) |
| `library3372_convolution` | SKIP | - |
| `scalar` | OK | 1914 ms (3.28x) |

## unbalanced_large

長さ $N = 10000000$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 622.4 ms (1.00x) |
| `library3372_convolution` | SKIP | - |
| `scalar` | OK | 2022 ms (3.25x) |

## naive_fallback_large

長さ $N = 10000000$、 $M = 60$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 424.5 ms (1.00x) |
| `library3372_convolution` | SKIP | - |
| `scalar` | OK | 441.2 ms (1.04x) |

## xlarge_10m

長さ $N = 10000000$、 $M = 10000000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1327 ms (1.00x) |
| `library3372_convolution` | SKIP | - |
| `scalar` | OK | 6088 ms (4.59x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
