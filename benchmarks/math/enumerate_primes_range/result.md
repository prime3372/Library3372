# enumerate_primes_range

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::enumerate_primes_range` による実装です。 |
| `library3372_is_prime` | `library3372::is_prime` で区間内の各数に対して素数判定を行う実装です。 |
| `eratosthenes` | 通常の区間篩による実装です。 |
| `library3372_enumerate_primes` | `library3372::enumerate_primes` で $R - 1$ まで列挙して切り出す実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## from_zero_1e8

区間 $[L, R) = [0, 100000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 29.93 ms (1.00x) |
| `library3372_is_prime` | SKIP | - |
| `eratosthenes` | OK | 632.1 ms (21.1x) |
| `library3372_enumerate_primes` | OK | 33.10 ms (1.11x) |

## small_1e9

区間 $[L, R) = [1000000000, 1001000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 429.9 us (1.00x) |
| `library3372_is_prime` | OK | 81.65 ms (190x) |
| `eratosthenes` | OK | 2.681 ms (6.24x) |
| `library3372_enumerate_primes` | SKIP | - |

## medium_1e12

区間 $[L, R) = [1000000000000, 1000010000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 7.527 ms (1.00x) |
| `library3372_is_prime` | OK | 1148 ms (153x) |
| `eratosthenes` | OK | 43.89 ms (5.83x) |
| `library3372_enumerate_primes` | SKIP | - |

## large_1e14

区間 $[L, R) = [99999990000000, 100000000000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 21.76 ms (1.00x) |
| `library3372_is_prime` | OK | 1295 ms (59.5x) |
| `eratosthenes` | OK | 76.05 ms (3.50x) |
| `library3372_enumerate_primes` | SKIP | - |

## crossover_1e16

区間 $[L, R) = [10000000000000000, 10000000010000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 73.43 ms (1.00x) |
| `library3372_is_prime` | OK | 1422 ms (19.4x) |
| `eratosthenes` | SKIP | - |
| `library3372_enumerate_primes` | SKIP | - |

## huge_small_len_1e18

区間 $[L, R) = [999999999999900000, 1000000000000000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 4.631 ms (1.00x) |
| `library3372_is_prime` | OK | 15.31 ms (3.31x) |
| `eratosthenes` | SKIP | - |
| `library3372_enumerate_primes` | SKIP | - |

## tiny_1e18

区間 $[L, R) = [999999999999999000, 1000000000000000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 74.33 us (1.00x) |
| `library3372_is_prime` | OK | 165.8 us (2.23x) |
| `eratosthenes` | SKIP | - |
| `library3372_enumerate_primes` | SKIP | - |

## max_63bit_small_len

区間 $[L, R) = [9223372036854675807, 9223372036854775807)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.033 ms (1.00x) |
| `library3372_is_prime` | OK | 16.56 ms (3.29x) |
| `eratosthenes` | SKIP | - |
| `library3372_enumerate_primes` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
