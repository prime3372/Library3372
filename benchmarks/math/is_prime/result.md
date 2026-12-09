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

クエリ数 $Q = 1000000$、値域 $[1, 2147483647]$ のランダムな整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 75.11 ms (1.00x) |
| `small_prime_precheck` | OK | 44.65 ms (0.594x) |
| `miller_rabin_int128` | OK | 143.4 ms (1.91x) |
| `miller_rabin_12bases` | OK | 125.0 ms (1.66x) |
| `library3372_factorize` | OK | 1295 ms (17.2x) |

## random_odd_64

クエリ数 $Q = 500000$、値域 $[1, 9223372036854775807]$ の奇数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 146.3 ms (1.00x) |
| `small_prime_precheck` | OK | 72.43 ms (0.495x) |
| `miller_rabin_int128` | OK | 231.8 ms (1.58x) |
| `miller_rabin_12bases` | OK | 165.6 ms (1.13x) |
| `library3372_factorize` | SKIP | - |

## near_32bit_threshold

クエリ数 $Q = 500000$ で、32 bit 境界付近 $[4759100000, 4759200000]$ の奇数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 86.94 ms (1.00x) |
| `small_prime_precheck` | OK | 54.14 ms (0.623x) |
| `miller_rabin_int128` | OK | 142.7 ms (1.64x) |
| `miller_rabin_12bases` | OK | 113.0 ms (1.30x) |
| `library3372_factorize` | OK | 774.9 ms (8.91x) |

## primes_int

クエリ数 $Q = 500000$、値域 $[1000000000, 2147483647]$ の素数のみからなるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 164.3 ms (1.00x) |
| `small_prime_precheck` | OK | 177.3 ms (1.08x) |
| `miller_rabin_int128` | OK | 629.5 ms (3.83x) |
| `miller_rabin_12bases` | OK | 591.6 ms (3.60x) |
| `library3372_factorize` | OK | 162.7 ms (0.990x) |

## primes_64

クエリ数 $Q = 300000$、値域 $[4611686018427387904, 9223372036854775807]$ の素数のみからなるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 421.7 ms (1.00x) |
| `small_prime_precheck` | OK | 432.9 ms (1.03x) |
| `miller_rabin_int128` | OK | 798.4 ms (1.89x) |
| `miller_rabin_12bases` | OK | 723.8 ms (1.72x) |
| `library3372_factorize` | SKIP | - |

## semiprimes_64

クエリ数 $Q = 300000$ で、値域 $[1000000000, 3037000499]$ の 2 素数の積からなる半素数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 70.64 ms (1.00x) |
| `small_prime_precheck` | OK | 74.51 ms (1.05x) |
| `miller_rabin_int128` | OK | 106.1 ms (1.50x) |
| `miller_rabin_12bases` | OK | 69.35 ms (0.982x) |
| `library3372_factorize` | SKIP | - |

## pseudoprimes_and_edges

クエリ数 $Q = 300000$ で、擬素数や境界値を含むケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 71.51 ms (1.00x) |
| `small_prime_precheck` | OK | 75.68 ms (1.06x) |
| `miller_rabin_int128` | OK | 116.0 ms (1.62x) |
| `miller_rabin_12bases` | OK | 72.52 ms (1.01x) |
| `library3372_factorize` | SKIP | - |

## high_v2_64

クエリ数 $Q = 300000$ で、 $n - 1$ が $2$ で多く割り切れる 64 bit 整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 69.43 ms (1.00x) |
| `small_prime_precheck` | OK | 36.65 ms (0.528x) |
| `miller_rabin_int128` | OK | 108.9 ms (1.57x) |
| `miller_rabin_12bases` | OK | 81.20 ms (1.17x) |
| `library3372_factorize` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
