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
| `library3372` | OK | 2.124 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 2.110 ms (0.993x) |
| `naive` | OK | 5.102 ms (2.40x) |

## crossover_50

テストケース数 $T = 1000$、長さ $N = 50$、 $M = 50$ で、`convolution` の素朴法の上限境界を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.099 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 2.051 ms (0.977x) |
| `naive` | OK | 5.926 ms (2.82x) |

## crossover_51

テストケース数 $T = 1000$、長さ $N = 51$、 $M = 51$ で、`convolution` の NTT 経路への切り替え境界を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.440 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 2.114 ms (0.866x) |
| `naive` | OK | 6.146 ms (2.52x) |

## crossover_121

テストケース数 $T = 500$、長さ $N = 121$、 $M = 121$ で、`convolution_arbitrary_mod` の素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.631 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 6.856 ms (2.61x) |
| `naive` | OK | 16.89 ms (6.42x) |

## medium_2048

テストケース数 $T = 1$、長さ $N = 2048$、 $M = 2048$ の中規模なランダム数列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 132.6 us (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 312.2 us (2.35x) |
| `naive` | OK | 9.571 ms (72.2x) |

## medium

テストケース数 $T = 1$、長さ $N = 16384$、 $M = 16384$ の中規模なランダム数列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.266 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 2.520 ms (1.99x) |
| `naive` | SKIP | - |

## pow2_plus1_256k

テストケース数 $T = 1$、長さ $N = 262145$、 $M = 262145$ で、変換長が次の $2$ べきに繰り上がる境界のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 50.23 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 64.33 ms (1.28x) |
| `naive` | SKIP | - |

## large_500k

テストケース数 $T = 1$、長さ $N = 5 \times 10^5$、 $M = 5 \times 10^5$ の大規模なランダム数列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 48.82 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 90.66 ms (1.86x) |
| `naive` | SKIP | - |

## unbalanced_large

テストケース数 $T = 1$、長さ $N = 2 \times 10^6$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 110.4 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 168.8 ms (1.53x) |
| `naive` | SKIP | - |

## xlarge_2m

テストケース数 $T = 1$、長さ $N = 2 \times 10^6$、 $M = 2 \times 10^6$ の超大規模なランダム数列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 216.8 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 392.0 ms (1.81x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
