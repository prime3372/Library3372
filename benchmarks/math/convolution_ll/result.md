# convolution_ll

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::convolution_ll` による実装です。 |
| `library3372_convolution` | 64 bit 素数 1 つの `library3372::convolution` で計算する比較実装です。 |
| `library3372_convolution_arbitrary_mod` | `library3372::convolution_arbitrary_mod` を用いる実装です。 |
| `library3372_convolution_mod_2_64` | `library3372::convolution_mod_2_64` を用いる実装です。 |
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
| `library3372` | OK | 1.811 ms (1.00x) |
| `library3372_convolution` | OK | 5.203 ms (2.87x) |
| `library3372_convolution_arbitrary_mod` | OK | 5.763 ms (3.18x) |
| `library3372_convolution_mod_2_64` | OK | 1.773 ms (0.979x) |
| `radix2_crt` | OK | 50.97 ms (28.2x) |
| `scalar` | OK | 2.994 ms (1.65x) |
| `naive` | OK | 2.922 ms (1.61x) |

## crossover_180

テストケース数 $T = 500$、長さ $N = 180$、 $M = 180$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.846 ms (1.00x) |
| `library3372_convolution` | OK | 5.813 ms (2.04x) |
| `library3372_convolution_arbitrary_mod` | OK | 10.27 ms (3.61x) |
| `library3372_convolution_mod_2_64` | OK | 2.838 ms (0.997x) |
| `radix2_crt` | OK | 50.82 ms (17.9x) |
| `scalar` | OK | 4.660 ms (1.64x) |
| `naive` | OK | 4.753 ms (1.67x) |

## crossover_181

テストケース数 $T = 500$、長さ $N = 181$、 $M = 181$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.822 ms (1.00x) |
| `library3372_convolution` | OK | 5.651 ms (2.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 9.763 ms (3.46x) |
| `library3372_convolution_mod_2_64` | OK | 2.877 ms (1.02x) |
| `radix2_crt` | OK | 49.26 ms (17.5x) |
| `scalar` | OK | 11.95 ms (4.24x) |
| `naive` | OK | 4.705 ms (1.67x) |

## medium_2048

長さ $N = 2048$、 $M = 2048$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 84.99 us (1.00x) |
| `library3372_convolution` | OK | 135.4 us (1.59x) |
| `library3372_convolution_arbitrary_mod` | OK | 262.8 us (3.09x) |
| `library3372_convolution_mod_2_64` | OK | 239.6 us (2.82x) |
| `radix2_crt` | OK | 994.6 us (11.7x) |
| `scalar` | OK | 259.3 us (3.05x) |
| `naive` | OK | 605.2 us (7.12x) |

## medium

長さ $N = 16384$、 $M = 16384$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 684.4 us (1.00x) |
| `library3372_convolution` | OK | 1.288 ms (1.88x) |
| `library3372_convolution_arbitrary_mod` | OK | 2.039 ms (2.98x) |
| `library3372_convolution_mod_2_64` | OK | 1.822 ms (2.66x) |
| `radix2_crt` | OK | 10.72 ms (15.7x) |
| `scalar` | OK | 2.345 ms (3.43x) |
| `naive` | OK | 49.42 ms (72.2x) |

## pow2_plus1_256k

長さ $N = 262145$、 $M = 262145$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 20.73 ms (1.00x) |
| `library3372_convolution` | OK | 48.44 ms (2.34x) |
| `library3372_convolution_arbitrary_mod` | OK | 54.93 ms (2.65x) |
| `library3372_convolution_mod_2_64` | OK | 51.86 ms (2.50x) |
| `radix2_crt` | OK | 428.8 ms (20.7x) |
| `scalar` | OK | 90.83 ms (4.38x) |
| `naive` | SKIP | - |

## large_500k

長さ $N = 500000$、 $M = 500000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 26.02 ms (1.00x) |
| `library3372_convolution` | OK | 50.02 ms (1.92x) |
| `library3372_convolution_arbitrary_mod` | OK | 75.80 ms (2.91x) |
| `library3372_convolution_mod_2_64` | OK | 66.40 ms (2.55x) |
| `radix2_crt` | OK | 438.7 ms (16.9x) |
| `scalar` | OK | 96.92 ms (3.72x) |
| `naive` | SKIP | - |

## unbalanced_120

長さ $N = 2000000$、 $M = 120$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 49.59 ms (1.00x) |
| `library3372_convolution` | OK | 108.9 ms (2.20x) |
| `library3372_convolution_arbitrary_mod` | OK | 148.2 ms (2.99x) |
| `library3372_convolution_mod_2_64` | OK | 77.88 ms (1.57x) |
| `radix2_crt` | OK | 896.1 ms (18.1x) |
| `scalar` | OK | 207.1 ms (4.18x) |
| `naive` | OK | 40.52 ms (0.817x) |

## unbalanced_large

長さ $N = 2000000$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 49.52 ms (1.00x) |
| `library3372_convolution` | OK | 114.3 ms (2.31x) |
| `library3372_convolution_arbitrary_mod` | OK | 148.6 ms (3.00x) |
| `library3372_convolution_mod_2_64` | OK | 116.5 ms (2.35x) |
| `radix2_crt` | OK | 896.4 ms (18.1x) |
| `scalar` | OK | 204.0 ms (4.12x) |
| `naive` | OK | 66.65 ms (1.35x) |

## xlarge_2m

長さ $N = 2000000$、 $M = 2000000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 108.0 ms (1.00x) |
| `library3372_convolution` | OK | 213.0 ms (1.97x) |
| `library3372_convolution_arbitrary_mod` | OK | 309.8 ms (2.87x) |
| `library3372_convolution_mod_2_64` | OK | 284.5 ms (2.63x) |
| `radix2_crt` | OK | 1915 ms (17.7x) |
| `scalar` | OK | 419.3 ms (3.88x) |
| `naive` | SKIP | - |

## max_val_large

長さ $N = 2000000$、 $M = 2000000$ で、最大値付近の大きな要素を含むケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 105.3 ms (1.00x) |
| `library3372_convolution` | OK | 217.4 ms (2.06x) |
| `library3372_convolution_arbitrary_mod` | OK | 300.7 ms (2.85x) |
| `library3372_convolution_mod_2_64` | OK | 283.1 ms (2.69x) |
| `radix2_crt` | OK | 1913 ms (18.2x) |
| `scalar` | OK | 394.8 ms (3.75x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
