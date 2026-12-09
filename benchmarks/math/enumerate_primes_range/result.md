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
| `library3372` | OK | 29.87 ms (1.00x) |
| `library3372_is_prime` | SKIP | - |
| `eratosthenes` | OK | 631.0 ms (21.1x) |
| `library3372_enumerate_primes` | OK | 32.26 ms (1.08x) |

## small_1e9

区間 $[1000000000, 1001000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 409.5 us (1.00x) |
| `library3372_is_prime` | OK | 80.47 ms (197x) |
| `eratosthenes` | OK | 2.588 ms (6.32x) |
| `library3372_enumerate_primes` | SKIP | - |

## medium_1e12

区間 $[1000000000000, 1000010000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 7.633 ms (1.00x) |
| `library3372_is_prime` | OK | 1248 ms (163x) |
| `eratosthenes` | OK | 46.02 ms (6.03x) |
| `library3372_enumerate_primes` | SKIP | - |

## large_1e14

区間 $[99999990000000, 100000000000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 23.34 ms (1.00x) |
| `library3372_is_prime` | OK | 1347 ms (57.7x) |
| `eratosthenes` | OK | 78.72 ms (3.37x) |
| `library3372_enumerate_primes` | SKIP | - |

## crossover_1e16

区間 $[10000000000000000, 10000000010000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 76.85 ms (1.00x) |
| `library3372_is_prime` | OK | 1456 ms (18.9x) |
| `eratosthenes` | SKIP | - |
| `library3372_enumerate_primes` | SKIP | - |

## huge_small_len_1e18

区間 $[999999999999900000, 1000000000000000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 4.862 ms (1.00x) |
| `library3372_is_prime` | OK | 16.16 ms (3.32x) |
| `eratosthenes` | SKIP | - |
| `library3372_enumerate_primes` | SKIP | - |

## tiny_1e18

区間 $[999999999999999000, 1000000000000000000)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 80.01 us (1.00x) |
| `library3372_is_prime` | OK | 181.6 us (2.27x) |
| `eratosthenes` | SKIP | - |
| `library3372_enumerate_primes` | SKIP | - |

## max_63bit_small_len

区間 $[9223372036854675807, 9223372036854775807)$ に含まれるすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 5.258 ms (1.00x) |
| `library3372_is_prime` | OK | 17.69 ms (3.36x) |
| `eratosthenes` | SKIP | - |
| `library3372_enumerate_primes` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
