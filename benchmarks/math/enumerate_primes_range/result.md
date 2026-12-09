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

区間 $[0, 100000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 29.00 ms (1.00x) |
| `library3372_is_prime` | SKIP | - |
| `eratosthenes` | OK | 594.9 ms (20.5x) |
| `library3372_enumerate_primes` | OK | 30.98 ms (1.07x) |

## small_1e9

区間 $[1000000000, 1001000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 421.6 us (1.00x) |
| `library3372_is_prime` | OK | 79.29 ms (188x) |
| `eratosthenes` | OK | 2.611 ms (6.19x) |
| `library3372_enumerate_primes` | SKIP | - |

## medium_1e12

区間 $[1000000000000, 1000010000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 7.234 ms (1.00x) |
| `library3372_is_prime` | OK | 1170 ms (162x) |
| `eratosthenes` | OK | 43.27 ms (5.98x) |
| `library3372_enumerate_primes` | SKIP | - |

## large_1e14

区間 $[99999990000000, 100000000000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 29.35 ms (1.00x) |
| `library3372_is_prime` | OK | 1322 ms (45.0x) |
| `eratosthenes` | OK | 76.49 ms (2.61x) |
| `library3372_enumerate_primes` | SKIP | - |

## crossover_1e16

区間 $[10000000000000000, 10000000010000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 217.4 ms (1.00x) |
| `library3372_is_prime` | OK | 1398 ms (6.43x) |
| `eratosthenes` | SKIP | - |
| `library3372_enumerate_primes` | SKIP | - |

## huge_small_len_1e18

区間 $[999999999999900000, 1000000000000000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 4.638 ms (1.00x) |
| `library3372_is_prime` | OK | 15.51 ms (3.34x) |
| `eratosthenes` | SKIP | - |
| `library3372_enumerate_primes` | SKIP | - |

## tiny_1e18

区間 $[999999999999999000, 1000000000000000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 76.96 us (1.00x) |
| `library3372_is_prime` | OK | 175.9 us (2.29x) |
| `eratosthenes` | SKIP | - |
| `library3372_enumerate_primes` | SKIP | - |

## max_63bit_small_len

区間 $[9223372036854675807, 9223372036854775807)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 4.953 ms (1.00x) |
| `library3372_is_prime` | OK | 16.51 ms (3.33x) |
| `eratosthenes` | SKIP | - |
| `library3372_enumerate_primes` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
