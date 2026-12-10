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
| `library3372` | OK | 109.7 us (1.00x) | 17.22 us (1.00x) | 127.6 us (1.00x) |
| `standard_dst` | OK | 110.7 us (1.01x) | 16.18 us (0.939x) | 127.1 us (0.997x) |
| `library3372_segment_tree` | OK | 15.13 us (0.138x) | 157.6 us (9.15x) | 173.4 us (1.36x) |
| `naive` | OK | - | 10.09 ms (586x) | 10.09 ms (79.1x) |

## build_heavy_large

要素数 $N = 500000$、クエリ数 $Q = 10$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 56.54 ms (1.00x) | 1.73 us (1.00x) | 56.54 ms (1.00x) |
| `standard_dst` | OK | 58.08 ms (1.03x) | 1.12 us (0.648x) | 58.08 ms (1.03x) |
| `library3372_segment_tree` | OK | 4.430 ms (0.0784x) | 2.37 us (1.37x) | 4.433 ms (0.0784x) |
| `naive` | OK | - | 6.427 ms (3720x) | 6.427 ms (0.114x) |

## random_equal_large

要素数 $N = 500000$、クエリ数 $Q = 500000$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 55.83 ms (1.00x) | 14.14 ms (1.00x) | 69.21 ms (1.00x) |
| `standard_dst` | OK | 56.88 ms (1.02x) | 12.01 ms (0.849x) | 68.89 ms (0.995x) |
| `library3372_segment_tree` | OK | 4.559 ms (0.0817x) | 40.25 ms (2.85x) | 45.19 ms (0.653x) |
| `naive` | SKIP | - | - | - |

## random_balanced_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 56.30 ms (1.00x) | 26.20 ms (1.00x) | 82.50 ms (1.00x) |
| `standard_dst` | OK | 58.22 ms (1.03x) | 22.72 ms (0.867x) | 81.98 ms (0.994x) |
| `library3372_segment_tree` | OK | 4.658 ms (0.0827x) | 81.49 ms (3.11x) | 87.59 ms (1.06x) |
| `naive` | SKIP | - | - | - |

## query_heavy_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 57.20 ms (1.00x) | 50.21 ms (1.00x) | 106.9 ms (1.00x) |
| `standard_dst` | OK | 58.62 ms (1.02x) | 47.26 ms (0.941x) | 106.9 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.606 ms (0.0805x) | 166.1 ms (3.31x) | 170.6 ms (1.60x) |
| `naive` | SKIP | - | - | - |

## all_levels_medium

要素数 $N = 65536$、クエリ数 $Q = 500000$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.917 ms (1.00x) | 3.984 ms (1.00x) | 10.02 ms (1.00x) |
| `standard_dst` | OK | 6.565 ms (1.11x) | 5.900 ms (1.48x) | 13.06 ms (1.30x) |
| `library3372_segment_tree` | OK | 589.4 us (0.0996x) | 15.44 ms (3.87x) | 16.11 ms (1.61x) |
| `naive` | SKIP | - | - | - |

## all_levels_524288

要素数 $N = 524288$、クエリ数 $Q = 2000000$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 56.23 ms (1.00x) | 94.05 ms (1.00x) | 149.2 ms (1.00x) |
| `standard_dst` | OK | 60.01 ms (1.07x) | 80.85 ms (0.860x) | 140.9 ms (0.944x) |
| `library3372_segment_tree` | OK | 4.686 ms (0.0833x) | 92.29 ms (0.981x) | 96.95 ms (0.650x) |
| `naive` | SKIP | - | - | - |

## all_levels_524289

要素数 $N = 524289$、クエリ数 $Q = 2000000$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 60.11 ms (1.00x) | 88.77 ms (1.00x) | 148.0 ms (1.00x) |
| `standard_dst` | OK | 63.13 ms (1.05x) | 82.81 ms (0.933x) | 144.9 ms (0.979x) |
| `library3372_segment_tree` | OK | 7.604 ms (0.127x) | 90.69 ms (1.02x) | 98.21 ms (0.664x) |
| `naive` | SKIP | - | - | - |

## short_range_medium

要素数 $N = 65536$、クエリ数 $Q = 500000$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.815 ms (1.00x) | 2.717 ms (1.00x) | 8.849 ms (1.00x) |
| `standard_dst` | OK | 6.034 ms (1.04x) | 3.176 ms (1.17x) | 9.494 ms (1.07x) |
| `library3372_segment_tree` | OK | 577.3 us (0.0993x) | 6.623 ms (2.44x) | 7.190 ms (0.812x) |
| `naive` | OK | - | 10.60 ms (3.90x) | 10.60 ms (1.20x) |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 54.35 ms (1.00x) | 61.59 ms (1.00x) | 115.9 ms (1.00x) |
| `standard_dst` | OK | 58.52 ms (1.08x) | 52.33 ms (0.850x) | 110.2 ms (0.951x) |
| `library3372_segment_tree` | OK | 4.614 ms (0.0849x) | 32.40 ms (0.526x) | 37.06 ms (0.320x) |
| `naive` | OK | - | 50.34 ms (0.817x) | 50.34 ms (0.434x) |

## point_and_empty_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ で、長さ $1$ および空区間のクエリのみからなるケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 54.69 ms (1.00x) | 7.377 ms (1.00x) | 62.15 ms (1.00x) |
| `standard_dst` | OK | 60.26 ms (1.10x) | 8.063 ms (1.09x) | 68.65 ms (1.10x) |
| `library3372_segment_tree` | OK | 4.589 ms (0.0839x) | 8.240 ms (1.12x) | 13.61 ms (0.219x) |
| `naive` | OK | - | 10.85 ms (1.47x) | 10.85 ms (0.175x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
