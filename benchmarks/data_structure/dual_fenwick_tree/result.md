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
| `library3372` | OK | 7.49 us (1.00x) | 112.7 us (1.00x) | 120.5 us (1.00x) |
| `simple_bit` | OK | 12.10 us (1.62x) | 114.4 us (1.02x) | 127.0 us (1.05x) |
| `library3372_fenwick_tree` | OK | 14.38 us (1.92x) | 129.4 us (1.15x) | 142.9 us (1.19x) |
| `library3372_range_add_range_sum` | OK | 14.75 us (1.97x) | 139.8 us (1.24x) | 154.7 us (1.28x) |
| `library3372_lazy_segment_tree` | OK | 19.59 us (2.62x) | 434.9 us (3.86x) | 455.0 us (3.78x) |
| `naive` | OK | - | 189.8 us (1.68x) | 189.8 us (1.58x) |

## build_heavy_large

要素数 $N = 1000000$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.519 ms (1.00x) | 1.09 us (1.00x) | 4.520 ms (1.00x) |
| `simple_bit` | OK | 8.888 ms (1.97x) | 1.44 us (1.32x) | 8.889 ms (1.97x) |
| `library3372_fenwick_tree` | OK | 9.075 ms (2.01x) | 1.11 us (1.01x) | 9.076 ms (2.01x) |
| `library3372_range_add_range_sum` | OK | 8.913 ms (1.97x) | 1.72 us (1.58x) | 8.915 ms (1.97x) |
| `library3372_lazy_segment_tree` | OK | 12.10 ms (2.68x) | 6.75 us (6.19x) | 12.11 ms (2.68x) |
| `naive` | OK | - | 234.6 us (215x) | 234.6 us (0.0519x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.250 ms (1.00x) | 19.22 ms (1.00x) | 21.46 ms (1.00x) |
| `simple_bit` | OK | 4.231 ms (1.88x) | 21.54 ms (1.12x) | 25.74 ms (1.20x) |
| `library3372_fenwick_tree` | OK | 4.460 ms (1.98x) | 22.64 ms (1.18x) | 27.18 ms (1.27x) |
| `library3372_range_add_range_sum` | OK | 4.299 ms (1.91x) | 32.27 ms (1.68x) | 36.57 ms (1.70x) |
| `library3372_lazy_segment_tree` | OK | 6.155 ms (2.74x) | 116.4 ms (6.06x) | 123.7 ms (5.76x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、短い区間への加算を中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.304 ms (1.00x) | 13.85 ms (1.00x) | 16.22 ms (1.00x) |
| `simple_bit` | OK | 4.314 ms (1.87x) | 19.09 ms (1.38x) | 23.50 ms (1.45x) |
| `library3372_fenwick_tree` | OK | 4.426 ms (1.92x) | 19.74 ms (1.43x) | 24.14 ms (1.49x) |
| `library3372_range_add_range_sum` | OK | 4.203 ms (1.82x) | 24.00 ms (1.73x) | 28.25 ms (1.74x) |
| `library3372_lazy_segment_tree` | OK | 6.174 ms (2.68x) | 79.74 ms (5.76x) | 86.88 ms (5.36x) |
| `naive` | OK | - | 8.783 ms (0.634x) | 8.783 ms (0.541x) |

## add_get_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、区間加算と一点取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.256 ms (1.00x) | 21.72 ms (1.00x) | 23.95 ms (1.00x) |
| `simple_bit` | OK | 4.215 ms (1.87x) | 23.65 ms (1.09x) | 27.84 ms (1.16x) |
| `library3372_fenwick_tree` | OK | 4.432 ms (1.96x) | 24.65 ms (1.13x) | 30.31 ms (1.27x) |
| `library3372_range_add_range_sum` | OK | 4.290 ms (1.90x) | 33.23 ms (1.53x) | 37.70 ms (1.57x) |
| `library3372_lazy_segment_tree` | OK | 6.093 ms (2.70x) | 125.6 ms (5.78x) | 131.5 ms (5.49x) |
| `naive` | SKIP | - | - | - |

## adversarial_524288

要素数 $N = 524288$、クエリ数 $Q = 1000000$ で、区間の端点が境界に偏る最悪に近いアクセスを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.362 ms (1.00x) | 16.87 ms (1.00x) | 19.23 ms (1.00x) |
| `simple_bit` | OK | 4.877 ms (2.07x) | 18.79 ms (1.11x) | 23.70 ms (1.23x) |
| `library3372_fenwick_tree` | OK | 4.706 ms (1.99x) | 17.91 ms (1.06x) | 22.92 ms (1.19x) |
| `library3372_range_add_range_sum` | OK | 4.409 ms (1.87x) | 20.56 ms (1.22x) | 25.12 ms (1.31x) |
| `library3372_lazy_segment_tree` | OK | 6.845 ms (2.90x) | 106.4 ms (6.31x) | 114.6 ms (5.96x) |
| `naive` | SKIP | - | - | - |

## adversarial_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ で、区間の端点が境界に偏る最悪に近いアクセスを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.384 ms (1.00x) | 16.24 ms (1.00x) | 18.59 ms (1.00x) |
| `simple_bit` | OK | 4.714 ms (1.98x) | 16.94 ms (1.04x) | 22.09 ms (1.19x) |
| `library3372_fenwick_tree` | OK | 4.587 ms (1.92x) | 17.81 ms (1.10x) | 22.41 ms (1.21x) |
| `library3372_range_add_range_sum` | OK | 4.363 ms (1.83x) | 20.23 ms (1.25x) | 25.20 ms (1.36x) |
| `library3372_lazy_segment_tree` | OK | 11.23 ms (4.71x) | 147.4 ms (9.08x) | 159.8 ms (8.59x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
