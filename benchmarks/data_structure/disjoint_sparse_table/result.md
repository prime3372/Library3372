# disjoint_sparse_table

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::DisjointSparseTable` による実装です。 |
| `standard_dst` | 一般的な Disjoint Sparse Table の実装です。 |
| `library3372_segment_tree` | `library3372::SegmentTree` による実装です。 |
| `naive` | クエリごとに区間を走査する $O(N)$ 時間の素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `build` | データ構造の構築時間です。 |
| `queries` | 全クエリの処理時間です。 |
| `total` | 構築とクエリ処理を含めた全体の実行時間です。 |

## random_small

要素数 $N = 2000$、クエリ数 $Q = 5000$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 103.1 us (1.00x) | 17.05 us (1.00x) | 120.3 us (1.00x) |
| `standard_dst` | OK | 105.5 us (1.02x) | 16.15 us (0.947x) | 121.8 us (1.01x) |
| `library3372_segment_tree` | OK | 14.38 us (0.139x) | 155.9 us (9.14x) | 170.8 us (1.42x) |
| `naive` | OK | - | 10.01 ms (587x) | 10.01 ms (83.2x) |

## build_heavy_large

要素数 $N = 500000$、クエリ数 $Q = 10$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 54.42 ms (1.00x) | 1.42 us (1.00x) | 54.43 ms (1.00x) |
| `standard_dst` | OK | 57.74 ms (1.06x) | 1.11 us (0.784x) | 57.74 ms (1.06x) |
| `library3372_segment_tree` | OK | 4.336 ms (0.0797x) | 2.56 us (1.80x) | 4.339 ms (0.0797x) |
| `naive` | OK | - | 6.444 ms (4538x) | 6.444 ms (0.118x) |

## random_equal_large

要素数 $N = 500000$、クエリ数 $Q = 500000$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 55.05 ms (1.00x) | 13.61 ms (1.00x) | 69.23 ms (1.00x) |
| `standard_dst` | OK | 58.59 ms (1.06x) | 10.31 ms (0.758x) | 68.91 ms (0.995x) |
| `library3372_segment_tree` | OK | 4.575 ms (0.0831x) | 39.65 ms (2.91x) | 44.23 ms (0.639x) |
| `naive` | SKIP | - | - | - |

## random_balanced_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 53.73 ms (1.00x) | 25.42 ms (1.00x) | 78.33 ms (1.00x) |
| `standard_dst` | OK | 55.76 ms (1.04x) | 22.31 ms (0.878x) | 78.14 ms (0.998x) |
| `library3372_segment_tree` | OK | 4.310 ms (0.0802x) | 77.20 ms (3.04x) | 81.49 ms (1.04x) |
| `naive` | SKIP | - | - | - |

## query_heavy_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 53.41 ms (1.00x) | 46.03 ms (1.00x) | 100.0 ms (1.00x) |
| `standard_dst` | OK | 56.80 ms (1.06x) | 45.24 ms (0.983x) | 102.1 ms (1.02x) |
| `library3372_segment_tree` | OK | 4.435 ms (0.0830x) | 145.4 ms (3.16x) | 149.9 ms (1.50x) |
| `naive` | SKIP | - | - | - |

## all_levels_medium

要素数 $N = 65536$、クエリ数 $Q = 500000$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.799 ms (1.00x) | 4.046 ms (1.00x) | 9.968 ms (1.00x) |
| `standard_dst` | OK | 5.965 ms (1.03x) | 5.324 ms (1.32x) | 11.48 ms (1.15x) |
| `library3372_segment_tree` | OK | 555.6 us (0.0958x) | 14.88 ms (3.68x) | 15.45 ms (1.55x) |
| `naive` | SKIP | - | - | - |

## all_levels_524288

要素数 $N = 524288$、クエリ数 $Q = 2000000$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 55.69 ms (1.00x) | 82.32 ms (1.00x) | 138.0 ms (1.00x) |
| `standard_dst` | OK | 58.47 ms (1.05x) | 75.51 ms (0.917x) | 133.9 ms (0.970x) |
| `library3372_segment_tree` | OK | 4.297 ms (0.0772x) | 82.46 ms (1.00x) | 86.76 ms (0.629x) |
| `naive` | SKIP | - | - | - |

## all_levels_524289

要素数 $N = 524289$、クエリ数 $Q = 2000000$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 56.68 ms (1.00x) | 83.50 ms (1.00x) | 140.1 ms (1.00x) |
| `standard_dst` | OK | 58.67 ms (1.04x) | 76.55 ms (0.917x) | 136.1 ms (0.972x) |
| `library3372_segment_tree` | OK | 6.968 ms (0.123x) | 82.32 ms (0.986x) | 89.29 ms (0.637x) |
| `naive` | SKIP | - | - | - |

## short_range_medium

要素数 $N = 65536$、クエリ数 $Q = 500000$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.758 ms (1.00x) | 2.706 ms (1.00x) | 8.517 ms (1.00x) |
| `standard_dst` | OK | 5.981 ms (1.04x) | 3.138 ms (1.16x) | 9.159 ms (1.08x) |
| `library3372_segment_tree` | OK | 557.6 us (0.0968x) | 6.139 ms (2.27x) | 6.717 ms (0.789x) |
| `naive` | OK | - | 10.41 ms (3.85x) | 10.41 ms (1.22x) |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 51.32 ms (1.00x) | 50.23 ms (1.00x) | 102.0 ms (1.00x) |
| `standard_dst` | OK | 53.50 ms (1.04x) | 46.70 ms (0.930x) | 100.2 ms (0.982x) |
| `library3372_segment_tree` | OK | 4.211 ms (0.0820x) | 30.01 ms (0.597x) | 35.67 ms (0.350x) |
| `naive` | OK | - | 49.69 ms (0.989x) | 49.69 ms (0.487x) |

## point_and_empty_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ で、長さ $1$ および空区間のクエリのみからなるケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 55.99 ms (1.00x) | 7.412 ms (1.00x) | 62.78 ms (1.00x) |
| `standard_dst` | OK | 53.11 ms (0.948x) | 10.45 ms (1.41x) | 63.56 ms (1.01x) |
| `library3372_segment_tree` | OK | 4.255 ms (0.0760x) | 8.579 ms (1.16x) | 12.83 ms (0.204x) |
| `naive` | OK | - | 10.93 ms (1.47x) | 10.93 ms (0.174x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
