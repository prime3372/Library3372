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
| `library3372` | OK | 6.52 us (1.00x) | 103.1 us (1.00x) | 109.9 us (1.00x) |
| `simple_bit` | OK | 10.40 us (1.60x) | 104.7 us (1.02x) | 115.0 us (1.05x) |
| `library3372_fenwick_tree` | OK | 12.38 us (1.90x) | 112.6 us (1.09x) | 125.5 us (1.14x) |
| `library3372_range_add_range_sum` | OK | 12.56 us (1.93x) | 126.3 us (1.22x) | 138.9 us (1.26x) |
| `library3372_lazy_segment_tree` | OK | 16.98 us (2.61x) | 389.9 us (3.78x) | 407.4 us (3.71x) |
| `naive` | OK | - | 170.6 us (1.65x) | 170.6 us (1.55x) |

## build_heavy_large

要素数 $N = 1000000$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.154 ms (1.00x) | 1.59 us (1.00x) | 6.156 ms (1.00x) |
| `simple_bit` | OK | 10.04 ms (1.63x) | 2.18 us (1.38x) | 10.04 ms (1.63x) |
| `library3372_fenwick_tree` | OK | 11.95 ms (1.94x) | 1.75 us (1.10x) | 11.95 ms (1.94x) |
| `library3372_range_add_range_sum` | OK | 11.73 ms (1.91x) | 2.22 us (1.40x) | 11.73 ms (1.91x) |
| `library3372_lazy_segment_tree` | OK | 15.84 ms (2.57x) | 10.14 us (6.40x) | 15.85 ms (2.58x) |
| `naive` | OK | - | 261.9 us (165x) | 261.9 us (0.0426x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 3.031 ms (1.00x) | 23.30 ms (1.00x) | 26.34 ms (1.00x) |
| `simple_bit` | OK | 4.234 ms (1.40x) | 21.40 ms (0.918x) | 25.97 ms (0.986x) |
| `library3372_fenwick_tree` | OK | 5.119 ms (1.69x) | 22.51 ms (0.966x) | 28.88 ms (1.10x) |
| `library3372_range_add_range_sum` | OK | 4.722 ms (1.56x) | 32.91 ms (1.41x) | 38.49 ms (1.46x) |
| `library3372_lazy_segment_tree` | OK | 8.661 ms (2.86x) | 147.2 ms (6.32x) | 154.0 ms (5.85x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、短い区間への加算を中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 3.093 ms (1.00x) | 17.23 ms (1.00x) | 20.43 ms (1.00x) |
| `simple_bit` | OK | 5.337 ms (1.73x) | 23.07 ms (1.34x) | 29.03 ms (1.42x) |
| `library3372_fenwick_tree` | OK | 6.222 ms (2.01x) | 22.36 ms (1.30x) | 28.98 ms (1.42x) |
| `library3372_range_add_range_sum` | OK | 5.922 ms (1.91x) | 28.35 ms (1.65x) | 34.34 ms (1.68x) |
| `library3372_lazy_segment_tree` | OK | 8.865 ms (2.87x) | 109.3 ms (6.34x) | 118.6 ms (5.80x) |
| `naive` | OK | - | 11.32 ms (0.657x) | 11.32 ms (0.554x) |

## add_get_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、区間加算と一点取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 3.256 ms (1.00x) | 24.92 ms (1.00x) | 28.06 ms (1.00x) |
| `simple_bit` | OK | 5.238 ms (1.61x) | 25.43 ms (1.02x) | 30.67 ms (1.09x) |
| `library3372_fenwick_tree` | OK | 5.965 ms (1.83x) | 27.12 ms (1.09x) | 33.06 ms (1.18x) |
| `library3372_range_add_range_sum` | OK | 6.035 ms (1.85x) | 33.87 ms (1.36x) | 40.26 ms (1.43x) |
| `library3372_lazy_segment_tree` | OK | 9.321 ms (2.86x) | 301.4 ms (12.1x) | 314.6 ms (11.2x) |
| `naive` | SKIP | - | - | - |

## adversarial_524288

要素数 $N = 524288$、クエリ数 $Q = 1000000$ で、区間の端点が境界に偏る最悪に近いアクセスを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 3.349 ms (1.00x) | 20.75 ms (1.00x) | 24.19 ms (1.00x) |
| `simple_bit` | OK | 5.578 ms (1.67x) | 22.15 ms (1.07x) | 28.27 ms (1.17x) |
| `library3372_fenwick_tree` | OK | 6.301 ms (1.88x) | 26.25 ms (1.27x) | 32.34 ms (1.34x) |
| `library3372_range_add_range_sum` | OK | 6.616 ms (1.98x) | 24.95 ms (1.20x) | 33.25 ms (1.37x) |
| `library3372_lazy_segment_tree` | OK | 10.32 ms (3.08x) | 152.0 ms (7.33x) | 164.0 ms (6.78x) |
| `naive` | SKIP | - | - | - |

## adversarial_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ で、区間の端点が境界に偏る最悪に近いアクセスを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.847 ms (1.00x) | 17.89 ms (1.00x) | 20.86 ms (1.00x) |
| `simple_bit` | OK | 5.215 ms (1.83x) | 19.20 ms (1.07x) | 24.30 ms (1.16x) |
| `library3372_fenwick_tree` | OK | 5.648 ms (1.98x) | 20.68 ms (1.16x) | 26.86 ms (1.29x) |
| `library3372_range_add_range_sum` | OK | 5.789 ms (2.03x) | 24.29 ms (1.36x) | 30.08 ms (1.44x) |
| `library3372_lazy_segment_tree` | OK | 14.71 ms (5.17x) | 161.6 ms (9.03x) | 174.7 ms (8.37x) |
| `naive` | SKIP | - | - | - |

## random_huge

要素数 $N = 10000000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理する超巨大ケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 68.25 ms (1.00x) | 113.1 ms (1.00x) | 181.3 ms (1.00x) |
| `simple_bit` | OK | 101.3 ms (1.48x) | 104.2 ms (0.922x) | 205.0 ms (1.13x) |
| `library3372_fenwick_tree` | OK | 91.30 ms (1.34x) | 104.6 ms (0.925x) | 195.9 ms (1.08x) |
| `library3372_range_add_range_sum` | OK | 96.17 ms (1.41x) | 135.9 ms (1.20x) | 226.5 ms (1.25x) |
| `library3372_lazy_segment_tree` | OK | 159.8 ms (2.34x) | 411.7 ms (3.64x) | 571.5 ms (3.15x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
