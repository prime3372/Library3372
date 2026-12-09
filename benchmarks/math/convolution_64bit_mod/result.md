# convolution_64bit_mod

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::convolution` による実装です。 |
| `library3372_convolution_arbitrary_mod` | `library3372::convolution_arbitrary_mod` を用いた実装です。 |
| `naive` | 2 重ループによる $O(NM)$ 時間の素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |


## small

テストケース数 $T = 1000$、長さ $N = 60$、 $M = 60$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.557 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 2.924 ms (1.14x) |
| `naive` | OK | 8.651 ms (3.38x) |

## crossover_61

テストケース数 $T = 1000$、長さ $N = 61$、 $M = 61$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.528 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 2.982 ms (1.18x) |
| `naive` | OK | 8.892 ms (3.52x) |

## medium_2048

長さ $N = 2048$、 $M = 2048$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 137.3 us (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 328.2 us (2.39x) |
| `naive` | OK | 9.937 ms (72.4x) |

## medium

長さ $N = 16384$、 $M = 16384$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.327 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 2.616 ms (1.97x) |
| `naive` | SKIP | - |

## pow2_plus1_256k

長さ $N = 262145$、 $M = 262145$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 50.23 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 68.32 ms (1.36x) |
| `naive` | SKIP | - |

## large_500k

長さ $N = 500000$、 $M = 500000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 51.84 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 96.82 ms (1.87x) |
| `naive` | SKIP | - |

## unbalanced_large

長さ $N = 2000000$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 113.0 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 182.4 ms (1.61x) |
| `naive` | SKIP | - |

## xlarge_2m

長さ $N = 2000000$、 $M = 2000000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 227.6 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 394.5 ms (1.73x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
