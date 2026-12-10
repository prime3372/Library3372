# enumerate_divisors

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::enumerate_divisors` による実装です。 |
| `factorize_sort` | `library3372::factorize` で素因数分解し、約数を生成したあとに `std::sort` で整列する実装です。 |
| `trial_division` | 試し割りによる $O(\sqrt{n})$ の素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## random_small

クエリ数 $Q = 100000$、値域 $[1, 10000]$ のランダムな整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 15.82 ms (1.00x) |
| `factorize_sort` | OK | 14.19 ms (0.897x) |
| `trial_division` | OK | 42.12 ms (2.66x) |

## random_32

クエリ数 $Q = 10000$、値域 $[1, 2147483647]$ のランダムな整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 15.09 ms (1.00x) |
| `factorize_sort` | OK | 15.53 ms (1.03x) |
| `trial_division` | OK | 1339 ms (88.7x) |

## random_64

クエリ数 $Q = 2000$、値域 $[1, 9223372036854775807]$ のランダムな整数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 21.80 ms (1.00x) |
| `factorize_sort` | OK | 22.11 ms (1.01x) |
| `trial_division` | SKIP | - |

## semiprimes_64

クエリ数 $Q = 500$ で、値域 $[1000000000, 3037000499]$ の 2 素数の積からなる半素数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 104.5 ms (1.00x) |
| `factorize_sort` | OK | 105.0 ms (1.00x) |
| `trial_division` | SKIP | - |

## highly_composite_32

クエリ数 $Q = 5000$ で、32 bit 符号付き整数の範囲で約数の個数が最大級の高度合成数からなるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 44.17 ms (1.00x) |
| `factorize_sort` | OK | 223.7 ms (5.07x) |
| `trial_division` | OK | 968.8 ms (21.9x) |

## highly_composite_64

クエリ数 $Q = 50$ で、64 bit 符号付き整数の範囲で約数の個数が最大級の高度合成数からなるケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 55.86 ms (1.00x) |
| `factorize_sort` | OK | 350.1 ms (6.27x) |
| `trial_division` | SKIP | - |

## smooth_64

クエリ数 $Q = 500$ で、小さな素因数を多く持つ 64 bit スムーズ数のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 62.18 ms (1.00x) |
| `factorize_sort` | OK | 279.4 ms (4.49x) |
| `trial_division` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
