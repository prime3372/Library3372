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

要素数 $N = 10^5$、クエリ数 $Q = 10^5$、演算サイズ $K = 4$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 43.79 ms (1.00x) | 7.023 ms (1.00x) | 50.81 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.413 ms (0.101x) | 24.83 ms (3.54x) | 29.08 ms (0.572x) |
| `naive` | SKIP | - | - | - |

## k4_random_balanced

要素数 $N = 10^5$、クエリ数 $Q = 2 \times 10^5$、演算サイズ $K = 4$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 44.05 ms (1.00x) | 11.06 ms (1.00x) | 55.45 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.279 ms (0.0971x) | 46.13 ms (4.17x) | 50.42 ms (0.909x) |
| `naive` | SKIP | - | - | - |

## k4_query_heavy

要素数 $N = 10^5$、クエリ数 $Q = 3 \times 10^5$、演算サイズ $K = 4$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 46.14 ms (1.00x) | 16.87 ms (1.00x) | 62.40 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.318 ms (0.0936x) | 69.00 ms (4.09x) | 73.46 ms (1.18x) |
| `naive` | SKIP | - | - | - |

## k4_all_levels

要素数 $N = 2^{17}$、クエリ数 $Q = 5 \times 10^5$、演算サイズ $K = 4$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 59.78 ms (1.00x) | 74.78 ms (1.00x) | 133.7 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.654 ms (0.0779x) | 69.52 ms (0.930x) | 74.18 ms (0.555x) |
| `naive` | SKIP | - | - | - |

## k4_short_range

要素数 $N = 10^5$、クエリ数 $Q = 5 \times 10^5$、演算サイズ $K = 4$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 45.52 ms (1.00x) | 29.76 ms (1.00x) | 77.26 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.650 ms (0.102x) | 23.98 ms (0.806x) | 29.06 ms (0.376x) |
| `naive` | OK | - | 73.27 ms (2.46x) | 73.27 ms (0.948x) |

## k16_random_equal

要素数 $N = 10^5$、クエリ数 $Q = 10^5$、演算サイズ $K = 16$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 131.8 ms (1.00x) | 20.89 ms (1.00x) | 151.7 ms (1.00x) |
| `library3372_segment_tree` | OK | 15.81 ms (0.120x) | 58.65 ms (2.81x) | 74.46 ms (0.491x) |
| `naive` | SKIP | - | - | - |

## k16_random_balanced

要素数 $N = 10^5$、クエリ数 $Q = 2 \times 10^5$、演算サイズ $K = 16$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 130.8 ms (1.00x) | 38.78 ms (1.00x) | 172.9 ms (1.00x) |
| `library3372_segment_tree` | OK | 17.96 ms (0.137x) | 121.3 ms (3.13x) | 139.7 ms (0.808x) |
| `naive` | SKIP | - | - | - |

## k16_query_heavy

要素数 $N = 10^5$、クエリ数 $Q = 3 \times 10^5$、演算サイズ $K = 16$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 127.0 ms (1.00x) | 61.68 ms (1.00x) | 188.7 ms (1.00x) |
| `library3372_segment_tree` | OK | 15.86 ms (0.125x) | 188.0 ms (3.05x) | 203.9 ms (1.08x) |
| `naive` | SKIP | - | - | - |

## k16_all_levels

要素数 $N = 65536$、クエリ数 $Q = 3 \times 10^5$、演算サイズ $K = 16$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 81.22 ms (1.00x) | 67.76 ms (1.00x) | 149.0 ms (1.00x) |
| `library3372_segment_tree` | OK | 8.883 ms (0.109x) | 96.45 ms (1.42x) | 105.3 ms (0.707x) |
| `naive` | SKIP | - | - | - |

## k16_short_range

要素数 $N = 65536$、クエリ数 $Q = 3 \times 10^5$、演算サイズ $K = 16$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 81.75 ms (1.00x) | 57.46 ms (1.00x) | 139.7 ms (1.00x) |
| `library3372_segment_tree` | OK | 9.293 ms (0.114x) | 45.86 ms (0.798x) | 55.52 ms (0.397x) |
| `naive` | OK | - | 76.27 ms (1.33x) | 76.27 ms (0.546x) |

## k64_random_balanced

要素数 $N = 32768$、クエリ数 $Q = 65536$、演算サイズ $K = 64$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 147.5 ms (1.00x) | 28.76 ms (1.00x) | 176.2 ms (1.00x) |
| `library3372_segment_tree` | OK | 18.42 ms (0.125x) | 99.54 ms (3.46x) | 119.5 ms (0.678x) |
| `naive` | SKIP | - | - | - |

## k64_query_heavy

要素数 $N = 32768$、クエリ数 $Q = 2^{17}$、演算サイズ $K = 64$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 147.6 ms (1.00x) | 52.94 ms (1.00x) | 200.5 ms (1.00x) |
| `library3372_segment_tree` | OK | 18.13 ms (0.123x) | 207.8 ms (3.92x) | 226.9 ms (1.13x) |
| `naive` | SKIP | - | - | - |

## k64_all_levels

要素数 $N = 32768$、クエリ数 $Q = 2 \times 10^5$、演算サイズ $K = 64$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 149.2 ms (1.00x) | 95.45 ms (1.00x) | 243.4 ms (1.00x) |
| `library3372_segment_tree` | OK | 19.82 ms (0.133x) | 202.9 ms (2.13x) | 222.8 ms (0.915x) |
| `naive` | SKIP | - | - | - |

## k64_short_range

要素数 $N = 32768$、クエリ数 $Q = 2 \times 10^5$、演算サイズ $K = 64$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 151.8 ms (1.00x) | 82.28 ms (1.00x) | 235.4 ms (1.00x) |
| `library3372_segment_tree` | OK | 19.92 ms (0.131x) | 104.7 ms (1.27x) | 123.0 ms (0.523x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
