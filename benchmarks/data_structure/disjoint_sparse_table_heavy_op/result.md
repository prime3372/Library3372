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
| `library3372` | OK | 43.01 ms (1.00x) | 7.140 ms (1.00x) | 49.91 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.113 ms (0.0956x) | 23.69 ms (3.32x) | 27.82 ms (0.557x) |
| `naive` | SKIP | - | - | - |

## k4_random_balanced

要素数 $N = 100000$、クエリ数 $Q = 200000$、演算サイズ $K = 4$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 43.97 ms (1.00x) | 11.64 ms (1.00x) | 55.85 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.062 ms (0.0924x) | 47.97 ms (4.12x) | 52.04 ms (0.932x) |
| `naive` | SKIP | - | - | - |

## k4_all_levels

要素数 $N = 131072$、クエリ数 $Q = 500000$、演算サイズ $K = 4$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 62.16 ms (1.00x) | 70.31 ms (1.00x) | 133.8 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.448 ms (0.0716x) | 69.15 ms (0.983x) | 73.60 ms (0.550x) |
| `naive` | SKIP | - | - | - |

## k4_short_range

要素数 $N = 100000$、クエリ数 $Q = 500000$、演算サイズ $K = 4$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 44.08 ms (1.00x) | 31.11 ms (1.00x) | 75.60 ms (1.00x) |
| `library3372_segment_tree` | OK | 4.318 ms (0.0979x) | 24.60 ms (0.791x) | 29.12 ms (0.385x) |
| `naive` | OK | - | 80.98 ms (2.60x) | 80.98 ms (1.07x) |

## k16_random_equal

要素数 $N = 100000$、クエリ数 $Q = 100000$、演算サイズ $K = 16$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 126.9 ms (1.00x) | 22.11 ms (1.00x) | 148.9 ms (1.00x) |
| `library3372_segment_tree` | OK | 17.01 ms (0.134x) | 59.88 ms (2.71x) | 76.90 ms (0.516x) |
| `naive` | SKIP | - | - | - |

## k16_random_balanced

要素数 $N = 100000$、クエリ数 $Q = 200000$、演算サイズ $K = 16$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 130.8 ms (1.00x) | 39.44 ms (1.00x) | 172.0 ms (1.00x) |
| `library3372_segment_tree` | OK | 15.55 ms (0.119x) | 130.6 ms (3.31x) | 149.6 ms (0.870x) |
| `naive` | SKIP | - | - | - |

## k16_all_levels

要素数 $N = 65536$、クエリ数 $Q = 300000$、演算サイズ $K = 16$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 83.65 ms (1.00x) | 73.04 ms (1.00x) | 156.7 ms (1.00x) |
| `library3372_segment_tree` | OK | 9.806 ms (0.117x) | 136.3 ms (1.87x) | 146.1 ms (0.932x) |
| `naive` | SKIP | - | - | - |

## k16_short_range

要素数 $N = 65536$、クエリ数 $Q = 300000$、演算サイズ $K = 16$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 81.93 ms (1.00x) | 60.48 ms (1.00x) | 142.7 ms (1.00x) |
| `library3372_segment_tree` | OK | 9.376 ms (0.114x) | 45.87 ms (0.758x) | 54.57 ms (0.382x) |
| `naive` | OK | - | 78.96 ms (1.31x) | 78.96 ms (0.553x) |

## k64_random_balanced

要素数 $N = 32768$、クエリ数 $Q = 65536$、演算サイズ $K = 64$ のランダムな区間クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 146.9 ms (1.00x) | 26.42 ms (1.00x) | 173.2 ms (1.00x) |
| `library3372_segment_tree` | OK | 17.89 ms (0.122x) | 97.10 ms (3.68x) | 115.0 ms (0.664x) |
| `naive` | SKIP | - | - | - |

## k64_all_levels

要素数 $N = 32768$、クエリ数 $Q = 200000$、演算サイズ $K = 64$ で、データ構造の全階層を満遍なく参照する区間クエリを含むケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 153.1 ms (1.00x) | 91.48 ms (1.00x) | 244.3 ms (1.00x) |
| `library3372_segment_tree` | OK | 19.47 ms (0.127x) | 199.8 ms (2.18x) | 217.4 ms (0.890x) |
| `naive` | SKIP | - | - | - |

## k64_short_range

要素数 $N = 32768$、クエリ数 $Q = 200000$、演算サイズ $K = 64$ で、短い区間へのクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 158.7 ms (1.00x) | 92.42 ms (1.00x) | 252.6 ms (1.00x) |
| `library3372_segment_tree` | OK | 18.96 ms (0.119x) | 133.0 ms (1.44x) | 155.6 ms (0.616x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
