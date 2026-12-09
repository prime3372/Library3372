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
| `library3372` | OK | 1.667 ms (1.00x) |
| `library3372_convolution` | OK | 4.993 ms (3.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 5.542 ms (3.32x) |
| `library3372_convolution_mod_2_64` | OK | 1.675 ms (1.00x) |
| `radix2_crt` | OK | 49.19 ms (29.5x) |
| `scalar` | OK | 2.932 ms (1.76x) |
| `naive` | OK | 2.837 ms (1.70x) |

## crossover_180

テストケース数 $T = 500$、長さ $N = 180$、 $M = 180$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.762 ms (1.00x) |
| `library3372_convolution` | OK | 5.637 ms (2.04x) |
| `library3372_convolution_arbitrary_mod` | OK | 9.702 ms (3.51x) |
| `library3372_convolution_mod_2_64` | OK | 2.758 ms (0.998x) |
| `radix2_crt` | OK | 48.22 ms (17.5x) |
| `scalar` | OK | 4.530 ms (1.64x) |
| `naive` | OK | 4.756 ms (1.72x) |

## crossover_181

テストケース数 $T = 500$、長さ $N = 181$、 $M = 181$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.774 ms (1.00x) |
| `library3372_convolution` | OK | 5.550 ms (2.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 9.604 ms (3.46x) |
| `library3372_convolution_mod_2_64` | OK | 2.819 ms (1.02x) |
| `radix2_crt` | OK | 49.58 ms (17.9x) |
| `scalar` | OK | 11.68 ms (4.21x) |
| `naive` | OK | 4.778 ms (1.72x) |

## medium_2048

長さ $N = 2048$、 $M = 2048$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 78.30 us (1.00x) |
| `library3372_convolution` | OK | 128.7 us (1.64x) |
| `library3372_convolution_arbitrary_mod` | OK | 245.2 us (3.13x) |
| `library3372_convolution_mod_2_64` | OK | 225.1 us (2.87x) |
| `radix2_crt` | OK | 985.0 us (12.6x) |
| `scalar` | OK | 254.0 us (3.24x) |
| `naive` | OK | 939.7 us (12.0x) |

## medium

長さ $N = 16384$、 $M = 16384$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 651.4 us (1.00x) |
| `library3372_convolution` | OK | 1.242 ms (1.91x) |
| `library3372_convolution_arbitrary_mod` | OK | 1.934 ms (2.97x) |
| `library3372_convolution_mod_2_64` | OK | 1.746 ms (2.68x) |
| `radix2_crt` | OK | 10.18 ms (15.6x) |
| `scalar` | OK | 2.280 ms (3.50x) |
| `naive` | OK | 84.17 ms (129x) |

## pow2_plus1_256k

長さ $N = 262145$、 $M = 262145$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 22.96 ms (1.00x) |
| `library3372_convolution` | OK | 49.33 ms (2.15x) |
| `library3372_convolution_arbitrary_mod` | OK | 56.82 ms (2.47x) |
| `library3372_convolution_mod_2_64` | OK | 53.36 ms (2.32x) |
| `radix2_crt` | OK | 454.0 ms (19.8x) |
| `scalar` | OK | 95.21 ms (4.15x) |
| `naive` | SKIP | - |

## large_500k

長さ $N = 500000$、 $M = 500000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 25.49 ms (1.00x) |
| `library3372_convolution` | OK | 50.28 ms (1.97x) |
| `library3372_convolution_arbitrary_mod` | OK | 73.49 ms (2.88x) |
| `library3372_convolution_mod_2_64` | OK | 67.62 ms (2.65x) |
| `radix2_crt` | OK | 440.3 ms (17.3x) |
| `scalar` | OK | 99.07 ms (3.89x) |
| `naive` | SKIP | - |

## unbalanced_120

長さ $N = 2000000$、 $M = 120$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 51.74 ms (1.00x) |
| `library3372_convolution` | OK | 110.4 ms (2.13x) |
| `library3372_convolution_arbitrary_mod` | OK | 153.1 ms (2.96x) |
| `library3372_convolution_mod_2_64` | OK | 76.17 ms (1.47x) |
| `radix2_crt` | OK | 924.5 ms (17.9x) |
| `scalar` | OK | 216.6 ms (4.19x) |
| `naive` | OK | 76.86 ms (1.49x) |

## unbalanced_large

長さ $N = 2000000$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 46.72 ms (1.00x) |
| `library3372_convolution` | OK | 103.6 ms (2.22x) |
| `library3372_convolution_arbitrary_mod` | OK | 144.6 ms (3.09x) |
| `library3372_convolution_mod_2_64` | OK | 121.3 ms (2.60x) |
| `radix2_crt` | OK | 904.4 ms (19.4x) |
| `scalar` | OK | 202.4 ms (4.33x) |
| `naive` | OK | 113.9 ms (2.44x) |

## xlarge_2m

長さ $N = 2000000$、 $M = 2000000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 99.93 ms (1.00x) |
| `library3372_convolution` | OK | 211.8 ms (2.12x) |
| `library3372_convolution_arbitrary_mod` | OK | 299.0 ms (2.99x) |
| `library3372_convolution_mod_2_64` | OK | 273.4 ms (2.74x) |
| `radix2_crt` | OK | 1838 ms (18.4x) |
| `scalar` | OK | 406.5 ms (4.07x) |
| `naive` | SKIP | - |

## max_val_large

長さ $N = 2000000$、 $M = 2000000$ で、最大値付近の大きな要素を含むケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 110.9 ms (1.00x) |
| `library3372_convolution` | OK | 216.4 ms (1.95x) |
| `library3372_convolution_arbitrary_mod` | OK | 306.0 ms (2.76x) |
| `library3372_convolution_mod_2_64` | OK | 271.4 ms (2.45x) |
| `radix2_crt` | OK | 1996 ms (18.0x) |
| `scalar` | OK | 411.4 ms (3.71x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
