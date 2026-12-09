# sqrt_mod

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::sqrt_mod` による実装です。 |
| `tonelli_shanks` | 一般的な Tonelli-Shanks 法による実装です。 |
| `cipolla` | Cipolla のアルゴリズムによる実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## random_32bit

クエリ数 $Q = 200000$、素数 $P_i \in [100000000, 2147483647]$ のランダムなケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 30.79 ms (1.00x) |
| `tonelli_shanks` | OK | 32.35 ms (1.05x) |
| `cipolla` | OK | 70.22 ms (2.28x) |

## qr_32bit

クエリ数 $Q = 200000$、素数 $P_i \in [100000000, 2147483647]$ の平方剰余となる組のみからなるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 32.94 ms (1.00x) |
| `tonelli_shanks` | OK | 37.30 ms (1.13x) |
| `cipolla` | OK | 116.5 ms (3.54x) |

## random_64bit

クエリ数 $Q = 100000$、素数 $P_i \in [4611686018427387904, 9223372036854775807]$ のランダムなケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 28.27 ms (1.00x) |
| `tonelli_shanks` | OK | 32.58 ms (1.15x) |
| `cipolla` | OK | 72.94 ms (2.58x) |

## qr_64bit

クエリ数 $Q = 100000$、素数 $P_i \in [4611686018427387904, 9223372036854775807]$ の平方剰余となる組のみからなるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 31.22 ms (1.00x) |
| `tonelli_shanks` | OK | 36.47 ms (1.17x) |
| `cipolla` | OK | 117.9 ms (3.78x) |

## moderate_v2_64bit

クエリ数 $Q = 100000$ で、 $v_2(P_i - 1)$ が中程度の 64 bit 素数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 79.41 ms (1.00x) |
| `tonelli_shanks` | OK | 81.44 ms (1.03x) |
| `cipolla` | OK | 134.4 ms (1.69x) |

## high_v2_32bit

クエリ数 $Q = 200000$ で、 $v_2(P_i - 1)$ が非常に大きい 32 bit 素数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 97.59 ms (1.00x) |
| `tonelli_shanks` | OK | 118.1 ms (1.21x) |
| `cipolla` | OK | 112.6 ms (1.15x) |

## high_v2_64bit

クエリ数 $Q = 100000$ で、 $v_2(P_i - 1)$ が非常に大きい 64 bit 素数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 93.35 ms (1.00x) |
| `tonelli_shanks` | OK | 244.3 ms (2.62x) |
| `cipolla` | OK | 116.5 ms (1.25x) |

## high_v2_mixed_64bit

クエリ数 $Q = 100000$ で、 $v_2(P_i - 1)$ が大きい素数を含む 64 bit 混合ケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 76.91 ms (1.00x) |
| `tonelli_shanks` | OK | 188.6 ms (2.45x) |
| `cipolla` | OK | 95.62 ms (1.24x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
