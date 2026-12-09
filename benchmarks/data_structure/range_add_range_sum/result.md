# range_add_range_sum

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::RangeAddRangeSum` による実装です。 |
| `library3372_fenwick_tree` | 2 本の `library3372::FenwickTree` を組み合わせた実装です。 |
| `library3372_lazy_segment_tree` | `library3372::LazySegmentTree` による実装です。 |
| `naive` | 配列を直接更新・走査する素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `build` | データ構造の構築時間です。 |
| `queries` | 全クエリの処理時間です。 |
| `total` | 構築とクエリ処理を含めた全体の実行時間です。 |

## random_small

要素数 $N = 2000$、クエリ数 $Q = 8000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.98 us (1.00x) | 235.0 us (1.00x) | 247.9 us (1.00x) |
| `library3372_fenwick_tree` | OK | 11.92 us (0.918x) | 418.6 us (1.78x) | 431.3 us (1.74x) |
| `library3372_lazy_segment_tree` | OK | 28.91 us (2.23x) | 839.1 us (3.57x) | 869.5 us (3.51x) |
| `naive` | OK | - | 696.8 us (2.97x) | 696.8 us (2.81x) |

## build_heavy_large

要素数 $N = 1000000$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 8.845 ms (1.00x) | 4.12 us (1.00x) | 8.850 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 8.107 ms (0.917x) | 10.71 us (2.60x) | 8.117 ms (0.917x) |
| `library3372_lazy_segment_tree` | OK | 18.50 ms (2.09x) | 16.38 us (3.97x) | 18.52 ms (2.09x) |
| `naive` | OK | - | 1.153 ms (279x) | 1.153 ms (0.130x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.134 ms (1.00x) | 65.08 ms (1.00x) | 69.22 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.569 ms (1.11x) | 180.6 ms (2.78x) | 186.8 ms (2.70x) |
| `library3372_lazy_segment_tree` | OK | 11.25 ms (2.72x) | 312.1 ms (4.80x) | 323.4 ms (4.67x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、短い区間への操作を中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.261 ms (1.00x) | 25.71 ms (1.00x) | 30.22 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 3.991 ms (0.937x) | 42.60 ms (1.66x) | 46.73 ms (1.55x) |
| `library3372_lazy_segment_tree` | OK | 10.80 ms (2.53x) | 209.8 ms (8.16x) | 220.9 ms (7.31x) |
| `naive` | OK | - | 12.52 ms (0.487x) | 12.52 ms (0.414x) |

## binary_search_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、二分探索クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.190 ms (1.00x) | 119.6 ms (1.00x) | 123.7 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.069 ms (0.971x) | 360.0 ms (3.01x) | 364.0 ms (2.94x) |
| `library3372_lazy_segment_tree` | OK | 10.27 ms (2.45x) | 312.2 ms (2.61x) | 322.5 ms (2.61x) |
| `naive` | SKIP | - | - | - |

## add_sum_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、区間加算と区間和取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.187 ms (1.00x) | 41.25 ms (1.00x) | 45.38 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 3.989 ms (0.953x) | 81.67 ms (1.98x) | 85.66 ms (1.89x) |
| `library3372_lazy_segment_tree` | OK | 10.52 ms (2.51x) | 323.0 ms (7.83x) | 334.4 ms (7.37x) |
| `naive` | SKIP | - | - | - |

## random_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.667 ms (1.00x) | 65.43 ms (1.00x) | 69.73 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.229 ms (0.906x) | 185.1 ms (2.83x) | 189.3 ms (2.71x) |
| `library3372_lazy_segment_tree` | OK | 18.68 ms (4.00x) | 342.6 ms (5.24x) | 361.3 ms (5.18x) |
| `naive` | SKIP | - | - | - |

## get_only_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ で、一点取得 `get` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.161 ms (1.00x) | 32.06 ms (1.00x) | 36.13 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.050 ms (0.973x) | 63.21 ms (1.97x) | 69.11 ms (1.91x) |
| `library3372_lazy_segment_tree` | OK | 9.863 ms (2.37x) | 279.2 ms (8.71x) | 289.1 ms (8.00x) |
| `naive` | OK | - | 6.323 ms (0.197x) | 6.323 ms (0.175x) |

## sum_point_only_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ で、長さ 1 の区間和 `sum(p, p + 1)` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.217 ms (1.00x) | 42.43 ms (1.00x) | 47.30 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.424 ms (1.05x) | 66.50 ms (1.57x) | 71.16 ms (1.50x) |
| `library3372_lazy_segment_tree` | OK | 12.86 ms (3.05x) | 273.6 ms (6.45x) | 286.4 ms (6.06x) |
| `naive` | OK | - | 6.875 ms (0.162x) | 6.875 ms (0.145x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
