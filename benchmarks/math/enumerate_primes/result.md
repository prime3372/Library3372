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
| `library3372` | OK | 35.53 us (1.00x) |
| `library3372_enumerate_primes_range` | OK | 45.53 us (1.28x) |
| `segmented_sieve` | OK | 146.7 us (4.13x) |
| `eratosthenes` | OK | 207.4 us (5.84x) |

## medium_1e6

上限 $N = 1000000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 271.1 us (1.00x) |
| `library3372_enumerate_primes_range` | OK | 347.1 us (1.28x) |
| `segmented_sieve` | OK | 1.146 ms (4.23x) |
| `eratosthenes` | OK | 2.281 ms (8.41x) |

## large_1e7

上限 $N = 10000000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 2.277 ms (1.00x) |
| `library3372_enumerate_primes_range` | OK | 2.934 ms (1.29x) |
| `segmented_sieve` | OK | 10.61 ms (4.66x) |
| `eratosthenes` | OK | 31.56 ms (13.9x) |

## xlarge_1e8

上限 $N = 100000000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 23.19 ms (1.00x) |
| `library3372_enumerate_primes_range` | OK | 29.47 ms (1.27x) |
| `segmented_sieve` | OK | 107.1 ms (4.62x) |
| `eratosthenes` | OK | 622.7 ms (26.8x) |

## xlarge_5e8

上限 $N = 500000000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 117.3 ms (1.00x) |
| `library3372_enumerate_primes_range` | OK | 140.2 ms (1.20x) |
| `segmented_sieve` | OK | 543.3 ms (4.63x) |
| `eratosthenes` | OK | 3504 ms (29.9x) |

## max_1e9

上限 $N = 1000000000$ 以下のすべての素数を列挙するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 239.3 ms (1.00x) |
| `library3372_enumerate_primes_range` | OK | 302.5 ms (1.26x) |
| `segmented_sieve` | OK | 1177 ms (4.92x) |
| `eratosthenes` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
