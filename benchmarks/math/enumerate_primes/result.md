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
| `library3372` | OK | 35.07 us (1.00x) |
| `library3372_enumerate_primes_range` | OK | 44.88 us (1.28x) |
| `segmented_sieve` | OK | 146.5 us (4.18x) |
| `eratosthenes` | OK | 210.0 us (5.99x) |

## medium_1e6

上限 $N = 1000000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 258.8 us (1.00x) |
| `library3372_enumerate_primes_range` | OK | 334.0 us (1.29x) |
| `segmented_sieve` | OK | 1.110 ms (4.29x) |
| `eratosthenes` | OK | 2.202 ms (8.51x) |

## large_1e7

上限 $N = 10000000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.306 ms (1.00x) |
| `library3372_enumerate_primes_range` | OK | 3.050 ms (1.32x) |
| `segmented_sieve` | OK | 10.73 ms (4.65x) |
| `eratosthenes` | OK | 32.39 ms (14.0x) |

## xlarge_1e8

上限 $N = 100000000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 22.20 ms (1.00x) |
| `library3372_enumerate_primes_range` | OK | 28.34 ms (1.28x) |
| `segmented_sieve` | OK | 105.2 ms (4.74x) |
| `eratosthenes` | OK | 582.3 ms (26.2x) |

## xlarge_5e8

上限 $N = 500000000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 123.1 ms (1.00x) |
| `library3372_enumerate_primes_range` | OK | 149.3 ms (1.21x) |
| `segmented_sieve` | OK | 572.9 ms (4.65x) |
| `eratosthenes` | OK | 3592 ms (29.2x) |

## max_1e9

上限 $N = 1000000000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 230.6 ms (1.00x) |
| `library3372_enumerate_primes_range` | OK | 300.6 ms (1.30x) |
| `segmented_sieve` | OK | 1173 ms (5.09x) |
| `eratosthenes` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
