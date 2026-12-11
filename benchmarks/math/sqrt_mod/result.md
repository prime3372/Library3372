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

クエリ数 $Q = 2 \times 10^5$、素数 $P_i \in [100000000, 2147483647]$ のランダムなケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 30.19 ms (1.00x) |
| `tonelli_shanks` | OK | 35.98 ms (1.19x) |
| `cipolla` | OK | 72.20 ms (2.39x) |

## qr_32bit

クエリ数 $Q = 2 \times 10^5$、素数 $P_i \in [100000000, 2147483647]$ の平方剰余となる組のみからなるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 33.36 ms (1.00x) |
| `tonelli_shanks` | OK | 39.30 ms (1.18x) |
| `cipolla` | OK | 118.6 ms (3.55x) |

## random_64bit

クエリ数 $Q = 10^5$、素数 $P_i \in [4611686018427387904, 9223372036854775807]$ のランダムなケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 30.09 ms (1.00x) |
| `tonelli_shanks` | OK | 30.29 ms (1.01x) |
| `cipolla` | OK | 73.37 ms (2.44x) |

## qr_64bit

クエリ数 $Q = 10^5$、素数 $P_i \in [4611686018427387904, 9223372036854775807]$ の平方剰余となる組のみからなるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 31.01 ms (1.00x) |
| `tonelli_shanks` | OK | 35.80 ms (1.15x) |
| `cipolla` | OK | 117.3 ms (3.78x) |

## moderate_v2_64bit

クエリ数 $Q = 10^5$ で、 $v_2(P_i - 1)$ が中程度の 64 bit 素数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 79.60 ms (1.00x) |
| `tonelli_shanks` | OK | 83.14 ms (1.04x) |
| `cipolla` | OK | 134.1 ms (1.68x) |

## high_v2_32bit

クエリ数 $Q = 2 \times 10^5$ で、 $v_2(P_i - 1)$ が非常に大きい 32 bit 素数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 99.79 ms (1.00x) |
| `tonelli_shanks` | OK | 121.0 ms (1.21x) |
| `cipolla` | OK | 116.6 ms (1.17x) |

## high_v2_64bit

クエリ数 $Q = 10^5$ で、 $v_2(P_i - 1)$ が非常に大きい 64 bit 素数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 94.57 ms (1.00x) |
| `tonelli_shanks` | OK | 250.0 ms (2.64x) |
| `cipolla` | OK | 122.7 ms (1.30x) |

## high_v2_mixed_64bit

クエリ数 $Q = 10^5$ で、 $v_2(P_i - 1)$ が大きい素数を含む 64 bit 混合ケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 76.36 ms (1.00x) |
| `tonelli_shanks` | OK | 196.0 ms (2.57x) |
| `cipolla` | OK | 95.25 ms (1.25x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
