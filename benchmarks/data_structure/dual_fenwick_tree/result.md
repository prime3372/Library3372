# dual_fenwick_tree

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::DualFenwickTree` による実装です。 |
| `simple_bit` | 通常の Fenwick Tree を差分配列に適用する一般的な実装です。 |
| `library3372_fenwick_tree` | `library3372::FenwickTree` を差分配列に適用する実装です。 |
| `library3372_range_add_range_sum` | `library3372::RangeAddRangeSum` による実装です。 |
| `library3372_lazy_segment_tree` | `library3372::LazySegmentTree` による実装です。 |
| `naive` | 配列を直接更新・参照する素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `build` | データ構造の構築時間です。 |
| `queries` | 全クエリの処理時間です。 |
| `total` | 構築とクエリ処理を含めた全体の実行時間です。 |

## random_small

要素数 $N = 2000$、クエリ数 $Q = 8000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.62 us (1.00x) | 109.7 us (1.00x) | 116.4 us (1.00x) |
| `simple_bit` | OK | 10.98 us (1.66x) | 111.2 us (1.01x) | 122.4 us (1.05x) |
| `library3372_fenwick_tree` | OK | 12.45 us (1.88x) | 119.9 us (1.09x) | 133.5 us (1.15x) |
| `library3372_range_add_range_sum` | OK | 12.65 us (1.91x) | 134.1 us (1.22x) | 147.0 us (1.26x) |
| `library3372_lazy_segment_tree` | OK | 16.88 us (2.55x) | 416.0 us (3.79x) | 433.4 us (3.72x) |
| `naive` | OK | - | 181.8 us (1.66x) | 181.8 us (1.56x) |

## build_heavy_large

要素数 $N = 1000000$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.483 ms (1.00x) | 1.06 us (1.00x) | 4.484 ms (1.00x) |
| `simple_bit` | OK | 8.842 ms (1.97x) | 1.37 us (1.29x) | 8.843 ms (1.97x) |
| `library3372_fenwick_tree` | OK | 9.049 ms (2.02x) | 1.12 us (1.06x) | 9.050 ms (2.02x) |
| `library3372_range_add_range_sum` | OK | 8.775 ms (1.96x) | 1.68 us (1.59x) | 8.776 ms (1.96x) |
| `library3372_lazy_segment_tree` | OK | 12.19 ms (2.72x) | 6.79 us (6.40x) | 12.19 ms (2.72x) |
| `naive` | OK | - | 212.6 us (200x) | 212.6 us (0.0474x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.385 ms (1.00x) | 19.97 ms (1.00x) | 22.37 ms (1.00x) |
| `simple_bit` | OK | 4.357 ms (1.83x) | 21.52 ms (1.08x) | 26.57 ms (1.19x) |
| `library3372_fenwick_tree` | OK | 4.486 ms (1.88x) | 21.57 ms (1.08x) | 26.05 ms (1.16x) |
| `library3372_range_add_range_sum` | OK | 4.257 ms (1.78x) | 32.43 ms (1.62x) | 36.74 ms (1.64x) |
| `library3372_lazy_segment_tree` | OK | 6.615 ms (2.77x) | 118.8 ms (5.95x) | 125.4 ms (5.61x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、短い区間への加算を中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.497 ms (1.00x) | 15.41 ms (1.00x) | 17.91 ms (1.00x) |
| `simple_bit` | OK | 4.703 ms (1.88x) | 20.47 ms (1.33x) | 25.11 ms (1.40x) |
| `library3372_fenwick_tree` | OK | 4.743 ms (1.90x) | 19.88 ms (1.29x) | 24.59 ms (1.37x) |
| `library3372_range_add_range_sum` | OK | 4.432 ms (1.78x) | 25.67 ms (1.67x) | 30.30 ms (1.69x) |
| `library3372_lazy_segment_tree` | OK | 6.558 ms (2.63x) | 94.38 ms (6.13x) | 100.8 ms (5.63x) |
| `naive` | OK | - | 9.162 ms (0.595x) | 9.162 ms (0.511x) |

## add_get_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、区間加算と一点取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.552 ms (1.00x) | 23.98 ms (1.00x) | 26.53 ms (1.00x) |
| `simple_bit` | OK | 4.790 ms (1.88x) | 24.14 ms (1.01x) | 28.93 ms (1.09x) |
| `library3372_fenwick_tree` | OK | 5.448 ms (2.13x) | 24.48 ms (1.02x) | 29.90 ms (1.13x) |
| `library3372_range_add_range_sum` | OK | 5.174 ms (2.03x) | 35.40 ms (1.48x) | 40.49 ms (1.53x) |
| `library3372_lazy_segment_tree` | OK | 6.513 ms (2.55x) | 128.0 ms (5.34x) | 135.4 ms (5.10x) |
| `naive` | SKIP | - | - | - |

## adversarial_524288

要素数 $N = 524288$、クエリ数 $Q = 1000000$ で、区間の端点が境界に偏る最悪に近いアクセスを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.816 ms (1.00x) | 17.40 ms (1.00x) | 20.32 ms (1.00x) |
| `simple_bit` | OK | 4.935 ms (1.75x) | 19.17 ms (1.10x) | 24.23 ms (1.19x) |
| `library3372_fenwick_tree` | OK | 4.764 ms (1.69x) | 18.99 ms (1.09x) | 23.74 ms (1.17x) |
| `library3372_range_add_range_sum` | OK | 4.710 ms (1.67x) | 21.78 ms (1.25x) | 27.57 ms (1.36x) |
| `library3372_lazy_segment_tree` | OK | 6.474 ms (2.30x) | 108.0 ms (6.20x) | 114.4 ms (5.63x) |
| `naive` | SKIP | - | - | - |

## adversarial_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ で、区間の端点が境界に偏る最悪に近いアクセスを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.473 ms (1.00x) | 16.49 ms (1.00x) | 18.98 ms (1.00x) |
| `simple_bit` | OK | 5.034 ms (2.04x) | 17.38 ms (1.05x) | 22.43 ms (1.18x) |
| `library3372_fenwick_tree` | OK | 4.909 ms (1.98x) | 18.47 ms (1.12x) | 23.47 ms (1.24x) |
| `library3372_range_add_range_sum` | OK | 4.586 ms (1.85x) | 22.89 ms (1.39x) | 27.55 ms (1.45x) |
| `library3372_lazy_segment_tree` | OK | 11.91 ms (4.82x) | 169.8 ms (10.3x) | 181.5 ms (9.56x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
