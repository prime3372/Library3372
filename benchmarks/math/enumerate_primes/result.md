# enumerate_primes

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::enumerate_primes` による実装です。 |
| `library3372_enumerate_primes_range` | `library3372::enumerate_primes_range(0, N + 1)` を呼び出す実装です。 |
| `segmented_sieve` | 一般的な区間篩による実装です。 |
| `eratosthenes` | 通常のエラトステネスの篩による実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## small_1e5

上限 $N = 100000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 34.25 us (1.00x) |
| `library3372_enumerate_primes_range` | OK | 44.27 us (1.29x) |
| `segmented_sieve` | OK | 144.0 us (4.20x) |
| `eratosthenes` | OK | 204.3 us (5.96x) |

## medium_1e6

上限 $N = 1000000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 268.5 us (1.00x) |
| `library3372_enumerate_primes_range` | OK | 340.9 us (1.27x) |
| `segmented_sieve` | OK | 1.112 ms (4.14x) |
| `eratosthenes` | OK | 2.183 ms (8.13x) |

## large_1e7

上限 $N = 10000000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.207 ms (1.00x) |
| `library3372_enumerate_primes_range` | OK | 2.894 ms (1.31x) |
| `segmented_sieve` | OK | 10.54 ms (4.78x) |
| `eratosthenes` | OK | 31.05 ms (14.1x) |

## xlarge_1e8

上限 $N = 100000000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 22.33 ms (1.00x) |
| `library3372_enumerate_primes_range` | OK | 28.95 ms (1.30x) |
| `segmented_sieve` | OK | 103.8 ms (4.65x) |
| `eratosthenes` | OK | 606.6 ms (27.2x) |

## xlarge_5e8

上限 $N = 500000000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 114.6 ms (1.00x) |
| `library3372_enumerate_primes_range` | OK | 142.4 ms (1.24x) |
| `segmented_sieve` | OK | 536.5 ms (4.68x) |
| `eratosthenes` | OK | 3537 ms (30.9x) |

## max_1e9

上限 $N = 1000000000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 234.2 ms (1.00x) |
| `library3372_enumerate_primes_range` | OK | 284.1 ms (1.21x) |
| `segmented_sieve` | OK | 1126 ms (4.81x) |
| `eratosthenes` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
