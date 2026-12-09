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

テストケース数 $T = 2000$、長さ $N = 48$、 $M = 48$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 3.023 ms (1.00x) |
| `library3372_dynamic` | OK | 3.086 ms (1.02x) |
| `library3372_int` | OK | 3.174 ms (1.05x) |
| `fft_split_ld` | OK | 50.22 ms (16.6x) |
| `radix2_crt` | OK | 66.15 ms (21.9x) |
| `scalar` | OK | 3.117 ms (1.03x) |
| `naive` | OK | 2.559 ms (0.847x) |

## crossover_49

テストケース数 $T = 2000$、長さ $N = 49$、 $M = 49$ で、素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.971 ms (1.00x) |
| `library3372_dynamic` | OK | 5.783 ms (0.969x) |
| `library3372_int` | OK | 5.979 ms (1.00x) |
| `fft_split_ld` | OK | 53.11 ms (8.90x) |
| `radix2_crt` | OK | 69.90 ms (11.7x) |
| `scalar` | OK | 12.98 ms (2.17x) |
| `naive` | OK | 2.810 ms (0.471x) |

## crossover_181

テストケース数 $T = 500$、長さ $N = 181$、 $M = 181$ の小規模なランダム数列を反復するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.181 ms (1.00x) |
| `library3372_dynamic` | OK | 5.134 ms (0.991x) |
| `library3372_int` | OK | 5.257 ms (1.01x) |
| `fft_split_ld` | OK | 57.00 ms (11.0x) |
| `radix2_crt` | OK | 67.81 ms (13.1x) |
| `scalar` | OK | 13.52 ms (2.61x) |
| `naive` | OK | 8.289 ms (1.60x) |

## medium_2048

長さ $N = 2048$、 $M = 2048$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 151.1 us (1.00x) |
| `library3372_dynamic` | OK | 150.8 us (0.998x) |
| `library3372_int` | OK | 157.6 us (1.04x) |
| `fft_split_ld` | OK | 1.466 ms (9.70x) |
| `radix2_crt` | OK | 1.545 ms (10.2x) |
| `scalar` | OK | 326.6 us (2.16x) |
| `naive` | OK | 2.126 ms (14.1x) |

## medium

長さ $N = 16384$、 $M = 16384$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.126 ms (1.00x) |
| `library3372_dynamic` | OK | 1.099 ms (0.976x) |
| `library3372_int` | OK | 1.172 ms (1.04x) |
| `fft_split_ld` | OK | 12.89 ms (11.4x) |
| `radix2_crt` | OK | 14.79 ms (13.1x) |
| `scalar` | OK | 2.906 ms (2.58x) |
| `naive` | SKIP | - |

## pow2_plus1_256k

長さ $N = 262145$、 $M = 262145$ で、 $2$ べきをわずかに超える長さのケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 31.04 ms (1.00x) |
| `library3372_dynamic` | OK | 32.39 ms (1.04x) |
| `library3372_int` | OK | 32.22 ms (1.04x) |
| `fft_split_ld` | OK | 596.7 ms (19.2x) |
| `radix2_crt` | OK | 627.0 ms (20.2x) |
| `scalar` | OK | 101.4 ms (3.27x) |
| `naive` | SKIP | - |

## large_500k

長さ $N = 500000$、 $M = 500000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 39.83 ms (1.00x) |
| `library3372_dynamic` | OK | 39.01 ms (0.979x) |
| `library3372_int` | OK | 41.46 ms (1.04x) |
| `fft_split_ld` | OK | 599.4 ms (15.1x) |
| `radix2_crt` | OK | 633.6 ms (15.9x) |
| `scalar` | OK | 112.4 ms (2.82x) |
| `naive` | SKIP | - |

## unbalanced_180

長さ $N = 2000000$、 $M = 180$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 83.48 ms (1.00x) |
| `library3372_dynamic` | OK | 81.64 ms (0.978x) |
| `library3372_int` | OK | 87.74 ms (1.05x) |
| `fft_split_ld` | OK | 1277 ms (15.3x) |
| `radix2_crt` | OK | 1344 ms (16.1x) |
| `scalar` | OK | 243.0 ms (2.91x) |
| `naive` | SKIP | - |

## unbalanced_large

長さ $N = 2000000$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 83.07 ms (1.00x) |
| `library3372_dynamic` | OK | 83.49 ms (1.01x) |
| `library3372_int` | OK | 88.43 ms (1.06x) |
| `fft_split_ld` | OK | 1272 ms (15.3x) |
| `radix2_crt` | OK | 1341 ms (16.1x) |
| `scalar` | OK | 242.5 ms (2.92x) |
| `naive` | SKIP | - |

## xlarge_2m

長さ $N = 2000000$、 $M = 2000000$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 170.5 ms (1.00x) |
| `library3372_dynamic` | OK | 165.2 ms (0.969x) |
| `library3372_int` | OK | 183.5 ms (1.08x) |
| `fft_split_ld` | OK | 2573 ms (15.1x) |
| `radix2_crt` | OK | 2821 ms (16.5x) |
| `scalar` | OK | 483.7 ms (2.84x) |
| `naive` | SKIP | - |

## max_val_large

長さ $N = 2000000$、 $M = 2000000$ で、最大値付近の大きな要素を含むケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 164.4 ms (1.00x) |
| `library3372_dynamic` | OK | 156.9 ms (0.954x) |
| `library3372_int` | OK | 161.9 ms (0.985x) |
| `fft_split_ld` | OK | 2652 ms (16.1x) |
| `radix2_crt` | OK | 2834 ms (17.2x) |
| `scalar` | OK | 478.8 ms (2.91x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
