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
| `library3372` | OK | 206.0 us (1.00x) | 35.30 us (1.00x) | 241.6 us (1.00x) |
| `standard_dst` | OK | 243.2 us (1.18x) | 32.59 us (0.923x) | 275.2 us (1.14x) |
| `library3372_segment_tree` | OK | 27.29 us (0.132x) | 320.4 us (9.08x) | 348.6 us (1.44x) |
| `naive` | OK | - | 20.90 ms (592x) | 20.90 ms (86.5x) |

## build_heavy_large

要素数 $N = 500000$、クエリ数 $Q = 10$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 88.65 ms (1.00x) | 2.56 us (1.00x) | 88.65 ms (1.00x) |
| `standard_dst` | OK | 108.9 ms (1.23x) | 1.86 us (0.727x) | 108.9 ms (1.23x) |
| `library3372_segment_tree` | OK | 7.372 ms (0.0832x) | 3.52 us (1.37x) | 7.375 ms (0.0832x) |
| `naive` | OK | - | 11.02 ms (4310x) | 11.02 ms (0.124x) |

## query_heavy_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 94.02 ms (1.00x) | 88.58 ms (1.00x) | 188.4 ms (1.00x) |
| `standard_dst` | OK | 110.1 ms (1.17x) | 102.9 ms (1.16x) | 209.8 ms (1.11x) |
| `library3372_segment_tree` | OK | 8.727 ms (0.0928x) | 268.9 ms (3.04x) | 277.6 ms (1.47x) |
| `naive` | SKIP | - | - | - |

## all_levels_524288

要素数 $N = 524288$、クエリ数 $Q = 2000000$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 100.2 ms (1.00x) | 246.2 ms (1.00x) | 347.9 ms (1.00x) |
| `standard_dst` | OK | 129.8 ms (1.29x) | 227.6 ms (0.924x) | 359.5 ms (1.03x) |
| `library3372_segment_tree` | OK | 8.963 ms (0.0894x) | 157.2 ms (0.638x) | 166.1 ms (0.478x) |
| `naive` | SKIP | - | - | - |

## all_levels_524289

要素数 $N = 524289$、クエリ数 $Q = 2000000$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 104.7 ms (1.00x) | 245.5 ms (1.00x) | 344.3 ms (1.00x) |
| `standard_dst` | OK | 120.1 ms (1.15x) | 215.1 ms (0.876x) | 335.2 ms (0.974x) |
| `library3372_segment_tree` | OK | 11.99 ms (0.114x) | 143.7 ms (0.585x) | 155.5 ms (0.452x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 105.7 ms (1.00x) | 144.4 ms (1.00x) | 250.0 ms (1.00x) |
| `standard_dst` | OK | 108.1 ms (1.02x) | 107.9 ms (0.747x) | 214.3 ms (0.857x) |
| `library3372_segment_tree` | OK | 7.982 ms (0.0755x) | 60.71 ms (0.421x) | 68.30 ms (0.273x) |
| `naive` | OK | - | 83.85 ms (0.581x) | 83.85 ms (0.335x) |

## point_and_empty_large

要素数 $N = 500000$、クエリ数 $Q = 2000000$ で、長さ $1$ および空区間のクエリのみからなるケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 90.26 ms (1.00x) | 15.28 ms (1.00x) | 122.5 ms (1.00x) |
| `standard_dst` | OK | 108.4 ms (1.20x) | 15.88 ms (1.04x) | 121.9 ms (0.995x) |
| `library3372_segment_tree` | OK | 7.379 ms (0.0817x) | 15.57 ms (1.02x) | 23.47 ms (0.192x) |
| `naive` | OK | - | 22.08 ms (1.44x) | 22.08 ms (0.180x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
