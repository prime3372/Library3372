# rolling_hash

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::RollingHash` において `same` と `lcp` を使う実装です。 |
| `library3372_get_compare` | `library3372::RollingHash` において一致判定を `get` どうしの比較で行う実装です。 |
| `library3372_int` | `int` 型の列を受け取る `library3372::RollingHash` の実装です。 |
| `library3372_string` | `std::string` を受け取る `library3372::RollingHash` の実装です。 |
| `plain` | 法 $2^{61} - 1$ を用いる標準的なローリングハッシュの実装です。 |
| `library3372_sa_lcp` | `suffix_array`、`lcp_array`、`DisjointSparseTable` を組み合わせて厳密に処理する実装です。 |
| `naive` | 部分列を毎回 1 要素ずつ比較する素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `build` | 前計算とデータ構造の構築時間です。 |
| `query` | 全クエリの処理時間です。 |
| `total` | 構築とクエリ処理を含めた全体の実行時間です。 |

## random_small

長さ $N = 2000$、クエリ数 $Q = 2000$、値域 $[0, 25]$ のランダムな整数列とクエリのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.45 us (1.00x) | 12.71 us (1.00x) | 39.16 us (1.00x) |
| `library3372_get_compare` | OK | 26.62 us (1.01x) | 12.52 us (0.985x) | 39.16 us (1.00x) |
| `library3372_int` | OK | 26.89 us (1.02x) | 16.81 us (1.32x) | 43.55 us (1.11x) |
| `library3372_string` | OK | 26.27 us (0.993x) | 16.59 us (1.31x) | 42.92 us (1.10x) |
| `plain` | OK | 22.44 us (0.848x) | 56.72 us (4.46x) | 79.24 us (2.02x) |
| `library3372_sa_lcp` | OK | 89.96 us (3.40x) | 14.98 us (1.18x) | 105.2 us (2.69x) |
| `naive` | OK | - | 17.20 us (1.35x) | 17.20 us (0.439x) |

## random_ascii_large

長さ $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$、値域 $[0, 25]$ のランダムな整数列とクエリのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.250 ms (1.00x) | 5.230 ms (1.00x) | 11.87 ms (1.00x) |
| `library3372_get_compare` | OK | 6.287 ms (1.01x) | 6.022 ms (1.15x) | 12.56 ms (1.06x) |
| `library3372_int` | OK | 6.454 ms (1.03x) | 6.650 ms (1.27x) | 13.38 ms (1.13x) |
| `library3372_string` | OK | 6.223 ms (0.996x) | 6.455 ms (1.23x) | 12.88 ms (1.09x) |
| `plain` | OK | 5.751 ms (0.920x) | 52.10 ms (9.96x) | 59.88 ms (5.05x) |
| `library3372_sa_lcp` | OK | 40.51 ms (6.48x) | 11.70 ms (2.24x) | 53.60 ms (4.52x) |
| `naive` | SKIP | - | - | - |

## random_binary_large

長さ $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$、値域 $[0, 1]$ のランダムな整数列とクエリのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.146 ms (1.00x) | 11.28 ms (1.00x) | 17.42 ms (1.00x) |
| `library3372_get_compare` | OK | 6.264 ms (1.02x) | 10.97 ms (0.973x) | 17.33 ms (0.995x) |
| `library3372_int` | OK | 6.252 ms (1.02x) | 13.10 ms (1.16x) | 19.80 ms (1.14x) |
| `library3372_string` | OK | 6.139 ms (0.999x) | 12.46 ms (1.11x) | 19.58 ms (1.12x) |
| `plain` | OK | 5.730 ms (0.932x) | 53.82 ms (4.77x) | 59.57 ms (3.42x) |
| `library3372_sa_lcp` | OK | 39.88 ms (6.49x) | 11.19 ms (0.992x) | 52.22 ms (3.00x) |
| `naive` | SKIP | - | - | - |

## random_int_large

長さ $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$、値域 $[-10^9, 10^9]$ のランダムな整数列とクエリのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.143 ms (1.00x) | 4.413 ms (1.00x) | 10.67 ms (1.00x) |
| `library3372_get_compare` | OK | 6.439 ms (1.05x) | 4.521 ms (1.02x) | 11.10 ms (1.04x) |
| `library3372_int` | OK | 6.282 ms (1.02x) | 6.002 ms (1.36x) | 12.44 ms (1.17x) |
| `library3372_string` | SKIP | - | - | - |
| `plain` | OK | 5.780 ms (0.941x) | 54.48 ms (12.3x) | 59.96 ms (5.62x) |
| `library3372_sa_lcp` | OK | 59.93 ms (9.76x) | 11.16 ms (2.53x) | 71.76 ms (6.73x) |
| `naive` | SKIP | - | - | - |

## random_ll_large

長さ $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$、値域 $[-10^{18}, 10^{18}]$ のランダムな整数列とクエリのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 7.960 ms (1.00x) | 4.516 ms (1.00x) | 12.83 ms (1.00x) |
| `library3372_get_compare` | OK | 7.938 ms (0.997x) | 4.719 ms (1.04x) | 12.63 ms (0.984x) |
| `library3372_int` | SKIP | - | - | - |
| `library3372_string` | SKIP | - | - | - |
| `plain` | OK | 5.914 ms (0.743x) | 54.11 ms (12.0x) | 60.09 ms (4.68x) |
| `library3372_sa_lcp` | OK | 63.52 ms (7.98x) | 11.29 ms (2.50x) | 75.20 ms (5.86x) |
| `naive` | SKIP | - | - | - |

## near_match_large

長さ $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ で、LCP が長くなりやすいほぼ一致する部分列のクエリを含むケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.169 ms (1.00x) | 73.34 ms (1.00x) | 79.46 ms (1.00x) |
| `library3372_get_compare` | OK | 6.828 ms (1.11x) | 64.31 ms (0.877x) | 70.85 ms (0.892x) |
| `library3372_int` | OK | 6.081 ms (0.986x) | 64.89 ms (0.885x) | 70.93 ms (0.893x) |
| `library3372_string` | OK | 6.279 ms (1.02x) | 66.58 ms (0.908x) | 72.86 ms (0.917x) |
| `plain` | OK | 5.656 ms (0.917x) | 80.19 ms (1.09x) | 85.75 ms (1.08x) |
| `library3372_sa_lcp` | OK | 29.00 ms (4.70x) | 8.573 ms (0.117x) | 37.57 ms (0.473x) |
| `naive` | SKIP | - | - | - |

## all_equal_large

長さ $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ で、すべて同じ要素からなる列に対するケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.493 ms (1.00x) | 8.831 ms (1.00x) | 15.48 ms (1.00x) |
| `library3372_get_compare` | OK | 6.349 ms (0.978x) | 7.632 ms (0.864x) | 14.53 ms (0.939x) |
| `library3372_int` | OK | 6.204 ms (0.956x) | 9.860 ms (1.12x) | 16.09 ms (1.04x) |
| `library3372_string` | OK | 6.236 ms (0.960x) | 9.457 ms (1.07x) | 15.83 ms (1.02x) |
| `plain` | OK | 5.625 ms (0.866x) | 77.14 ms (8.73x) | 82.76 ms (5.35x) |
| `library3372_sa_lcp` | OK | 27.52 ms (4.24x) | 9.120 ms (1.03x) | 37.22 ms (2.40x) |
| `naive` | SKIP | - | - | - |

## same_only_large

長さ $N = 5 \times 10^5$、クエリ数 $Q = 10^6$ で、一致判定クエリのみを行うケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.348 ms (1.00x) | 8.097 ms (1.00x) | 15.17 ms (1.00x) |
| `library3372_get_compare` | OK | 6.228 ms (0.981x) | 7.764 ms (0.959x) | 14.55 ms (0.959x) |
| `library3372_int` | OK | 7.139 ms (1.12x) | 12.79 ms (1.58x) | 19.08 ms (1.26x) |
| `library3372_string` | OK | 6.173 ms (0.972x) | 12.45 ms (1.54x) | 19.12 ms (1.26x) |
| `plain` | OK | 5.785 ms (0.911x) | 6.398 ms (0.790x) | 12.39 ms (0.817x) |
| `library3372_sa_lcp` | OK | 42.23 ms (6.65x) | 17.67 ms (2.18x) | 60.06 ms (3.96x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
