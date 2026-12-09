# disjoint_sparse_table_heavy_op

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::DisjointSparseTable` による実装です。 |
| `library3372_segment_tree` | `library3372::SegmentTree` による実装です。 |
| `naive` | クエリごとに区間を走査する $O(NK)$ 時間の素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `build` | データ構造の構築時間です。 |
| `queries` | 全クエリの処理時間です。 |
| `total` | 構築とクエリ処理を含めた全体の実行時間です。 |

## k4_random_equal

要素数 $N = 100000$、クエリ数 $Q = 100000$、演算サイズ $K = 4$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 47.65 ms (1.00x) | 6.412 ms (1.00x) | 54.45 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.032 ms (0.0846x) | 31.72 ms (4.95x) | 35.83 ms (0.658x) |
| `naive` | SKIP | - | - | - |

## k4_random_balanced

要素数 $N = 100000$、クエリ数 $Q = 200000$、演算サイズ $K = 4$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 46.24 ms (1.00x) | 13.16 ms (1.00x) | 59.55 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.092 ms (0.0885x) | 51.91 ms (3.95x) | 56.16 ms (0.943x) |
| `naive` | SKIP | - | - | - |

## k4_query_heavy

要素数 $N = 100000$、クエリ数 $Q = 300000$、演算サイズ $K = 4$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 45.31 ms (1.00x) | 16.99 ms (1.00x) | 62.45 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.129 ms (0.0911x) | 75.37 ms (4.44x) | 80.33 ms (1.29x) |
| `naive` | SKIP | - | - | - |

## k4_all_levels

要素数 $N = 131072$、クエリ数 $Q = 500000$、演算サイズ $K = 4$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 59.08 ms (1.00x) | 74.20 ms (1.00x) | 134.8 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.729 ms (0.0800x) | 74.08 ms (0.998x) | 78.87 ms (0.585x) |
| `naive` | SKIP | - | - | - |

## k4_short_range

要素数 $N = 100000$、クエリ数 $Q = 500000$、演算サイズ $K = 4$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 46.51 ms (1.00x) | 31.54 ms (1.00x) | 79.37 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.277 ms (0.0920x) | 27.54 ms (0.873x) | 31.76 ms (0.400x) |
| `naive` | OK | - | 79.83 ms (2.53x) | 79.83 ms (1.01x) |

## k16_random_equal

要素数 $N = 100000$、クエリ数 $Q = 100000$、演算サイズ $K = 16$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 131.3 ms (1.00x) | 21.42 ms (1.00x) | 151.2 ms (1.00x) |
| `library3372_segment_tree` | OK | 16.69 ms (0.127x) | 68.42 ms (3.19x) | 85.38 ms (0.565x) |
| `naive` | SKIP | - | - | - |

## k16_random_balanced

要素数 $N = 100000$、クエリ数 $Q = 200000$、演算サイズ $K = 16$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 127.7 ms (1.00x) | 40.19 ms (1.00x) | 173.9 ms (1.00x) |
| `library3372_segment_tree` | OK | 18.16 ms (0.142x) | 141.1 ms (3.51x) | 159.1 ms (0.915x) |
| `naive` | SKIP | - | - | - |

## k16_query_heavy

要素数 $N = 100000$、クエリ数 $Q = 300000$、演算サイズ $K = 16$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 129.5 ms (1.00x) | 58.81 ms (1.00x) | 191.3 ms (1.00x) |
| `library3372_segment_tree` | OK | 16.15 ms (0.125x) | 196.8 ms (3.35x) | 214.7 ms (1.12x) |
| `naive` | SKIP | - | - | - |

## k16_all_levels

要素数 $N = 65536$、クエリ数 $Q = 300000$、演算サイズ $K = 16$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 81.75 ms (1.00x) | 65.24 ms (1.00x) | 147.3 ms (1.00x) |
| `library3372_segment_tree` | OK | 8.794 ms (0.108x) | 100.7 ms (1.54x) | 109.5 ms (0.744x) |
| `naive` | SKIP | - | - | - |

## k16_short_range

要素数 $N = 65536$、クエリ数 $Q = 300000$、演算サイズ $K = 16$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 84.84 ms (1.00x) | 60.23 ms (1.00x) | 143.4 ms (1.00x) |
| `library3372_segment_tree` | OK | 9.499 ms (0.112x) | 49.63 ms (0.824x) | 59.13 ms (0.412x) |
| `naive` | OK | - | 76.57 ms (1.27x) | 76.57 ms (0.534x) |

## k64_random_balanced

要素数 $N = 32768$、クエリ数 $Q = 65536$、演算サイズ $K = 64$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 154.8 ms (1.00x) | 28.20 ms (1.00x) | 183.0 ms (1.00x) |
| `library3372_segment_tree` | OK | 19.44 ms (0.126x) | 99.91 ms (3.54x) | 118.1 ms (0.645x) |
| `naive` | SKIP | - | - | - |

## k64_query_heavy

要素数 $N = 32768$、クエリ数 $Q = 131072$、演算サイズ $K = 64$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 153.1 ms (1.00x) | 52.18 ms (1.00x) | 208.4 ms (1.00x) |
| `library3372_segment_tree` | OK | 18.19 ms (0.119x) | 204.5 ms (3.92x) | 224.4 ms (1.08x) |
| `naive` | SKIP | - | - | - |

## k64_all_levels

要素数 $N = 32768$、クエリ数 $Q = 200000$、演算サイズ $K = 64$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 158.0 ms (1.00x) | 98.56 ms (1.00x) | 256.5 ms (1.00x) |
| `library3372_segment_tree` | OK | 18.37 ms (0.116x) | 213.0 ms (2.16x) | 231.6 ms (0.903x) |
| `naive` | SKIP | - | - | - |

## k64_short_range

要素数 $N = 32768$、クエリ数 $Q = 200000$、演算サイズ $K = 64$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 151.7 ms (1.00x) | 87.96 ms (1.00x) | 239.2 ms (1.00x) |
| `library3372_segment_tree` | OK | 18.32 ms (0.121x) | 113.7 ms (1.29x) | 132.0 ms (0.552x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
