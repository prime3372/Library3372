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
| `library3372` | OK | 29.80 us (1.00x) | 13.26 us (1.00x) | 43.27 us (1.00x) |
| `library3372_get_compare` | OK | 29.30 us (0.983x) | 13.11 us (0.989x) | 42.45 us (0.981x) |
| `library3372_int` | OK | 29.63 us (0.994x) | 17.65 us (1.33x) | 47.12 us (1.09x) |
| `library3372_string` | OK | 29.07 us (0.976x) | 17.07 us (1.29x) | 46.45 us (1.07x) |
| `plain` | OK | 24.95 us (0.837x) | 60.29 us (4.55x) | 85.12 us (1.97x) |
| `library3372_sa_lcp` | OK | 99.65 us (3.34x) | 15.57 us (1.17x) | 115.9 us (2.68x) |
| `naive` | OK | - | 18.11 us (1.37x) | 18.11 us (0.419x) |

## random_ascii_large

長さ $N = 500000$、クエリ数 $Q = 500000$、値域 $[0, 25]$ のランダムな整数列とクエリのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.301 ms (1.00x) | 5.191 ms (1.00x) | 11.47 ms (1.00x) |
| `library3372_get_compare` | OK | 6.369 ms (1.01x) | 5.223 ms (1.01x) | 11.70 ms (1.02x) |
| `library3372_int` | OK | 6.379 ms (1.01x) | 6.815 ms (1.31x) | 13.31 ms (1.16x) |
| `library3372_string` | OK | 6.291 ms (0.998x) | 6.722 ms (1.29x) | 13.12 ms (1.14x) |
| `plain` | OK | 5.761 ms (0.914x) | 50.69 ms (9.76x) | 56.73 ms (4.95x) |
| `library3372_sa_lcp` | OK | 39.92 ms (6.34x) | 11.47 ms (2.21x) | 51.51 ms (4.49x) |
| `naive` | SKIP | - | - | - |

## random_binary_large

長さ $N = 500000$、クエリ数 $Q = 500000$、値域 $[0, 1]$ のランダムな整数列とクエリのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.333 ms (1.00x) | 11.49 ms (1.00x) | 17.76 ms (1.00x) |
| `library3372_get_compare` | OK | 6.306 ms (0.996x) | 11.45 ms (0.997x) | 17.77 ms (1.00x) |
| `library3372_int` | OK | 6.379 ms (1.01x) | 13.22 ms (1.15x) | 19.53 ms (1.10x) |
| `library3372_string` | OK | 6.244 ms (0.986x) | 13.19 ms (1.15x) | 19.71 ms (1.11x) |
| `plain` | OK | 5.825 ms (0.920x) | 51.59 ms (4.49x) | 57.37 ms (3.23x) |
| `library3372_sa_lcp` | OK | 39.76 ms (6.28x) | 11.51 ms (1.00x) | 51.28 ms (2.89x) |
| `naive` | SKIP | - | - | - |

## random_int_large

長さ $N = 500000$、クエリ数 $Q = 500000$、値域 $[-1000000000, 1000000000]$ のランダムな整数列とクエリのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.420 ms (1.00x) | 4.936 ms (1.00x) | 11.34 ms (1.00x) |
| `library3372_get_compare` | OK | 6.457 ms (1.01x) | 4.806 ms (0.974x) | 11.31 ms (0.997x) |
| `library3372_int` | OK | 6.427 ms (1.00x) | 6.192 ms (1.25x) | 12.53 ms (1.10x) |
| `library3372_string` | SKIP | - | - | - |
| `plain` | OK | 5.738 ms (0.894x) | 51.61 ms (10.5x) | 57.59 ms (5.08x) |
| `library3372_sa_lcp` | OK | 59.06 ms (9.20x) | 11.42 ms (2.31x) | 70.68 ms (6.23x) |
| `naive` | SKIP | - | - | - |

## random_ll_large

長さ $N = 500000$、クエリ数 $Q = 500000$、値域 $[-1000000000000000000, 1000000000000000000]$ のランダムな整数列とクエリのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 8.097 ms (1.00x) | 5.016 ms (1.00x) | 13.12 ms (1.00x) |
| `library3372_get_compare` | OK | 8.122 ms (1.00x) | 4.931 ms (0.983x) | 13.08 ms (0.997x) |
| `library3372_int` | SKIP | - | - | - |
| `library3372_string` | SKIP | - | - | - |
| `plain` | OK | 5.746 ms (0.710x) | 51.44 ms (10.3x) | 57.16 ms (4.36x) |
| `library3372_sa_lcp` | OK | 62.76 ms (7.75x) | 11.67 ms (2.33x) | 75.44 ms (5.75x) |
| `naive` | SKIP | - | - | - |

## near_match_large

長さ $N = 500000$、クエリ数 $Q = 500000$ で、LCP が長くなりやすいほぼ一致する部分列のクエリを含むケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.305 ms (1.00x) | 67.69 ms (1.00x) | 74.00 ms (1.00x) |
| `library3372_get_compare` | OK | 6.388 ms (1.01x) | 64.41 ms (0.952x) | 71.25 ms (0.963x) |
| `library3372_int` | OK | 6.842 ms (1.09x) | 79.93 ms (1.18x) | 86.58 ms (1.17x) |
| `library3372_string` | OK | 6.400 ms (1.02x) | 68.39 ms (1.01x) | 74.82 ms (1.01x) |
| `plain` | OK | 6.858 ms (1.09x) | 83.12 ms (1.23x) | 88.77 ms (1.20x) |
| `library3372_sa_lcp` | OK | 27.77 ms (4.40x) | 7.954 ms (0.118x) | 35.70 ms (0.482x) |
| `naive` | SKIP | - | - | - |

## all_equal_large

長さ $N = 500000$、クエリ数 $Q = 500000$ で、すべて同じ要素からなる列に対するケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.237 ms (1.00x) | 8.856 ms (1.00x) | 15.13 ms (1.00x) |
| `library3372_get_compare` | OK | 6.402 ms (1.03x) | 7.623 ms (0.861x) | 14.03 ms (0.927x) |
| `library3372_int` | OK | 6.291 ms (1.01x) | 9.934 ms (1.12x) | 16.22 ms (1.07x) |
| `library3372_string` | OK | 6.217 ms (0.997x) | 9.827 ms (1.11x) | 16.08 ms (1.06x) |
| `plain` | OK | 5.605 ms (0.899x) | 74.15 ms (8.37x) | 80.12 ms (5.30x) |
| `library3372_sa_lcp` | OK | 26.17 ms (4.20x) | 8.919 ms (1.01x) | 35.02 ms (2.31x) |
| `naive` | SKIP | - | - | - |

## same_only_large

長さ $N = 500000$、クエリ数 $Q = 1000000$ で、一致判定クエリのみを行うケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.421 ms (1.00x) | 8.594 ms (1.00x) | 14.88 ms (1.00x) |
| `library3372_get_compare` | OK | 6.555 ms (1.02x) | 8.217 ms (0.956x) | 14.69 ms (0.987x) |
| `library3372_int` | OK | 6.395 ms (0.996x) | 13.08 ms (1.52x) | 19.45 ms (1.31x) |
| `library3372_string` | OK | 6.367 ms (0.992x) | 12.98 ms (1.51x) | 19.32 ms (1.30x) |
| `plain` | OK | 5.783 ms (0.901x) | 6.393 ms (0.744x) | 12.21 ms (0.820x) |
| `library3372_sa_lcp` | OK | 41.80 ms (6.51x) | 20.61 ms (2.40x) | 63.27 ms (4.25x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
