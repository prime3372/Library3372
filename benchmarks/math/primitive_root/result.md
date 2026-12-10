# primitive_root

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::primitive_root` による実装です。 |
| `int128_powmod` | `__int128` 剰余乗算による素朴な原始根探索の実装です。 |
| `trial_div_factor` | 試し割りで $p - 1$ を素因数分解する原始根探索の実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## small_primes

クエリ数 $Q = 10000$、値域 $[2, 1000000]$ の素数に対するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 9.832 ms (1.00x) |
| `int128_powmod` | OK | 12.10 ms (1.23x) |
| `trial_div_factor` | OK | 8.142 ms (0.828x) |

## primes_32

クエリ数 $Q = 10000$、値域 $[1000000000, 2147483647]$ の素数に対するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 20.58 ms (1.00x) |
| `int128_powmod` | OK | 24.13 ms (1.17x) |
| `trial_div_factor` | OK | 55.39 ms (2.69x) |

## primes_64

クエリ数 $Q = 5000$、値域 $[4611686018427387904, 9223372036854775807]$ の素数に対するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 58.79 ms (1.00x) |
| `int128_powmod` | OK | 63.13 ms (1.07x) |
| `trial_div_factor` | SKIP | - |

## p_minus_1_semiprime

クエリ数 $Q = 5000$ で、 $p - 1$ が半素数である素数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 876.9 ms (1.00x) |
| `int128_powmod` | OK | 854.6 ms (0.975x) |
| `trial_div_factor` | SKIP | - |

## large_g_and_many_factors

クエリ数 $Q = 5000$ で、最小原始根が大きい素数や $p - 1$ が多くの素因数を持つ素数を入力とするケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 48.07 ms (1.00x) |
| `int128_powmod` | OK | 67.92 ms (1.41x) |
| `trial_div_factor` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
