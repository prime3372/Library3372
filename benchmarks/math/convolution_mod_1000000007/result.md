# convolution_mod_1000000007

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::convolution_arbitrary_mod` の `StaticModint` 版による実装です。 |
| `library3372_dynamic` | `DynamicModint` 版による実装です。 |
| `library3372_int` | 整数型配列版による実装です。 |
| `fft_split_ld` | 実数 FFT を上位と下位に分割して行う一般的な手法の実装です。 |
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
| `library3372` | OK | 2.507 ms (1.00x) |
| `library3372_dynamic` | OK | 2.553 ms (1.02x) |
| `library3372_int` | OK | 2.774 ms (1.11x) |
| `fft_split_ld` | OK | 51.52 ms (20.5x) |
| `radix2_crt` | OK | 67.10 ms (26.8x) |
| `scalar` | OK | 4.080 ms (1.63x) |
| `naive` | OK | 4.028 ms (1.61x) |

## crossover_180

テストケース数 $T = 500$、長さ $N = 180$、 $M = 180$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 4.364 ms (1.00x) |
| `library3372_dynamic` | OK | 4.453 ms (1.02x) |
| `library3372_int` | OK | 4.783 ms (1.10x) |
| `fft_split_ld` | OK | 59.37 ms (13.6x) |
| `radix2_crt` | OK | 69.92 ms (16.0x) |
| `scalar` | OK | 7.403 ms (1.70x) |
| `naive` | OK | 8.340 ms (1.91x) |

## crossover_181

テストケース数 $T = 500$、長さ $N = 181$、 $M = 181$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.274 ms (1.00x) |
| `library3372_dynamic` | OK | 5.144 ms (0.975x) |
| `library3372_int` | OK | 5.303 ms (1.01x) |
| `fft_split_ld` | OK | 58.45 ms (11.1x) |
| `radix2_crt` | OK | 70.62 ms (13.4x) |
| `scalar` | OK | 13.67 ms (2.59x) |
| `naive` | OK | 8.507 ms (1.61x) |

## medium_2048

テストケース数 $T = 1$、長さ $N = 2048$、 $M = 2048$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 143.2 us (1.00x) |
| `library3372_dynamic` | OK | 144.2 us (1.01x) |
| `library3372_int` | OK | 149.6 us (1.04x) |
| `fft_split_ld` | OK | 1.471 ms (10.3x) |
| `radix2_crt` | OK | 1.521 ms (10.6x) |
| `scalar` | OK | 314.5 us (2.20x) |
| `naive` | OK | 2.098 ms (14.7x) |

## medium

テストケース数 $T = 1$、長さ $N = 16384$、 $M = 16384$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.143 ms (1.00x) |
| `library3372_dynamic` | OK | 1.113 ms (0.974x) |
| `library3372_int` | OK | 1.186 ms (1.04x) |
| `fft_split_ld` | OK | 13.44 ms (11.8x) |
| `radix2_crt` | OK | 15.10 ms (13.2x) |
| `scalar` | OK | 2.951 ms (2.58x) |
| `naive` | SKIP | - |

## pow2_plus1_256k

テストケース数 $T = 1$、長さ $N = 262145$、 $M = 262145$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 32.56 ms (1.00x) |
| `library3372_dynamic` | OK | 31.33 ms (0.962x) |
| `library3372_int` | OK | 32.36 ms (0.994x) |
| `fft_split_ld` | OK | 616.4 ms (18.9x) |
| `radix2_crt` | OK | 649.0 ms (19.9x) |
| `scalar` | OK | 108.4 ms (3.33x) |
| `naive` | SKIP | - |

## large_500k

テストケース数 $T = 1$、長さ $N = 5 \times 10^5$、 $M = 5 \times 10^5$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 40.69 ms (1.00x) |
| `library3372_dynamic` | OK | 41.37 ms (1.02x) |
| `library3372_int` | OK | 41.54 ms (1.02x) |
| `fft_split_ld` | OK | 602.3 ms (14.8x) |
| `radix2_crt` | OK | 635.3 ms (15.6x) |
| `scalar` | OK | 111.8 ms (2.75x) |
| `naive` | SKIP | - |

## unbalanced_180

テストケース数 $T = 1$、長さ $N = 2 \times 10^6$、 $M = 180$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 83.24 ms (1.00x) |
| `library3372_dynamic` | OK | 83.39 ms (1.00x) |
| `library3372_int` | OK | 88.39 ms (1.06x) |
| `fft_split_ld` | OK | 1254 ms (15.1x) |
| `radix2_crt` | OK | 1319 ms (15.9x) |
| `scalar` | OK | 240.9 ms (2.89x) |
| `naive` | SKIP | - |

## unbalanced_large

テストケース数 $T = 1$、長さ $N = 2 \times 10^6$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 84.78 ms (1.00x) |
| `library3372_dynamic` | OK | 86.03 ms (1.01x) |
| `library3372_int` | OK | 86.28 ms (1.02x) |
| `fft_split_ld` | OK | 1268 ms (15.0x) |
| `radix2_crt` | OK | 1319 ms (15.6x) |
| `scalar` | OK | 229.4 ms (2.71x) |
| `naive` | SKIP | - |

## xlarge_2m

テストケース数 $T = 1$、長さ $N = 2 \times 10^6$、 $M = 2 \times 10^6$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 176.8 ms (1.00x) |
| `library3372_dynamic` | OK | 171.2 ms (0.969x) |
| `library3372_int` | OK | 187.3 ms (1.06x) |
| `fft_split_ld` | OK | 2587 ms (14.6x) |
| `radix2_crt` | OK | 2801 ms (15.8x) |
| `scalar` | OK | 512.6 ms (2.90x) |
| `naive` | SKIP | - |

## max_val_large

テストケース数 $T = 1$、長さ $N = 2 \times 10^6$、 $M = 2 \times 10^6$ で、最大値付近の大きな要素を含むケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 156.6 ms (1.00x) |
| `library3372_dynamic` | OK | 160.0 ms (1.02x) |
| `library3372_int` | OK | 164.9 ms (1.05x) |
| `fft_split_ld` | OK | 2633 ms (16.8x) |
| `radix2_crt` | OK | 2782 ms (17.8x) |
| `scalar` | OK | 455.5 ms (2.91x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
