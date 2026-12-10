# fenwick_tree

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::FenwickTree` による実装です。 |
| `simple_bit` | 一般的な Fenwick Tree と二分探索の実装です。 |
| `library3372_segment_tree` | `library3372::SegmentTree` による実装です。 |
| `library3372_range_add_range_sum` | `library3372::RangeAddRangeSum` による実装です。 |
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
| `library3372` | OK | 8.59 us (1.00x) | 175.2 us (1.00x) | 184.0 us (1.00x) |
| `simple_bit` | OK | 9.36 us (1.09x) | 190.1 us (1.08x) | 199.9 us (1.09x) |
| `library3372_segment_tree` | OK | 15.33 us (1.78x) | 166.1 us (0.948x) | 181.2 us (0.985x) |
| `library3372_range_add_range_sum` | OK | 15.93 us (1.85x) | 213.5 us (1.22x) | 229.3 us (1.25x) |
| `naive` | OK | 8.22 us (0.957x) | 500.2 us (2.85x) | 507.2 us (2.76x) |

## build_heavy_large

要素数 $N = 1000000$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.533 ms (1.00x) | 2.03 us (1.00x) | 4.535 ms (1.00x) |
| `simple_bit` | OK | 5.313 ms (1.17x) | 1.75 us (0.865x) | 5.315 ms (1.17x) |
| `library3372_segment_tree` | OK | 8.660 ms (1.91x) | 2.73 us (1.35x) | 8.663 ms (1.91x) |
| `library3372_range_add_range_sum` | OK | 9.405 ms (2.07x) | 3.23 us (1.60x) | 9.408 ms (2.07x) |
| `naive` | OK | 4.183 ms (0.923x) | 349.5 us (172x) | 4.577 ms (1.01x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.316 ms (1.00x) | 38.30 ms (1.00x) | 40.57 ms (1.00x) |
| `simple_bit` | OK | 2.690 ms (1.16x) | 42.64 ms (1.11x) | 45.24 ms (1.12x) |
| `library3372_segment_tree` | OK | 4.269 ms (1.84x) | 44.24 ms (1.15x) | 48.44 ms (1.19x) |
| `library3372_range_add_range_sum` | OK | 4.631 ms (2.00x) | 60.83 ms (1.59x) | 65.46 ms (1.61x) |
| `naive` | SKIP | - | - | - |

## binary_search_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、二分探索クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.323 ms (1.00x) | 71.74 ms (1.00x) | 74.08 ms (1.00x) |
| `simple_bit` | OK | 2.780 ms (1.20x) | 71.54 ms (0.997x) | 74.32 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.581 ms (1.97x) | 56.46 ms (0.787x) | 60.92 ms (0.822x) |
| `library3372_range_add_range_sum` | OK | 4.813 ms (2.07x) | 114.6 ms (1.60x) | 119.0 ms (1.61x) |
| `naive` | SKIP | - | - | - |

## point_add_range_sum_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、一点加算と区間和取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.182 ms (1.00x) | 18.15 ms (1.00x) | 20.42 ms (1.00x) |
| `simple_bit` | OK | 2.642 ms (1.21x) | 18.63 ms (1.03x) | 21.69 ms (1.06x) |
| `library3372_segment_tree` | OK | 4.316 ms (1.98x) | 34.42 ms (1.90x) | 38.92 ms (1.91x) |
| `library3372_range_add_range_sum` | OK | 4.639 ms (2.13x) | 30.53 ms (1.68x) | 35.12 ms (1.72x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、短い区間への区間和クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.244 ms (1.00x) | 15.95 ms (1.00x) | 18.18 ms (1.00x) |
| `simple_bit` | OK | 2.681 ms (1.19x) | 20.88 ms (1.31x) | 23.57 ms (1.30x) |
| `library3372_segment_tree` | OK | 4.275 ms (1.91x) | 16.26 ms (1.02x) | 20.59 ms (1.13x) |
| `library3372_range_add_range_sum` | OK | 4.495 ms (2.00x) | 25.61 ms (1.61x) | 30.39 ms (1.67x) |
| `naive` | OK | 2.143 ms (0.955x) | 9.521 ms (0.597x) | 11.71 ms (0.644x) |

## random_524288

要素数 $N = 524288$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.331 ms (1.00x) | 38.27 ms (1.00x) | 40.79 ms (1.00x) |
| `simple_bit` | OK | 2.728 ms (1.17x) | 40.88 ms (1.07x) | 43.57 ms (1.07x) |
| `library3372_segment_tree` | OK | 4.406 ms (1.89x) | 40.65 ms (1.06x) | 44.73 ms (1.10x) |
| `library3372_range_add_range_sum` | OK | 4.731 ms (2.03x) | 59.90 ms (1.57x) | 64.97 ms (1.59x) |
| `naive` | SKIP | - | - | - |

## random_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.331 ms (1.00x) | 36.78 ms (1.00x) | 39.03 ms (1.00x) |
| `simple_bit` | OK | 2.908 ms (1.25x) | 38.73 ms (1.05x) | 43.57 ms (1.12x) |
| `library3372_segment_tree` | OK | 7.687 ms (3.30x) | 42.44 ms (1.15x) | 50.04 ms (1.28x) |
| `library3372_range_add_range_sum` | OK | 5.143 ms (2.21x) | 60.01 ms (1.63x) | 64.70 ms (1.66x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
