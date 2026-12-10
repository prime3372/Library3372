# factorize

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::factorize` による実装です。 |
| `pollard_rho_int128` | `__int128` 乗算を用いる一般的な Pollard's rho 法の実装です。 |
| `pollard_rho_single` | 単一乗算のみで行う単純な Pollard's rho 法の実装です。 |
| `trial_division` | 試し割りによる素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## random_32

クエリ数 $Q = 10000$、値域 $[1, 2147483647]$ のランダムな整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 13.34 ms (1.00x) |
| `pollard_rho_int128` | OK | 21.97 ms (1.65x) |
| `pollard_rho_single` | OK | 40.03 ms (3.00x) |
| `trial_division` | OK | 224.0 ms (16.8x) |

## random_64

クエリ数 $Q = 10000$、値域 $[1, 9223372036854775807]$ のランダムな整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 104.6 ms (1.00x) |
| `pollard_rho_int128` | OK | 184.6 ms (1.76x) |
| `pollard_rho_single` | SKIP | - |
| `trial_division` | SKIP | - |

## random_odd_64

クエリ数 $Q = 10000$、値域 $[1, 9223372036854775807]$ の奇数のみからなる整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 118.7 ms (1.00x) |
| `pollard_rho_int128` | OK | 222.0 ms (1.87x) |
| `pollard_rho_single` | SKIP | - |
| `trial_division` | SKIP | - |

## primes_32

クエリ数 $Q = 10000$、値域 $[1000000000, 2147483647]$ の素数のみからなるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 3.594 ms (1.00x) |
| `pollard_rho_int128` | OK | 12.96 ms (3.61x) |
| `pollard_rho_single` | OK | 3.764 ms (1.05x) |
| `trial_division` | OK | 1708 ms (475x) |

## primes_64

クエリ数 $Q = 10000$、値域 $[4611686018427387904, 9223372036854775807]$ の素数のみからなるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 15.02 ms (1.00x) |
| `pollard_rho_int128` | OK | 26.72 ms (1.78x) |
| `pollard_rho_single` | SKIP | - |
| `trial_division` | SKIP | - |

## semiprimes_32

クエリ数 $Q = 10000$ で、値域 $[10000, 46340]$ の 2 素数の積からなる半素数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 23.74 ms (1.00x) |
| `pollard_rho_int128` | OK | 45.55 ms (1.92x) |
| `pollard_rho_single` | OK | 227.5 ms (9.59x) |
| `trial_division` | OK | 972.8 ms (41.0x) |

## semiprimes_64

クエリ数 $Q = 1000$ で、値域 $[1000000000, 3037000499]$ の 2 素数の積からなる半素数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 210.5 ms (1.00x) |
| `pollard_rho_int128` | OK | 452.7 ms (2.15x) |
| `pollard_rho_single` | SKIP | - |
| `trial_division` | SKIP | - |

## semiprimes_64_high

クエリ数 $Q = 1000$ で、値域 $[2147483648, 3037000499]$ の 2 素数の積からなる半素数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 261.1 ms (1.00x) |
| `pollard_rho_int128` | OK | 503.7 ms (1.93x) |
| `pollard_rho_single` | SKIP | - |
| `trial_division` | SKIP | - |

## smooth_64

クエリ数 $Q = 10000$ で、小さな素因数を多く持つ 64 bit スムーズ数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 599.3 ms (1.00x) |
| `pollard_rho_int128` | OK | 1397 ms (2.33x) |
| `pollard_rho_single` | SKIP | - |
| `trial_division` | SKIP | - |

## carmichael_and_powers

クエリ数 $Q = 10000$ で、カーマイケル数や素数べきを含むケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 221.8 ms (1.00x) |
| `pollard_rho_int128` | OK | 225.4 ms (1.02x) |
| `pollard_rho_single` | SKIP | - |
| `trial_division` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
