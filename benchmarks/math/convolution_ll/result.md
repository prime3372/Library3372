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
| `library3372` | OK | 1.767 ms (1.00x) |
| `library3372_convolution` | OK | 5.120 ms (2.90x) |
| `library3372_convolution_arbitrary_mod` | OK | 5.676 ms (3.21x) |
| `library3372_convolution_mod_2_64` | OK | 1.742 ms (0.986x) |
| `radix2_crt` | OK | 49.34 ms (27.9x) |
| `scalar` | OK | 3.016 ms (1.71x) |
| `naive` | OK | 2.905 ms (1.64x) |

## crossover_180

テストケース数 $T = 500$、長さ $N = 180$、 $M = 180$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.718 ms (1.00x) |
| `library3372_convolution` | OK | 5.557 ms (2.04x) |
| `library3372_convolution_arbitrary_mod` | OK | 9.664 ms (3.56x) |
| `library3372_convolution_mod_2_64` | OK | 2.719 ms (1.00x) |
| `radix2_crt` | OK | 48.47 ms (17.8x) |
| `scalar` | OK | 4.661 ms (1.71x) |
| `naive` | OK | 4.752 ms (1.75x) |

## crossover_181

テストケース数 $T = 500$、長さ $N = 181$、 $M = 181$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.781 ms (1.00x) |
| `library3372_convolution` | OK | 5.592 ms (2.01x) |
| `library3372_convolution_arbitrary_mod` | OK | 9.812 ms (3.53x) |
| `library3372_convolution_mod_2_64` | OK | 2.935 ms (1.06x) |
| `radix2_crt` | OK | 49.32 ms (17.7x) |
| `scalar` | OK | 11.69 ms (4.20x) |
| `naive` | OK | 4.884 ms (1.76x) |

## medium_2048

テストケース数 $T = 1$、長さ $N = 2048$、 $M = 2048$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 85.16 us (1.00x) |
| `library3372_convolution` | OK | 136.7 us (1.60x) |
| `library3372_convolution_arbitrary_mod` | OK | 265.6 us (3.12x) |
| `library3372_convolution_mod_2_64` | OK | 239.3 us (2.81x) |
| `radix2_crt` | OK | 1.029 ms (12.1x) |
| `scalar` | OK | 268.9 us (3.16x) |
| `naive` | OK | 997.9 us (11.7x) |

## medium

テストケース数 $T = 1$、長さ $N = 16384$、 $M = 16384$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 661.4 us (1.00x) |
| `library3372_convolution` | OK | 1.271 ms (1.92x) |
| `library3372_convolution_arbitrary_mod` | OK | 1.976 ms (2.99x) |
| `library3372_convolution_mod_2_64` | OK | 1.798 ms (2.72x) |
| `radix2_crt` | OK | 10.20 ms (15.4x) |
| `scalar` | OK | 2.326 ms (3.52x) |
| `naive` | OK | 85.86 ms (130x) |

## pow2_plus1_256k

テストケース数 $T = 1$、長さ $N = 262145$、 $M = 262145$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 21.89 ms (1.00x) |
| `library3372_convolution` | OK | 50.08 ms (2.29x) |
| `library3372_convolution_arbitrary_mod` | OK | 57.41 ms (2.62x) |
| `library3372_convolution_mod_2_64` | OK | 53.30 ms (2.43x) |
| `radix2_crt` | OK | 430.7 ms (19.7x) |
| `scalar` | OK | 93.39 ms (4.27x) |
| `naive` | SKIP | - |

## large_500k

テストケース数 $T = 1$、長さ $N = 5 \times 10^5$、 $M = 5 \times 10^5$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 25.55 ms (1.00x) |
| `library3372_convolution` | OK | 50.63 ms (1.98x) |
| `library3372_convolution_arbitrary_mod` | OK | 75.59 ms (2.96x) |
| `library3372_convolution_mod_2_64` | OK | 67.65 ms (2.65x) |
| `radix2_crt` | OK | 441.5 ms (17.3x) |
| `scalar` | OK | 96.80 ms (3.79x) |
| `naive` | SKIP | - |

## unbalanced_120

テストケース数 $T = 1$、長さ $N = 2 \times 10^6$、 $M = 120$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 51.44 ms (1.00x) |
| `library3372_convolution` | OK | 111.8 ms (2.17x) |
| `library3372_convolution_arbitrary_mod` | OK | 152.6 ms (2.97x) |
| `library3372_convolution_mod_2_64` | OK | 78.18 ms (1.52x) |
| `radix2_crt` | OK | 922.9 ms (17.9x) |
| `scalar` | OK | 204.4 ms (3.97x) |
| `naive` | OK | 73.04 ms (1.42x) |

## unbalanced_large

テストケース数 $T = 1$、長さ $N = 2 \times 10^6$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 50.49 ms (1.00x) |
| `library3372_convolution` | OK | 113.2 ms (2.24x) |
| `library3372_convolution_arbitrary_mod` | OK | 152.2 ms (3.02x) |
| `library3372_convolution_mod_2_64` | OK | 118.4 ms (2.34x) |
| `radix2_crt` | OK | 935.5 ms (18.5x) |
| `scalar` | OK | 211.6 ms (4.19x) |
| `naive` | OK | 115.9 ms (2.30x) |

## xlarge_2m

テストケース数 $T = 1$、長さ $N = 2 \times 10^6$、 $M = 2 \times 10^6$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 105.0 ms (1.00x) |
| `library3372_convolution` | OK | 217.8 ms (2.07x) |
| `library3372_convolution_arbitrary_mod` | OK | 302.7 ms (2.88x) |
| `library3372_convolution_mod_2_64` | OK | 292.8 ms (2.79x) |
| `radix2_crt` | OK | 1860 ms (17.7x) |
| `scalar` | OK | 423.6 ms (4.04x) |
| `naive` | SKIP | - |

## max_val_large

テストケース数 $T = 1$、長さ $N = 2 \times 10^6$、 $M = 2 \times 10^6$ で、最大値付近の大きな要素を含むケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 110.1 ms (1.00x) |
| `library3372_convolution` | OK | 218.7 ms (1.99x) |
| `library3372_convolution_arbitrary_mod` | OK | 307.4 ms (2.79x) |
| `library3372_convolution_mod_2_64` | OK | 280.3 ms (2.55x) |
| `radix2_crt` | OK | 1865 ms (16.9x) |
| `scalar` | OK | 402.9 ms (3.66x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
