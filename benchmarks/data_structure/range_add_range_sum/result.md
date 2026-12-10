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
| `library3372` | OK | 13.35 us (1.00x) | 241.5 us (1.00x) | 254.8 us (1.00x) |
| `library3372_fenwick_tree` | OK | 12.07 us (0.904x) | 448.2 us (1.86x) | 460.5 us (1.81x) |
| `library3372_lazy_segment_tree` | OK | 30.43 us (2.28x) | 811.7 us (3.36x) | 841.5 us (3.30x) |
| `naive` | OK | - | 730.0 us (3.02x) | 730.0 us (2.86x) |

## build_heavy_large

要素数 $N = 1000000$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 9.022 ms (1.00x) | 3.46 us (1.00x) | 9.026 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 8.272 ms (0.917x) | 12.56 us (3.63x) | 8.285 ms (0.918x) |
| `library3372_lazy_segment_tree` | OK | 19.03 ms (2.11x) | 17.63 us (5.10x) | 19.05 ms (2.11x) |
| `naive` | OK | - | 1.311 ms (379x) | 1.311 ms (0.145x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.213 ms (1.00x) | 66.96 ms (1.00x) | 71.78 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.140 ms (0.983x) | 196.6 ms (2.94x) | 200.6 ms (2.79x) |
| `library3372_lazy_segment_tree` | OK | 10.99 ms (2.61x) | 291.8 ms (4.36x) | 302.8 ms (4.22x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、短い区間への操作を中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.372 ms (1.00x) | 26.40 ms (1.00x) | 30.82 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.244 ms (0.971x) | 47.17 ms (1.79x) | 51.41 ms (1.67x) |
| `library3372_lazy_segment_tree` | OK | 10.64 ms (2.43x) | 190.5 ms (7.22x) | 201.0 ms (6.52x) |
| `naive` | OK | - | 12.76 ms (0.483x) | 12.76 ms (0.414x) |

## binary_search_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、二分探索クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.136 ms (1.00x) | 117.5 ms (1.00x) | 121.6 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 3.900 ms (0.943x) | 403.1 ms (3.43x) | 407.0 ms (3.35x) |
| `library3372_lazy_segment_tree` | OK | 10.37 ms (2.51x) | 304.9 ms (2.60x) | 314.7 ms (2.59x) |
| `naive` | SKIP | - | - | - |

## add_sum_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、区間加算と区間和取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.298 ms (1.00x) | 45.44 ms (1.00x) | 49.72 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.137 ms (0.963x) | 85.72 ms (1.89x) | 89.69 ms (1.80x) |
| `library3372_lazy_segment_tree` | OK | 11.82 ms (2.75x) | 305.2 ms (6.72x) | 316.6 ms (6.37x) |
| `naive` | SKIP | - | - | - |

## random_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.325 ms (1.00x) | 67.69 ms (1.00x) | 71.97 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.234 ms (0.979x) | 197.3 ms (2.91x) | 202.1 ms (2.81x) |
| `library3372_lazy_segment_tree` | OK | 19.41 ms (4.49x) | 324.4 ms (4.79x) | 345.4 ms (4.80x) |
| `naive` | SKIP | - | - | - |

## get_only_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ で、一点取得 `get` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.247 ms (1.00x) | 33.04 ms (1.00x) | 37.32 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.085 ms (0.962x) | 63.82 ms (1.93x) | 68.05 ms (1.82x) |
| `library3372_lazy_segment_tree` | OK | 10.25 ms (2.41x) | 298.0 ms (9.02x) | 308.1 ms (8.26x) |
| `naive` | OK | - | 6.211 ms (0.188x) | 6.211 ms (0.166x) |

## sum_point_only_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ で、長さ 1 の区間和 `sum(p, p + 1)` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.277 ms (1.00x) | 47.97 ms (1.00x) | 52.16 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.274 ms (0.999x) | 65.55 ms (1.37x) | 70.74 ms (1.36x) |
| `library3372_lazy_segment_tree` | OK | 10.98 ms (2.57x) | 296.5 ms (6.18x) | 307.5 ms (5.90x) |
| `naive` | OK | - | 7.982 ms (0.166x) | 7.982 ms (0.153x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
