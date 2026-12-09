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
| `library3372` | OK | 2.525 ms (1.00x) |
| `library3372_dynamic` | OK | 2.513 ms (0.995x) |
| `library3372_int` | OK | 2.668 ms (1.06x) |
| `fft_split_ld` | OK | 50.38 ms (19.9x) |
| `radix2_crt` | OK | 65.94 ms (26.1x) |
| `scalar` | OK | 3.705 ms (1.47x) |
| `naive` | OK | 3.904 ms (1.55x) |

## crossover_180

テストケース数 $T = 500$、長さ $N = 180$、 $M = 180$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 4.410 ms (1.00x) |
| `library3372_dynamic` | OK | 4.384 ms (0.994x) |
| `library3372_int` | OK | 4.694 ms (1.06x) |
| `fft_split_ld` | OK | 59.31 ms (13.4x) |
| `radix2_crt` | OK | 70.93 ms (16.1x) |
| `scalar` | OK | 7.250 ms (1.64x) |
| `naive` | OK | 8.221 ms (1.86x) |

## crossover_181

テストケース数 $T = 500$、長さ $N = 181$、 $M = 181$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.311 ms (1.00x) |
| `library3372_dynamic` | OK | 5.365 ms (1.01x) |
| `library3372_int` | OK | 5.604 ms (1.06x) |
| `fft_split_ld` | OK | 61.95 ms (11.7x) |
| `radix2_crt` | OK | 73.43 ms (13.8x) |
| `scalar` | OK | 14.23 ms (2.68x) |
| `naive` | OK | 8.590 ms (1.62x) |

## medium_2048

長さ $N = 2048$、 $M = 2048$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 145.9 us (1.00x) |
| `library3372_dynamic` | OK | 147.6 us (1.01x) |
| `library3372_int` | OK | 153.4 us (1.05x) |
| `fft_split_ld` | OK | 1.459 ms (10.00x) |
| `radix2_crt` | OK | 1.507 ms (10.3x) |
| `scalar` | OK | 315.4 us (2.16x) |
| `naive` | OK | 2.101 ms (14.4x) |

## medium

長さ $N = 16384$、 $M = 16384$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.158 ms (1.00x) |
| `library3372_dynamic` | OK | 1.121 ms (0.968x) |
| `library3372_int` | OK | 1.189 ms (1.03x) |
| `fft_split_ld` | OK | 13.78 ms (11.9x) |
| `radix2_crt` | OK | 15.37 ms (13.3x) |
| `scalar` | OK | 2.974 ms (2.57x) |
| `naive` | SKIP | - |

## pow2_plus1_256k

長さ $N = 262145$、 $M = 262145$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 32.65 ms (1.00x) |
| `library3372_dynamic` | OK | 33.99 ms (1.04x) |
| `library3372_int` | OK | 33.04 ms (1.01x) |
| `fft_split_ld` | OK | 638.5 ms (19.6x) |
| `radix2_crt` | OK | 685.1 ms (21.0x) |
| `scalar` | OK | 110.2 ms (3.37x) |
| `naive` | SKIP | - |

## large_500k

長さ $N = 500000$、 $M = 500000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 41.93 ms (1.00x) |
| `library3372_dynamic` | OK | 42.48 ms (1.01x) |
| `library3372_int` | OK | 42.34 ms (1.01x) |
| `fft_split_ld` | OK | 629.9 ms (15.0x) |
| `radix2_crt` | OK | 661.6 ms (15.8x) |
| `scalar` | OK | 116.2 ms (2.77x) |
| `naive` | SKIP | - |

## unbalanced_180

長さ $N = 2000000$、 $M = 180$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 80.01 ms (1.00x) |
| `library3372_dynamic` | OK | 81.72 ms (1.02x) |
| `library3372_int` | OK | 88.40 ms (1.10x) |
| `fft_split_ld` | OK | 1274 ms (15.9x) |
| `radix2_crt` | OK | 1355 ms (16.9x) |
| `scalar` | OK | 258.6 ms (3.23x) |
| `naive` | SKIP | - |

## unbalanced_large

長さ $N = 2000000$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 80.75 ms (1.00x) |
| `library3372_dynamic` | OK | 79.01 ms (0.978x) |
| `library3372_int` | OK | 84.46 ms (1.05x) |
| `fft_split_ld` | OK | 1277 ms (15.8x) |
| `radix2_crt` | OK | 1428 ms (17.7x) |
| `scalar` | OK | 240.7 ms (2.98x) |
| `naive` | SKIP | - |

## xlarge_2m

長さ $N = 2000000$、 $M = 2000000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 179.0 ms (1.00x) |
| `library3372_dynamic` | OK | 173.0 ms (0.966x) |
| `library3372_int` | OK | 176.3 ms (0.985x) |
| `fft_split_ld` | OK | 2734 ms (15.3x) |
| `radix2_crt` | OK | 3026 ms (16.9x) |
| `scalar` | OK | 508.7 ms (2.84x) |
| `naive` | SKIP | - |

## max_val_large

長さ $N = 2000000$、 $M = 2000000$ で、最大値付近の大きな要素を含むケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 156.5 ms (1.00x) |
| `library3372_dynamic` | OK | 159.7 ms (1.02x) |
| `library3372_int` | OK | 160.9 ms (1.03x) |
| `fft_split_ld` | OK | 2836 ms (18.1x) |
| `radix2_crt` | OK | 3002 ms (19.2x) |
| `scalar` | OK | 498.4 ms (3.18x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
