# is_prime

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::is_prime` による実装です。 |
| `small_prime_precheck` | 小素数での試し割りを併用した決定性 Miller-Rabin 法の実装です。 |
| `miller_rabin_int128` | `__int128` 乗算を用いる通常の Miller-Rabin 法の実装です。 |
| `miller_rabin_12bases` | 常に 12 個の底を試す決定性 Miller-Rabin 法の実装です。 |
| `library3372_factorize` | `library3372::factorize` で素因数の個数を調べる実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## random_int

クエリ数 $Q = 10^6$、値域 $[1, 2147483647]$ のランダムな整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 78.49 ms (1.00x) |
| `small_prime_precheck` | OK | 46.45 ms (0.592x) |
| `miller_rabin_int128` | OK | 143.8 ms (1.83x) |
| `miller_rabin_12bases` | OK | 124.9 ms (1.59x) |
| `library3372_factorize` | OK | 1318 ms (16.8x) |

## random_odd_64

クエリ数 $Q = 5 \times 10^5$、値域 $[1, 9223372036854775807]$ の奇数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 146.1 ms (1.00x) |
| `small_prime_precheck` | OK | 75.12 ms (0.514x) |
| `miller_rabin_int128` | OK | 231.0 ms (1.58x) |
| `miller_rabin_12bases` | OK | 169.2 ms (1.16x) |
| `library3372_factorize` | SKIP | - |

## near_32bit_threshold

クエリ数 $Q = 5 \times 10^5$ で、32 bit 境界付近 $[4759100000, 4759200000]$ の奇数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 89.63 ms (1.00x) |
| `small_prime_precheck` | OK | 57.72 ms (0.644x) |
| `miller_rabin_int128` | OK | 141.2 ms (1.57x) |
| `miller_rabin_12bases` | OK | 117.1 ms (1.31x) |
| `library3372_factorize` | OK | 773.8 ms (8.63x) |

## primes_int

クエリ数 $Q = 5 \times 10^5$、値域 $[1000000000, 2147483647]$ の素数のみからなるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 165.0 ms (1.00x) |
| `small_prime_precheck` | OK | 182.6 ms (1.11x) |
| `miller_rabin_int128` | OK | 643.9 ms (3.90x) |
| `miller_rabin_12bases` | OK | 612.4 ms (3.71x) |
| `library3372_factorize` | OK | 165.7 ms (1.00x) |

## primes_64

クエリ数 $Q = 3 \times 10^5$、値域 $[4611686018427387904, 9223372036854775807]$ の素数のみからなるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 411.5 ms (1.00x) |
| `small_prime_precheck` | OK | 418.2 ms (1.02x) |
| `miller_rabin_int128` | OK | 769.5 ms (1.87x) |
| `miller_rabin_12bases` | OK | 696.2 ms (1.69x) |
| `library3372_factorize` | SKIP | - |

## semiprimes_64

クエリ数 $Q = 3 \times 10^5$ で、値域 $[1000000000, 3037000499]$ の 2 素数の積からなる半素数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 69.43 ms (1.00x) |
| `small_prime_precheck` | OK | 73.42 ms (1.06x) |
| `miller_rabin_int128` | OK | 104.9 ms (1.51x) |
| `miller_rabin_12bases` | OK | 76.08 ms (1.10x) |
| `library3372_factorize` | SKIP | - |

## pseudoprimes_and_edges

クエリ数 $Q = 3 \times 10^5$ で、擬素数や境界値を含むケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 70.46 ms (1.00x) |
| `small_prime_precheck` | OK | 76.58 ms (1.09x) |
| `miller_rabin_int128` | OK | 116.0 ms (1.65x) |
| `miller_rabin_12bases` | OK | 72.16 ms (1.02x) |
| `library3372_factorize` | SKIP | - |

## high_v2_64

クエリ数 $Q = 3 \times 10^5$ で、 $n - 1$ が $2$ で多く割り切れる 64 bit 整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 68.62 ms (1.00x) |
| `small_prime_precheck` | OK | 39.14 ms (0.570x) |
| `miller_rabin_int128` | OK | 109.4 ms (1.59x) |
| `miller_rabin_12bases` | OK | 82.19 ms (1.20x) |
| `library3372_factorize` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
