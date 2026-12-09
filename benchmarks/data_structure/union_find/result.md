# union_find

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::UnionFind` による実装です。 |
| `path_halving` | Path Halving による経路短縮を用いる実装です。 |
| `recursive_dsu` | 再帰で経路圧縮を行う一般的な Union-Find の実装です。 |
| `library3372_weighted_union_find` | `library3372::WeightedUnionFind` を用いる実装です。 |
| `naive` | 隣接リストと BFS 等で連結成分を毎回探索する素朴な実装です。 |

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
| `library3372` | OK | 3.15 us (1.00x) | 93.14 us (1.00x) | 11.57 us (1.00x) | 108.0 us (1.00x) |
| `path_halving` | OK | 2.74 us (0.868x) | 88.64 us (0.952x) | 10.68 us (0.923x) | 102.5 us (0.949x) |
| `recursive_dsu` | OK | 2.66 us (0.842x) | 90.31 us (0.970x) | 10.84 us (0.936x) | 104.4 us (0.967x) |
| `library3372_weighted_union_find` | OK | 6.10 us (1.93x) | 91.28 us (0.980x) | 11.88 us (1.03x) | 109.9 us (1.02x) |
| `naive` | OK | 5.84 us (1.85x) | 240.5 us (2.58x) | 14.06 us (1.21x) | 260.8 us (2.41x) |

## random_sparse_large

頂点数 $N = 500000$、クエリ数 $Q = 250000$ のランダムなクエリ列を処理するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 1.001 ms (1.00x) | 2.447 ms (1.00x) | 19.03 ms (1.00x) | 22.73 ms (1.00x) |
| `path_halving` | OK | 845.1 us (0.844x) | 2.355 ms (0.962x) | 20.70 ms (1.09x) | 24.03 ms (1.06x) |
| `recursive_dsu` | OK | 803.3 us (0.802x) | 2.270 ms (0.928x) | 20.14 ms (1.06x) | 23.47 ms (1.03x) |
| `library3372_weighted_union_find` | OK | 1.946 ms (1.94x) | 2.888 ms (1.18x) | 19.54 ms (1.03x) | 25.17 ms (1.11x) |
| `naive` | SKIP | - | - | - | - |

## random_dense_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ のランダムなクエリ列を処理するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 1.064 ms (1.00x) | 29.96 ms (1.00x) | 3.797 ms (1.00x) | 35.89 ms (1.00x) |
| `path_halving` | OK | 865.1 us (0.813x) | 28.37 ms (0.947x) | 3.327 ms (0.876x) | 32.49 ms (0.905x) |
| `recursive_dsu` | OK | 880.5 us (0.827x) | 30.68 ms (1.02x) | 3.674 ms (0.967x) | 35.90 ms (1.00x) |
| `library3372_weighted_union_find` | OK | 2.008 ms (1.89x) | 32.04 ms (1.07x) | 3.639 ms (0.958x) | 38.01 ms (1.06x) |
| `naive` | SKIP | - | - | - | - |

## deep_tree_small

頂点数 $N = 2048$、クエリ数 $Q = 8000$ で、深い木が形成されるように併合を行った後に参照するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 3.38 us (1.00x) | 32.58 us (1.00x) | 8.65 us (1.00x) | 44.89 us (1.00x) |
| `path_halving` | OK | 2.95 us (0.873x) | 38.04 us (1.17x) | 8.79 us (1.02x) | 50.25 us (1.12x) |
| `recursive_dsu` | OK | 2.89 us (0.855x) | 34.58 us (1.06x) | 7.91 us (0.915x) | 46.32 us (1.03x) |
| `library3372_weighted_union_find` | OK | 6.53 us (1.93x) | 33.88 us (1.04x) | 9.04 us (1.05x) | 50.19 us (1.12x) |
| `naive` | OK | 6.38 us (1.89x) | 203.8 us (6.25x) | 10.61 us (1.23x) | 221.6 us (4.94x) |

## deep_tree_large

頂点数 $N = 524288$、クエリ数 $Q = 2000000$ で、深い木が形成されるように併合を行った後に参照するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 1.114 ms (1.00x) | 9.817 ms (1.00x) | 2.496 ms (1.00x) | 13.54 ms (1.00x) |
| `path_halving` | OK | 906.0 us (0.813x) | 11.09 ms (1.13x) | 2.206 ms (0.884x) | 14.38 ms (1.06x) |
| `recursive_dsu` | OK | 918.0 us (0.824x) | 9.948 ms (1.01x) | 2.128 ms (0.852x) | 13.00 ms (0.960x) |
| `library3372_weighted_union_find` | OK | 2.216 ms (1.99x) | 9.561 ms (0.974x) | 2.450 ms (0.981x) | 14.37 ms (1.06x) |
| `naive` | SKIP | - | - | - | - |

## path_small

頂点数 $N = 2000$、クエリ数 $Q = 8000$ で、長いパスが形成されるように併合を行うケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 3.16 us (1.00x) | 69.97 us (1.00x) | 8.58 us (1.00x) | 82.33 us (1.00x) |
| `path_halving` | OK | 2.63 us (0.833x) | 67.12 us (0.959x) | 7.59 us (0.884x) | 78.18 us (0.950x) |
| `recursive_dsu` | OK | 2.70 us (0.856x) | 70.38 us (1.01x) | 7.56 us (0.880x) | 81.17 us (0.986x) |
| `library3372_weighted_union_find` | OK | 6.20 us (1.96x) | 71.67 us (1.02x) | 8.68 us (1.01x) | 87.34 us (1.06x) |
| `naive` | OK | 5.90 us (1.87x) | 255.3 us (3.65x) | 9.98 us (1.16x) | 270.9 us (3.29x) |

## path_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ で、長いパスが形成されるように併合を行うケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 1.052 ms (1.00x) | 22.57 ms (1.00x) | 2.380 ms (1.00x) | 25.96 ms (1.00x) |
| `path_halving` | OK | 877.3 us (0.834x) | 24.86 ms (1.10x) | 2.176 ms (0.914x) | 27.86 ms (1.07x) |
| `recursive_dsu` | OK | 850.9 us (0.809x) | 23.15 ms (1.03x) | 2.181 ms (0.917x) | 26.48 ms (1.02x) |
| `library3372_weighted_union_find` | OK | 2.025 ms (1.92x) | 25.04 ms (1.11x) | 2.620 ms (1.10x) | 29.79 ms (1.15x) |
| `naive` | SKIP | - | - | - | - |

## adversarial_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ で、探索コストが高くなりやすい敵対的なクエリ順を含むケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 1.048 ms (1.00x) | 10.16 ms (1.00x) | 2.197 ms (1.00x) | 13.38 ms (1.00x) |
| `path_halving` | OK | 871.1 us (0.831x) | 9.446 ms (0.929x) | 1.923 ms (0.875x) | 12.27 ms (0.917x) |
| `recursive_dsu` | OK | 878.5 us (0.838x) | 10.39 ms (1.02x) | 2.026 ms (0.922x) | 13.33 ms (0.996x) |
| `library3372_weighted_union_find` | OK | 2.025 ms (1.93x) | 10.35 ms (1.02x) | 2.328 ms (1.06x) | 15.05 ms (1.12x) |
| `naive` | SKIP | - | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
