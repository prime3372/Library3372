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
| `library3372` | OK | 2.200 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 2.217 ms (1.01x) |
| `naive` | OK | 5.233 ms (2.38x) |

## crossover_21

テストケース数 $T = 5000$、長さ $N = 21$、 $M = 21$ で、`convolution` の素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 6.005 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 2.363 ms (0.393x) |
| `naive` | OK | 5.731 ms (0.954x) |

## crossover_121

テストケース数 $T = 500$、長さ $N = 121$、 $M = 121$ で、`convolution_arbitrary_mod` の素朴法から NTT への切り替え境界付近を調べるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.683 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 6.965 ms (2.60x) |
| `naive` | OK | 17.33 ms (6.46x) |

## medium_2048

長さ $N = 2048$、 $M = 2048$ の中規模なランダム数列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 136.7 us (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 324.6 us (2.37x) |
| `naive` | OK | 9.903 ms (72.4x) |

## medium

長さ $N = 16384$、 $M = 16384$ の中規模なランダム数列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 1.258 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 2.534 ms (2.01x) |
| `naive` | SKIP | - |

## pow2_plus1_256k

長さ $N = 262145$、 $M = 262145$ で、変換長が次の $2$ べきに繰り上がる境界のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 51.83 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 70.55 ms (1.36x) |
| `naive` | SKIP | - |

## large_500k

長さ $N = 500000$、 $M = 500000$ の大規模なランダム数列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 51.84 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 94.64 ms (1.83x) |
| `naive` | SKIP | - |

## unbalanced_large

長さ $N = 2000000$、 $M = 200$ で、片方の数列が極端に短い非対称なケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 116.7 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 177.9 ms (1.52x) |
| `naive` | SKIP | - |

## xlarge_2m

長さ $N = 2000000$、 $M = 2000000$ の超大規模なランダム数列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 221.9 ms (1.00x) |
| `library3372_convolution_arbitrary_mod` | OK | 392.0 ms (1.77x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
