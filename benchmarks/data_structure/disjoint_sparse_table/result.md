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
| `library3372` | OK | 99.88 us (1.00x) | 16.11 us (1.00x) | 116.2 us (1.00x) |
| `standard_dst` | OK | 101.8 us (1.02x) | 15.14 us (0.940x) | 117.3 us (1.01x) |
| `library3372_segment_tree` | OK | 13.93 us (0.139x) | 146.8 us (9.11x) | 160.6 us (1.38x) |
| `naive` | OK | - | 9.614 ms (597x) | 9.614 ms (82.7x) |

## build_heavy_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 10$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 79.50 ms (1.00x) | 1.79 us (1.00x) | 79.50 ms (1.00x) |
| `standard_dst` | OK | 83.72 ms (1.05x) | 1.13 us (0.632x) | 83.72 ms (1.05x) |
| `library3372_segment_tree` | OK | 9.456 ms (0.119x) | 4.57 us (2.56x) | 9.460 ms (0.119x) |
| `naive` | OK | - | 6.691 ms (3744x) | 6.691 ms (0.0842x) |

## random_equal_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 54.95 ms (1.00x) | 13.96 ms (1.00x) | 68.69 ms (1.00x) |
| `standard_dst` | OK | 56.75 ms (1.03x) | 10.47 ms (0.750x) | 67.22 ms (0.979x) |
| `library3372_segment_tree` | OK | 4.430 ms (0.0806x) | 40.08 ms (2.87x) | 44.51 ms (0.648x) |
| `naive` | SKIP | - | - | - |

## random_balanced_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 10^6$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 50.52 ms (1.00x) | 32.00 ms (1.00x) | 82.13 ms (1.00x) |
| `standard_dst` | OK | 56.70 ms (1.12x) | 22.57 ms (0.705x) | 79.64 ms (0.970x) |
| `library3372_segment_tree` | OK | 4.262 ms (0.0844x) | 79.05 ms (2.47x) | 83.55 ms (1.02x) |
| `naive` | SKIP | - | - | - |

## query_heavy_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 58.54 ms (1.00x) | 54.03 ms (1.00x) | 114.9 ms (1.00x) |
| `standard_dst` | OK | 60.21 ms (1.03x) | 45.08 ms (0.834x) | 105.3 ms (0.916x) |
| `library3372_segment_tree` | OK | 4.379 ms (0.0748x) | 151.4 ms (2.80x) | 156.4 ms (1.36x) |
| `naive` | SKIP | - | - | - |

## all_levels_medium

要素数 $N = 65536$、クエリ数 $Q = 5 \times 10^5$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 8.619 ms (1.00x) | 5.571 ms (1.00x) | 13.73 ms (1.00x) |
| `standard_dst` | OK | 6.856 ms (0.795x) | 7.434 ms (1.33x) | 14.71 ms (1.07x) |
| `library3372_segment_tree` | OK | 705.7 us (0.0819x) | 15.34 ms (2.75x) | 16.04 ms (1.17x) |
| `naive` | SKIP | - | - | - |

## all_levels_524288

要素数 $N = 524288$、クエリ数 $Q = 2 \times 10^6$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 54.86 ms (1.00x) | 97.14 ms (1.00x) | 150.9 ms (1.00x) |
| `standard_dst` | OK | 59.50 ms (1.08x) | 77.71 ms (0.800x) | 137.2 ms (0.909x) |
| `library3372_segment_tree` | OK | 4.503 ms (0.0821x) | 84.83 ms (0.873x) | 89.18 ms (0.591x) |
| `naive` | SKIP | - | - | - |

## all_levels_524289

要素数 $N = 524289$、クエリ数 $Q = 2 \times 10^6$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 59.67 ms (1.00x) | 84.55 ms (1.00x) | 145.4 ms (1.00x) |
| `standard_dst` | OK | 61.16 ms (1.03x) | 81.88 ms (0.968x) | 144.1 ms (0.991x) |
| `library3372_segment_tree` | OK | 10.15 ms (0.170x) | 81.14 ms (0.960x) | 92.65 ms (0.637x) |
| `naive` | SKIP | - | - | - |

## short_range_medium

要素数 $N = 65536$、クエリ数 $Q = 5 \times 10^5$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.317 ms (1.00x) | 2.803 ms (1.00x) | 9.237 ms (1.00x) |
| `standard_dst` | OK | 6.578 ms (1.04x) | 3.792 ms (1.35x) | 10.86 ms (1.18x) |
| `library3372_segment_tree` | OK | 660.5 us (0.105x) | 6.416 ms (2.29x) | 7.001 ms (0.758x) |
| `naive` | OK | - | 10.61 ms (3.78x) | 10.61 ms (1.15x) |

## short_range_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 54.19 ms (1.00x) | 55.32 ms (1.00x) | 109.5 ms (1.00x) |
| `standard_dst` | OK | 56.01 ms (1.03x) | 49.15 ms (0.888x) | 105.1 ms (0.960x) |
| `library3372_segment_tree` | OK | 4.259 ms (0.0786x) | 31.38 ms (0.567x) | 35.61 ms (0.325x) |
| `naive` | OK | - | 52.09 ms (0.942x) | 52.09 ms (0.476x) |

## point_and_empty_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ で、長さ $1$ および空区間のクエリのみからなるケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 54.96 ms (1.00x) | 7.204 ms (1.00x) | 63.24 ms (1.00x) |
| `standard_dst` | OK | 56.12 ms (1.02x) | 7.922 ms (1.10x) | 64.41 ms (1.02x) |
| `library3372_segment_tree` | OK | 4.256 ms (0.0774x) | 9.538 ms (1.32x) | 13.79 ms (0.218x) |
| `naive` | OK | - | 10.86 ms (1.51x) | 10.86 ms (0.172x) |

## random_huge

要素数 $N = 10^7$、クエリ数 $Q = 10^6$ のランダムなクエリを処理する超巨大ケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 1792 ms (1.00x) | 60.74 ms (1.00x) | 1853 ms (1.00x) |
| `standard_dst` | OK | 1871 ms (1.04x) | 92.62 ms (1.52x) | 1946 ms (1.05x) |
| `library3372_segment_tree` | OK | 112.2 ms (0.0626x) | 270.5 ms (4.45x) | 385.1 ms (0.208x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
