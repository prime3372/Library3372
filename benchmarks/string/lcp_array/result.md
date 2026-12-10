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
| `library3372` | OK | 32.40 us (1.00x) |
| `library3372_string` | OK | 32.73 us (1.01x) |
| `kasai_from_sa` | OK | 35.45 us (1.09x) |
| `library3372_full` | OK | 118.3 us (3.65x) |
| `naive` | OK | 23.35 us (0.721x) |

## random_ascii_large

長さ $N = 1000000$、文字種数 $26$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 22.73 ms (1.00x) |
| `library3372_string` | OK | 20.70 ms (0.911x) |
| `kasai_from_sa` | OK | 32.53 ms (1.43x) |
| `library3372_full` | OK | 55.82 ms (2.46x) |
| `naive` | SKIP | - |

## random_binary_large

長さ $N = 1000000$、文字種数 $2$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 23.67 ms (1.00x) |
| `library3372_string` | OK | 22.47 ms (0.949x) |
| `kasai_from_sa` | OK | 31.91 ms (1.35x) |
| `library3372_full` | OK | 58.03 ms (2.45x) |
| `naive` | SKIP | - |

## medium_sigma_large

長さ $N = 1000000$、文字種数 $1000$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 20.78 ms (1.00x) |
| `library3372_string` | SKIP | - |
| `kasai_from_sa` | OK | 29.27 ms (1.41x) |
| `library3372_full` | OK | 63.37 ms (3.05x) |
| `naive` | SKIP | - |

## random_1e9_large

長さ $N = 500000$、文字種数 $10^9$ のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 6.196 ms (1.00x) |
| `library3372_string` | SKIP | - |
| `kasai_from_sa` | OK | 7.732 ms (1.25x) |
| `library3372_full` | OK | 19.25 ms (3.11x) |
| `naive` | SKIP | - |

## fibonacci_large

長さ $N = 1000000$ のフィボナッチ文字列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 14.04 ms (1.00x) |
| `library3372_string` | OK | 13.86 ms (0.987x) |
| `kasai_from_sa` | OK | 16.86 ms (1.20x) |
| `library3372_full` | OK | 35.31 ms (2.51x) |
| `naive` | SKIP | - |

## thue_morse_large

長さ $N = 1000000$ の Thue-Morse 列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 20.24 ms (1.00x) |
| `library3372_string` | OK | 19.79 ms (0.978x) |
| `kasai_from_sa` | OK | 19.16 ms (0.947x) |
| `library3372_full` | OK | 39.58 ms (1.96x) |
| `naive` | SKIP | - |

## periodic_large

長さ $N = 1000000$、周期 $7$ の周期的な列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 11.63 ms (1.00x) |
| `library3372_string` | OK | 11.48 ms (0.987x) |
| `kasai_from_sa` | OK | 10.32 ms (0.887x) |
| `library3372_full` | OK | 23.16 ms (1.99x) |
| `naive` | SKIP | - |

## all_equal_large

長さ $N = 1000000$ で、すべて同じ要素からなる列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 10.91 ms (1.00x) |
| `library3372_string` | OK | 10.80 ms (0.990x) |
| `kasai_from_sa` | OK | 10.04 ms (0.921x) |
| `library3372_full` | OK | 14.48 ms (1.33x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
