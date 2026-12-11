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
| `library3372` | OK | 12.43 us (1.00x) | 226.0 us (1.00x) | 238.5 us (1.00x) |
| `library3372_fenwick_tree` | OK | 11.58 us (0.931x) | 420.6 us (1.86x) | 432.8 us (1.81x) |
| `library3372_lazy_segment_tree` | OK | 28.22 us (2.27x) | 772.2 us (3.42x) | 801.0 us (3.36x) |
| `naive` | OK | - | 668.3 us (2.96x) | 668.3 us (2.80x) |

## build_heavy_large

要素数 $N = 10^6$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.58 ms (1.00x) | 4.65 us (1.00x) | 11.59 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 8.306 ms (0.717x) | 13.74 us (2.95x) | 8.319 ms (0.718x) |
| `library3372_lazy_segment_tree` | OK | 25.06 ms (2.16x) | 22.71 us (4.88x) | 25.08 ms (2.16x) |
| `naive` | OK | - | 1.170 ms (251x) | 1.170 ms (0.101x) |

## random_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 10^6$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.367 ms (1.00x) | 64.14 ms (1.00x) | 68.39 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.174 ms (0.956x) | 195.0 ms (3.04x) | 199.2 ms (2.91x) |
| `library3372_lazy_segment_tree` | OK | 10.28 ms (2.35x) | 326.4 ms (5.09x) | 336.7 ms (4.92x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 10^6$ で、短い区間への操作を中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.282 ms (1.00x) | 25.90 ms (1.00x) | 30.18 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.263 ms (0.996x) | 45.67 ms (1.76x) | 50.23 ms (1.66x) |
| `library3372_lazy_segment_tree` | OK | 10.41 ms (2.43x) | 201.6 ms (7.78x) | 212.0 ms (7.02x) |
| `naive` | OK | - | 12.84 ms (0.496x) | 12.84 ms (0.425x) |

## binary_search_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 10^6$ で、二分探索クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.270 ms (1.00x) | 107.7 ms (1.00x) | 112.2 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.162 ms (0.975x) | 365.0 ms (3.39x) | 368.9 ms (3.29x) |
| `library3372_lazy_segment_tree` | OK | 11.26 ms (2.64x) | 281.3 ms (2.61x) | 291.8 ms (2.60x) |
| `naive` | SKIP | - | - | - |

## add_sum_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 10^6$ で、区間加算と区間和取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.349 ms (1.00x) | 38.97 ms (1.00x) | 43.08 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 3.927 ms (0.903x) | 77.34 ms (1.98x) | 81.25 ms (1.89x) |
| `library3372_lazy_segment_tree` | OK | 10.71 ms (2.46x) | 314.1 ms (8.06x) | 325.0 ms (7.54x) |
| `naive` | SKIP | - | - | - |

## random_524289

要素数 $N = 524289$、クエリ数 $Q = 10^6$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.353 ms (1.00x) | 68.15 ms (1.00x) | 72.50 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.612 ms (1.06x) | 184.7 ms (2.71x) | 188.8 ms (2.60x) |
| `library3372_lazy_segment_tree` | OK | 18.35 ms (4.21x) | 296.6 ms (4.35x) | 315.3 ms (4.35x) |
| `naive` | SKIP | - | - | - |

## get_only_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ で、一点取得 `get` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.123 ms (1.00x) | 31.66 ms (1.00x) | 35.68 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.693 ms (1.14x) | 65.42 ms (2.07x) | 69.62 ms (1.95x) |
| `library3372_lazy_segment_tree` | OK | 10.54 ms (2.56x) | 287.9 ms (9.09x) | 298.0 ms (8.35x) |
| `naive` | OK | - | 6.073 ms (0.192x) | 6.073 ms (0.170x) |

## sum_point_only_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ で、長さ $1$ の区間和 `sum(p, p + 1)` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.420 ms (1.00x) | 44.07 ms (1.00x) | 48.28 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 4.223 ms (0.955x) | 64.87 ms (1.47x) | 69.10 ms (1.43x) |
| `library3372_lazy_segment_tree` | OK | 10.26 ms (2.32x) | 281.6 ms (6.39x) | 295.2 ms (6.11x) |
| `naive` | OK | - | 6.767 ms (0.154x) | 6.767 ms (0.140x) |

## random_huge

要素数 $N = 10^7$、クエリ数 $Q = 10^6$ のランダムな混合クエリを処理する超巨大ケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 93.75 ms (1.00x) | 395.0 ms (1.00x) | 488.8 ms (1.00x) |
| `library3372_fenwick_tree` | OK | 79.10 ms (0.844x) | 1422 ms (3.60x) | 1501 ms (3.07x) |
| `library3372_lazy_segment_tree` | OK | 275.6 ms (2.94x) | 842.0 ms (2.13x) | 1118 ms (2.29x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
