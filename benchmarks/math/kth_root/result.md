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
| `library3372` | OK | 20.83 ms (1.00x) |
| `newton` | OK | 67.93 ms (3.26x) |
| `binary_search` | OK | 27.71 ms (1.33x) |

## random_64bit

クエリ数 $Q = 1000000$、 $A_i \in [0, 9223372036854775807]$、 $K_i \in [2, 64]$ のランダムな組のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 25.12 ms (1.00x) |
| `newton` | OK | 86.98 ms (3.46x) |
| `binary_search` | OK | 34.27 ms (1.36x) |

## small_k_64bit

クエリ数 $Q = 1000000$、 $A_i \in [0, 9223372036854775807]$、 $K_i \in [3, 10]$ のランダムな組のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 20.49 ms (1.00x) |
| `newton` | OK | 92.52 ms (4.52x) |
| `binary_search` | OK | 67.25 ms (3.28x) |

## k3_64bit

クエリ数 $Q = 1000000$、 $A_i \in [0, 9223372036854775807]$、 $K_i \in [3, 3]$ のランダムな組のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 17.04 ms (1.00x) |
| `newton` | OK | 73.32 ms (4.30x) |
| `binary_search` | OK | 105.4 ms (6.19x) |

## k3_near_cubes

クエリ数 $Q = 1000000$ で、 $K_i \in [3, 3]$ のべき乗数とその前後の値を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 25.60 ms (1.00x) |
| `newton` | OK | 80.57 ms (3.15x) |
| `binary_search` | OK | 101.5 ms (3.96x) |

## near_powers_64bit

クエリ数 $Q = 1000000$ で、 $K_i \in [3, 20]$ のべき乗数とその前後の値を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 31.34 ms (1.00x) |
| `newton` | OK | 99.13 ms (3.16x) |
| `binary_search` | OK | 48.92 ms (1.56x) |

## large_k_64bit

クエリ数 $Q = 1000000$、 $A_i \in [0, 9223372036854775807]$、 $K_i \in [1, 1000000000]$ のランダムな組のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.778 ms (1.00x) |
| `newton` | OK | 5.662 ms (0.980x) |
| `binary_search` | OK | 5.634 ms (0.975x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
