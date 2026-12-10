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
| `library3372` | OK | 33.13 us (1.00x) |
| `library3372_string` | OK | 35.05 us (1.06x) |
| `kasai_from_sa` | OK | 37.40 us (1.13x) |
| `library3372_full` | OK | 124.4 us (3.76x) |
| `naive` | OK | 24.11 us (0.728x) |

## random_ascii_large

長さ $N = 1000000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 31.88 ms (1.00x) |
| `library3372_string` | OK | 27.82 ms (0.873x) |
| `kasai_from_sa` | OK | 48.29 ms (1.52x) |
| `library3372_full` | OK | 84.57 ms (2.65x) |
| `naive` | SKIP | - |

## random_binary_large

長さ $N = 1000000$、文字種数 $2$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 31.37 ms (1.00x) |
| `library3372_string` | OK | 26.48 ms (0.844x) |
| `kasai_from_sa` | OK | 42.50 ms (1.35x) |
| `library3372_full` | OK | 77.28 ms (2.46x) |
| `naive` | SKIP | - |

## medium_sigma_large

長さ $N = 1000000$、文字種数 $1000$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 20.71 ms (1.00x) |
| `library3372_string` | SKIP | - |
| `kasai_from_sa` | OK | 29.20 ms (1.41x) |
| `library3372_full` | OK | 62.43 ms (3.01x) |
| `naive` | SKIP | - |

## random_1e9_large

長さ $N = 500000$、文字種数 $10^9$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 6.014 ms (1.00x) |
| `library3372_string` | SKIP | - |
| `kasai_from_sa` | OK | 7.536 ms (1.25x) |
| `library3372_full` | OK | 18.92 ms (3.15x) |
| `naive` | SKIP | - |

## fibonacci_large

長さ $N = 1000000$ のフィボナッチ文字列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 14.30 ms (1.00x) |
| `library3372_string` | OK | 13.85 ms (0.969x) |
| `kasai_from_sa` | OK | 17.36 ms (1.21x) |
| `library3372_full` | OK | 35.65 ms (2.49x) |
| `naive` | SKIP | - |

## thue_morse_large

長さ $N = 1000000$ の Thue-Morse 列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 20.13 ms (1.00x) |
| `library3372_string` | OK | 19.80 ms (0.984x) |
| `kasai_from_sa` | OK | 19.81 ms (0.984x) |
| `library3372_full` | OK | 40.52 ms (2.01x) |
| `naive` | SKIP | - |

## periodic_large

長さ $N = 1000000$、周期 $7$ の周期的な列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 11.99 ms (1.00x) |
| `library3372_string` | OK | 11.84 ms (0.987x) |
| `kasai_from_sa` | OK | 10.58 ms (0.882x) |
| `library3372_full` | OK | 24.19 ms (2.02x) |
| `naive` | SKIP | - |

## all_equal_large

長さ $N = 1000000$ で、すべて同じ要素からなる列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 11.14 ms (1.00x) |
| `library3372_string` | OK | 10.69 ms (0.959x) |
| `kasai_from_sa` | OK | 10.00 ms (0.898x) |
| `library3372_full` | OK | 14.61 ms (1.31x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
