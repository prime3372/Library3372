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

テストケース数 $T = 5000$、長さ $N = 20$、 $M = 20$ のランダムな数列の畳み込みを行うケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 4.181 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 3.889 ms (0.930x) |
| `naive` | OK | 9.275 ms (2.22x) |

## crossover_50

テストケース数 $T = 1000$、長さ $N = 50$、 $M = 50$ で、`convolution` の素朴法の上限境界を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 4.369 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 4.384 ms (1.00x) |
| `naive` | OK | 13.22 ms (3.03x) |

## crossover_51

テストケース数 $T = 1000$、長さ $N = 51$、 $M = 51$ で、`convolution` の NTT 経路への切り替え境界を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.111 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 4.530 ms (0.886x) |
| `naive` | OK | 13.34 ms (2.61x) |

## crossover_121

テストケース数 $T = 500$、長さ $N = 121$、 $M = 121$ で、`convolution_arbitrary_mod` の素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.637 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 6.850 ms (2.60x) |
| `naive` | OK | 16.58 ms (6.29x) |

## medium_2048

長さ $N = 2048$、 $M = 2048$ の中規模なランダム数列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 126.8 us (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 304.7 us (2.40x) |
| `naive` | OK | 9.541 ms (75.2x) |

## medium

長さ $N = 16384$、 $M = 16384$ の中規模なランダム数列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.216 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 2.458 ms (2.02x) |
| `naive` | SKIP | - |

## pow2_plus1_256k

長さ $N = 262145$、 $M = 262145$ で、変換長が次の $2$ べきに繰り上がる境界のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 47.94 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 64.86 ms (1.35x) |
| `naive` | SKIP | - |

## large_500k

長さ $N = 500000$、 $M = 500000$ の大規模なランダム数列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 51.82 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 90.97 ms (1.76x) |
| `naive` | SKIP | - |

## unbalanced_large

長さ $N = 2000000$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 108.4 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 175.7 ms (1.62x) |
| `naive` | SKIP | - |

## xlarge_2m

長さ $N = 2000000$、 $M = 2000000$ の超大規模なランダム数列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 221.2 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 387.1 ms (1.75x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
