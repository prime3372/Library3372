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
| `library3372` | OK | 102.2 us (1.00x) | 17.03 us (1.00x) | 119.3 us (1.00x) |
| `standard_dst` | OK | 123.0 us (1.20x) | 15.67 us (0.920x) | 139.1 us (1.17x) |
| `library3372_segment_tree` | OK | 14.31 us (0.140x) | 155.0 us (9.10x) | 170.3 us (1.43x) |
| `naive` | OK | - | 10.04 ms (590x) | 10.04 ms (84.1x) |

## build_heavy_large

要素数 $N = 500000$、クエリ数 $Q = 10$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 55.74 ms (1.00x) | 1.74 us (1.00x) | 55.75 ms (1.00x) |
| `standard_dst` | OK | 65.77 ms (1.18x) | 0.90 us (0.518x) | 65.77 ms (1.18x) |
| `library3372_segment_tree` | OK | 4.382 ms (0.0786x) | 2.09 us (1.20x) | 4.384 ms (0.0786x) |
| `naive` | OK | - | 6.589 ms (3790x) | 6.589 ms (0.118x) |

## random_equal_large

要素数 $N = 500000$、クエリ数 $Q = 500000$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 56.34 ms (1.00x) | 14.84 ms (1.00x) | 70.99 ms (1.00x) |
| `standard_dst` | OK | 66.06 ms (1.17x) | 12.36 ms (0.833x) | 78.42 ms (1.10x) |
| `library3372_segment_tree` | OK | 4.575 ms (0.0812x) | 35.59 ms (2.40x) | 39.97 ms (0.563x) |
| `naive` | SKIP | - | - | - |

## random_balanced_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 57.05 ms (1.00x) | 27.84 ms (1.00x) | 85.60 ms (1.00x) |
| `standard_dst` | OK | 69.51 ms (1.22x) | 26.66 ms (0.958x) | 98.47 ms (1.15x) |
| `library3372_segment_tree` | OK | 4.751 ms (0.0833x) | 78.09 ms (2.81x) | 83.20 ms (0.972x) |
| `naive` | SKIP | - | - | - |

## query_heavy_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 57.17 ms (1.00x) | 53.82 ms (1.00x) | 109.7 ms (1.00x) |
| `standard_dst` | OK | 65.81 ms (1.15x) | 52.58 ms (0.977x) | 118.9 ms (1.08x) |
| `library3372_segment_tree` | OK | 4.674 ms (0.0817x) | 177.7 ms (3.30x) | 182.0 ms (1.66x) |
| `naive` | SKIP | - | - | - |

## all_levels_medium

要素数 $N = 65536$、クエリ数 $Q = 500000$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.094 ms (1.00x) | 4.383 ms (1.00x) | 10.60 ms (1.00x) |
| `standard_dst` | OK | 7.721 ms (1.27x) | 4.258 ms (0.972x) | 12.38 ms (1.17x) |
| `library3372_segment_tree` | OK | 591.4 us (0.0971x) | 15.29 ms (3.49x) | 15.87 ms (1.50x) |
| `naive` | SKIP | - | - | - |

## all_levels_524288

要素数 $N = 524288$、クエリ数 $Q = 2000000$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 59.80 ms (1.00x) | 88.50 ms (1.00x) | 150.3 ms (1.00x) |
| `standard_dst` | OK | 73.35 ms (1.23x) | 85.71 ms (0.969x) | 157.7 ms (1.05x) |
| `library3372_segment_tree` | OK | 4.514 ms (0.0755x) | 103.7 ms (1.17x) | 109.3 ms (0.727x) |
| `naive` | SKIP | - | - | - |

## all_levels_524289

要素数 $N = 524289$、クエリ数 $Q = 2000000$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 64.92 ms (1.00x) | 88.80 ms (1.00x) | 152.8 ms (1.00x) |
| `standard_dst` | OK | 75.09 ms (1.16x) | 88.06 ms (0.992x) | 160.8 ms (1.05x) |
| `library3372_segment_tree` | OK | 7.871 ms (0.121x) | 87.15 ms (0.981x) | 95.02 ms (0.622x) |
| `naive` | SKIP | - | - | - |

## short_range_medium

要素数 $N = 65536$、クエリ数 $Q = 500000$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.927 ms (1.00x) | 2.788 ms (1.00x) | 8.725 ms (1.00x) |
| `standard_dst` | OK | 7.239 ms (1.22x) | 2.759 ms (0.990x) | 10.07 ms (1.15x) |
| `library3372_segment_tree` | OK | 569.1 us (0.0960x) | 6.305 ms (2.26x) | 6.898 ms (0.791x) |
| `naive` | OK | - | 10.60 ms (3.80x) | 10.60 ms (1.22x) |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 55.41 ms (1.00x) | 55.13 ms (1.00x) | 111.6 ms (1.00x) |
| `standard_dst` | OK | 65.99 ms (1.19x) | 57.83 ms (1.05x) | 123.8 ms (1.11x) |
| `library3372_segment_tree` | OK | 4.475 ms (0.0808x) | 34.38 ms (0.624x) | 39.67 ms (0.356x) |
| `naive` | OK | - | 50.42 ms (0.915x) | 50.42 ms (0.452x) |

## point_and_empty_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ で、長さ $1$ および空区間のクエリのみからなるケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 55.15 ms (1.00x) | 7.065 ms (1.00x) | 62.57 ms (1.00x) |
| `standard_dst` | OK | 68.26 ms (1.24x) | 7.954 ms (1.13x) | 76.07 ms (1.22x) |
| `library3372_segment_tree` | OK | 4.589 ms (0.0832x) | 8.703 ms (1.23x) | 13.21 ms (0.211x) |
| `naive` | OK | - | 10.52 ms (1.49x) | 10.52 ms (0.168x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
