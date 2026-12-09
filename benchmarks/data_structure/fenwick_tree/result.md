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
| `library3372` | OK | 7.01 us (1.00x) | 161.0 us (1.00x) | 168.2 us (1.00x) |
| `simple_bit` | OK | 11.65 us (1.66x) | 173.5 us (1.08x) | 185.3 us (1.10x) |
| `library3372_segment_tree` | OK | 12.57 us (1.79x) | 155.5 us (0.966x) | 168.1 us (0.999x) |
| `library3372_range_add_range_sum` | OK | 13.23 us (1.89x) | 195.7 us (1.22x) | 209.5 us (1.25x) |
| `naive` | OK | 6.67 us (0.952x) | 458.7 us (2.85x) | 465.5 us (2.77x) |

## build_heavy_large

要素数 $N = 1000000$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.255 ms (1.00x) | 1.72 us (1.00x) | 4.256 ms (1.00x) |
| `simple_bit` | OK | 8.743 ms (2.06x) | 2.38 us (1.38x) | 8.746 ms (2.05x) |
| `library3372_segment_tree` | OK | 8.194 ms (1.93x) | 2.60 us (1.51x) | 8.197 ms (1.93x) |
| `library3372_range_add_range_sum` | OK | 8.884 ms (2.09x) | 2.85 us (1.66x) | 8.887 ms (2.09x) |
| `naive` | OK | 3.975 ms (0.934x) | 322.7 us (188x) | 4.306 ms (1.01x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.245 ms (1.00x) | 37.25 ms (1.00x) | 39.62 ms (1.00x) |
| `simple_bit` | OK | 4.396 ms (1.96x) | 39.18 ms (1.05x) | 43.51 ms (1.10x) |
| `library3372_segment_tree` | OK | 4.182 ms (1.86x) | 41.96 ms (1.13x) | 46.01 ms (1.16x) |
| `library3372_range_add_range_sum` | OK | 4.350 ms (1.94x) | 56.36 ms (1.51x) | 60.68 ms (1.53x) |
| `naive` | SKIP | - | - | - |

## binary_search_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、二分探索クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.258 ms (1.00x) | 71.24 ms (1.00x) | 73.43 ms (1.00x) |
| `simple_bit` | OK | 4.321 ms (1.91x) | 70.02 ms (0.983x) | 74.31 ms (1.01x) |
| `library3372_segment_tree` | OK | 4.308 ms (1.91x) | 58.40 ms (0.820x) | 62.71 ms (0.854x) |
| `library3372_range_add_range_sum` | OK | 5.036 ms (2.23x) | 108.3 ms (1.52x) | 112.7 ms (1.54x) |
| `naive` | SKIP | - | - | - |

## point_add_range_sum_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、一点加算と区間和取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.297 ms (1.00x) | 17.63 ms (1.00x) | 19.96 ms (1.00x) |
| `simple_bit` | OK | 4.215 ms (1.83x) | 18.04 ms (1.02x) | 22.21 ms (1.11x) |
| `library3372_segment_tree` | OK | 4.165 ms (1.81x) | 32.35 ms (1.84x) | 37.23 ms (1.86x) |
| `library3372_range_add_range_sum` | OK | 4.760 ms (2.07x) | 30.58 ms (1.73x) | 35.73 ms (1.79x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、短い区間への区間和クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.152 ms (1.00x) | 15.48 ms (1.00x) | 17.65 ms (1.00x) |
| `simple_bit` | OK | 4.223 ms (1.96x) | 19.72 ms (1.27x) | 23.97 ms (1.36x) |
| `library3372_segment_tree` | OK | 4.227 ms (1.96x) | 16.35 ms (1.06x) | 20.68 ms (1.17x) |
| `library3372_range_add_range_sum` | OK | 4.338 ms (2.02x) | 24.47 ms (1.58x) | 28.79 ms (1.63x) |
| `naive` | OK | 2.094 ms (0.973x) | 9.268 ms (0.599x) | 11.54 ms (0.653x) |

## random_524288

要素数 $N = 524288$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.470 ms (1.00x) | 37.08 ms (1.00x) | 39.38 ms (1.00x) |
| `simple_bit` | OK | 4.829 ms (1.96x) | 38.96 ms (1.05x) | 43.69 ms (1.11x) |
| `library3372_segment_tree` | OK | 4.155 ms (1.68x) | 41.53 ms (1.12x) | 45.86 ms (1.16x) |
| `library3372_range_add_range_sum` | OK | 4.816 ms (1.95x) | 58.35 ms (1.57x) | 63.02 ms (1.60x) |
| `naive` | SKIP | - | - | - |

## random_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.260 ms (1.00x) | 37.14 ms (1.00x) | 39.38 ms (1.00x) |
| `simple_bit` | OK | 4.973 ms (2.20x) | 40.43 ms (1.09x) | 45.54 ms (1.16x) |
| `library3372_segment_tree` | OK | 7.609 ms (3.37x) | 40.93 ms (1.10x) | 48.64 ms (1.24x) |
| `library3372_range_add_range_sum` | OK | 4.679 ms (2.07x) | 58.94 ms (1.59x) | 63.62 ms (1.62x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
