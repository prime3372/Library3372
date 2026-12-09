# lcp_array

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::lcp_array_from_sa` による実装です（Suffix Array 構築を含みません）。 |
| `kasai_from_sa` | 与えられた Suffix Array から Kasai のアルゴリズムで LCP Array を構築する一般的な実装です。 |
| `library3372_full` | `library3372::lcp_array` による実装です（Suffix Array 構築を含みます）。 |
| `library3372_string` | `std::string` 版の `library3372::lcp_array` による実装です。 |
| `naive` | 隣接する接尾辞を先頭から直接比較する素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## random_small

長さ $N = 2000$、文字種数 26 のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 17.28 us (1.00x) |
| `kasai_from_sa` | OK | 19.03 us (1.10x) |
| `library3372_full` | OK | 64.08 us (3.71x) |
| `library3372_string` | OK | 11.09 us (0.642x) |
| `naive` | OK | 13.21 us (0.765x) |

## random_ascii_large

長さ $N = 1000000$、文字種数 26 のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 12.92 ms (1.00x) |
| `kasai_from_sa` | OK | 19.07 ms (1.48x) |
| `library3372_full` | OK | 34.48 ms (2.67x) |
| `library3372_string` | OK | 12.10 ms (0.937x) |
| `naive` | SKIP | - |

## random_binary_large

長さ $N = 1000000$、文字種数 2 のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 13.97 ms (1.00x) |
| `kasai_from_sa` | OK | 19.20 ms (1.37x) |
| `library3372_full` | OK | 35.60 ms (2.55x) |
| `library3372_string` | OK | 12.68 ms (0.907x) |
| `naive` | SKIP | - |

## medium_sigma_large

長さ $N = 1000000$、文字種数 1000 のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 12.20 ms (1.00x) |
| `kasai_from_sa` | OK | 17.63 ms (1.45x) |
| `library3372_full` | OK | 36.28 ms (2.97x) |
| `library3372_string` | SKIP | - |
| `naive` | SKIP | - |

## random_1e9_large

長さ $N = 500000$、文字種数 1000000000 のランダムな列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 3.287 ms (1.00x) |
| `kasai_from_sa` | OK | 4.308 ms (1.31x) |
| `library3372_full` | OK | 12.15 ms (3.70x) |
| `library3372_string` | SKIP | - |
| `naive` | SKIP | - |

## fibonacci_large

長さ $N = 1000000$ のフィボナッチ文字列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 8.216 ms (1.00x) |
| `kasai_from_sa` | OK | 10.02 ms (1.22x) |
| `library3372_full` | OK | 21.55 ms (2.62x) |
| `library3372_string` | OK | 7.890 ms (0.960x) |
| `naive` | SKIP | - |

## thue_morse_large

長さ $N = 1000000$ の Thue-Morse 列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 12.02 ms (1.00x) |
| `kasai_from_sa` | OK | 12.09 ms (1.01x) |
| `library3372_full` | OK | 25.16 ms (2.09x) |
| `library3372_string` | OK | 12.26 ms (1.02x) |
| `naive` | SKIP | - |

## periodic_large

長さ $N = 1000000$、周期 7 の周期的な列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 6.665 ms (1.00x) |
| `kasai_from_sa` | OK | 6.062 ms (0.910x) |
| `library3372_full` | OK | 14.10 ms (2.12x) |
| `library3372_string` | OK | 6.628 ms (0.994x) |
| `naive` | SKIP | - |

## all_equal_large

長さ $N = 1000000$ で、すべて同じ要素からなる列のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372` | OK | 6.297 ms (1.00x) |
| `kasai_from_sa` | OK | 5.995 ms (0.952x) |
| `library3372_full` | OK | 8.752 ms (1.39x) |
| `library3372_string` | OK | 5.878 ms (0.933x) |
| `naive` | SKIP | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
