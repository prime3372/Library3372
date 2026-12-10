# lcp_array

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `std::vector<int>` 版の `library3372::lcp_array_from_sa` による実装です。 |
| `library3372_string` | `std::string` 版の `library3372::lcp_array_from_sa` による実装です。 |
| `kasai_from_sa` | 与えられた Suffix Array から Kasai のアルゴリズムで LCP Array を構築する一般的な実装です。 |
| `library3372_full` | `std::vector<int>` 版の `library3372::lcp_array` による実装です。Suffix Array 構築を含みます。 |
| `naive` | 隣接する接尾辞を先頭から直接比較する素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## random_small

長さ $N = 2000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 16.06 us (1.00x) |
| `library3372_string` | OK | 16.12 us (1.00x) |
| `kasai_from_sa` | OK | 17.60 us (1.10x) |
| `library3372_full` | OK | 58.18 us (3.62x) |
| `naive` | OK | 11.35 us (0.706x) |

## random_ascii_large

長さ $N = 1000000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 12.98 ms (1.00x) |
| `library3372_string` | OK | 11.94 ms (0.920x) |
| `kasai_from_sa` | OK | 18.54 ms (1.43x) |
| `library3372_full` | OK | 32.43 ms (2.50x) |
| `naive` | SKIP | - |

## random_binary_large

長さ $N = 1000000$、文字種数 $2$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 14.49 ms (1.00x) |
| `library3372_string` | OK | 14.10 ms (0.973x) |
| `kasai_from_sa` | OK | 18.95 ms (1.31x) |
| `library3372_full` | OK | 35.42 ms (2.44x) |
| `naive` | SKIP | - |

## medium_sigma_large

長さ $N = 1000000$、文字種数 $1000$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 12.62 ms (1.00x) |
| `library3372_string` | SKIP | - |
| `kasai_from_sa` | OK | 17.34 ms (1.37x) |
| `library3372_full` | OK | 35.09 ms (2.78x) |
| `naive` | SKIP | - |

## random_1e9_large

長さ $N = 500000$、文字種数 $10^9$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 3.590 ms (1.00x) |
| `library3372_string` | SKIP | - |
| `kasai_from_sa` | OK | 4.502 ms (1.25x) |
| `library3372_full` | OK | 10.98 ms (3.06x) |
| `naive` | SKIP | - |

## fibonacci_large

長さ $N = 1000000$ のフィボナッチ文字列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 8.486 ms (1.00x) |
| `library3372_string` | OK | 8.069 ms (0.951x) |
| `kasai_from_sa` | OK | 10.47 ms (1.23x) |
| `library3372_full` | OK | 21.13 ms (2.49x) |
| `naive` | SKIP | - |

## thue_morse_large

長さ $N = 1000000$ の Thue-Morse 列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 11.96 ms (1.00x) |
| `library3372_string` | OK | 11.78 ms (0.985x) |
| `kasai_from_sa` | OK | 11.56 ms (0.967x) |
| `library3372_full` | OK | 23.89 ms (2.00x) |
| `naive` | SKIP | - |

## periodic_large

長さ $N = 1000000$、周期 $7$ の周期的な列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 6.940 ms (1.00x) |
| `library3372_string` | OK | 6.777 ms (0.977x) |
| `kasai_from_sa` | OK | 6.315 ms (0.910x) |
| `library3372_full` | OK | 13.86 ms (2.00x) |
| `naive` | SKIP | - |

## all_equal_large

長さ $N = 1000000$ で、すべて同じ要素からなる列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 6.246 ms (1.00x) |
| `library3372_string` | OK | 6.140 ms (0.983x) |
| `kasai_from_sa` | OK | 6.019 ms (0.964x) |
| `library3372_full` | OK | 8.454 ms (1.35x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
