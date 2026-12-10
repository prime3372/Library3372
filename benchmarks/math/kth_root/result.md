# kth_root

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::kth_root` による実装です。 |
| `newton` | ニュートン法による実装です。 |
| `binary_search` | 二分探索による実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## random_32bit

クエリ数 $Q = 1000000$、 $A_i \in [0, 2147483647]$、 $K_i \in [2, 32]$ のランダムな組のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 21.52 ms (1.00x) |
| `newton` | OK | 68.34 ms (3.18x) |
| `binary_search` | OK | 27.66 ms (1.29x) |

## random_64bit

クエリ数 $Q = 1000000$、 $A_i \in [0, 9223372036854775807]$、 $K_i \in [2, 64]$ のランダムな組のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 26.06 ms (1.00x) |
| `newton` | OK | 87.71 ms (3.37x) |
| `binary_search` | OK | 35.34 ms (1.36x) |

## small_k_64bit

クエリ数 $Q = 1000000$、 $A_i \in [0, 9223372036854775807]$、 $K_i \in [3, 10]$ のランダムな組のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 20.89 ms (1.00x) |
| `newton` | OK | 93.23 ms (4.46x) |
| `binary_search` | OK | 67.25 ms (3.22x) |

## k3_64bit

クエリ数 $Q = 1000000$、 $A_i \in [0, 9223372036854775807]$、 $K_i \in [3, 3]$ のランダムな組のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 17.46 ms (1.00x) |
| `newton` | OK | 76.95 ms (4.41x) |
| `binary_search` | OK | 106.3 ms (6.09x) |

## k3_near_cubes

クエリ数 $Q = 1000000$ で、 $K_i \in [3, 3]$ のべき乗数とその前後の値を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 25.34 ms (1.00x) |
| `newton` | OK | 80.95 ms (3.19x) |
| `binary_search` | OK | 104.6 ms (4.13x) |

## near_powers_64bit

クエリ数 $Q = 1000000$ で、 $K_i \in [3, 20]$ のべき乗数とその前後の値を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 32.46 ms (1.00x) |
| `newton` | OK | 102.0 ms (3.14x) |
| `binary_search` | OK | 50.33 ms (1.55x) |

## large_k_64bit

クエリ数 $Q = 1000000$、 $A_i \in [0, 9223372036854775807]$、 $K_i \in [1, 1000000000]$ のランダムな組のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.685 ms (1.00x) |
| `newton` | OK | 5.685 ms (1.000x) |
| `binary_search` | OK | 5.509 ms (0.969x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
