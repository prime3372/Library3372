# weighted_union_find

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::WeightedUnionFind` による実装です。 |
| `recursive_dsu` | 再帰で経路圧縮を行う一般的な重み付き Union-Find の実装です。 |
| `naive` | グラフを直接管理して探索する素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `init` | データ構造の初期化時間です。 |
| `queries` | 全クエリの処理時間です。 |
| `groups` | 全連結成分の列挙時間です。 |
| `total` | 初期化から連結成分の列挙までの全体の実行時間です。 |

## random_small

頂点数 $N = 2000$、クエリ数 $Q = 8000$ のランダムなクエリ列を処理するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 8.10 us (1.00x) | 107.2 us (1.00x) | 12.65 us (1.00x) | 128.8 us (1.00x) |
| `recursive_dsu` | OK | 8.15 us (1.01x) | 101.7 us (0.949x) | 12.15 us (0.961x) | 122.8 us (0.954x) |
| `naive` | OK | 10.84 us (1.34x) | 369.2 us (3.44x) | 14.62 us (1.16x) | 396.5 us (3.08x) |

## random_sparse_large

頂点数 $N = 500000$、クエリ数 $Q = 250000$ のランダムなクエリ列を処理するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.909 ms (1.00x) | 4.144 ms (1.00x) | 19.15 ms (1.00x) | 26.20 ms (1.00x) |
| `recursive_dsu` | OK | 2.714 ms (0.933x) | 3.657 ms (0.882x) | 20.82 ms (1.09x) | 27.19 ms (1.04x) |
| `naive` | SKIP | - | - | - | - |

## random_dense_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ のランダムなクエリ列を処理するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.916 ms (1.00x) | 40.56 ms (1.00x) | 3.509 ms (1.00x) | 47.07 ms (1.00x) |
| `recursive_dsu` | OK | 3.010 ms (1.03x) | 40.08 ms (0.988x) | 3.748 ms (1.07x) | 46.67 ms (0.991x) |
| `naive` | SKIP | - | - | - | - |

## deep_tree_small

頂点数 $N = 2048$、クエリ数 $Q = 8000$ で、深い木が形成されるように併合を行った後に参照するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 10.39 us (1.00x) | 56.87 us (1.00x) | 8.18 us (1.00x) | 76.20 us (1.00x) |
| `recursive_dsu` | OK | 9.92 us (0.954x) | 49.47 us (0.870x) | 7.76 us (0.948x) | 67.85 us (0.890x) |
| `naive` | OK | 12.53 us (1.21x) | 339.2 us (5.96x) | 8.96 us (1.09x) | 363.0 us (4.76x) |

## deep_tree_large

頂点数 $N = 524288$、クエリ数 $Q = 2000000$ で、深い木が形成されるように併合を行った後に参照するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 3.246 ms (1.00x) | 19.49 ms (1.00x) | 2.376 ms (1.00x) | 25.13 ms (1.00x) |
| `recursive_dsu` | OK | 2.953 ms (0.910x) | 15.72 ms (0.807x) | 2.251 ms (0.948x) | 20.99 ms (0.835x) |
| `naive` | SKIP | - | - | - | - |

## path_small

頂点数 $N = 2000$、クエリ数 $Q = 8000$ で、長いパスが形成されるように併合を行うケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 8.03 us (1.00x) | 88.42 us (1.00x) | 8.41 us (1.00x) | 105.7 us (1.00x) |
| `recursive_dsu` | OK | 7.95 us (0.990x) | 86.97 us (0.984x) | 7.96 us (0.946x) | 103.6 us (0.980x) |
| `naive` | OK | 10.57 us (1.32x) | 406.2 us (4.59x) | 10.07 us (1.20x) | 428.6 us (4.05x) |

## path_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ で、長いパスが形成されるように併合を行うケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 3.068 ms (1.00x) | 33.31 ms (1.00x) | 2.551 ms (1.00x) | 38.98 ms (1.00x) |
| `recursive_dsu` | OK | 2.910 ms (0.949x) | 34.17 ms (1.03x) | 2.296 ms (0.900x) | 39.38 ms (1.01x) |
| `naive` | SKIP | - | - | - | - |

## consistent_64bit_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ で、すべての制約に矛盾がない 64 bit ポテンシャル差を与えるケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 3.054 ms (1.00x) | 36.16 ms (1.00x) | 2.894 ms (1.00x) | 42.17 ms (1.00x) |
| `recursive_dsu` | OK | 2.834 ms (0.928x) | 35.46 ms (0.981x) | 2.669 ms (0.922x) | 41.06 ms (0.974x) |
| `naive` | SKIP | - | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
