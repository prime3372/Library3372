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
| `library3372` | OK | 2.70 us (1.00x) | 86.27 us (1.00x) | 10.32 us (1.00x) | 99.63 us (1.00x) |
| `path_halving` | OK | 2.40 us (0.889x) | 82.08 us (0.951x) | 9.61 us (0.931x) | 94.17 us (0.945x) |
| `recursive_dsu` | OK | 2.35 us (0.871x) | 83.82 us (0.972x) | 9.74 us (0.944x) | 96.21 us (0.966x) |
| `library3372_weighted_union_find` | OK | 5.46 us (2.03x) | 85.42 us (0.990x) | 10.47 us (1.01x) | 101.5 us (1.02x) |
| `naive` | OK | 5.23 us (1.94x) | 218.9 us (2.54x) | 12.43 us (1.20x) | 236.6 us (2.38x) |

## random_sparse_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 250000$ のランダムなクエリ列を処理するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 1.096 ms (1.00x) | 2.523 ms (1.00x) | 22.25 ms (1.00x) | 25.97 ms (1.00x) |
| `path_halving` | OK | 1.034 ms (0.943x) | 2.687 ms (1.06x) | 23.31 ms (1.05x) | 26.69 ms (1.03x) |
| `recursive_dsu` | OK | 1.056 ms (0.963x) | 2.911 ms (1.15x) | 23.83 ms (1.07x) | 27.53 ms (1.06x) |
| `library3372_weighted_union_find` | OK | 2.177 ms (1.99x) | 3.261 ms (1.29x) | 23.05 ms (1.04x) | 28.62 ms (1.10x) |
| `naive` | SKIP | - | - | - | - |

## random_dense_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ のランダムなクエリ列を処理するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 1.051 ms (1.00x) | 28.85 ms (1.00x) | 3.220 ms (1.00x) | 33.25 ms (1.00x) |
| `path_halving` | OK | 804.0 us (0.765x) | 26.22 ms (0.909x) | 3.073 ms (0.954x) | 29.98 ms (0.902x) |
| `recursive_dsu` | OK | 839.1 us (0.798x) | 29.02 ms (1.01x) | 3.040 ms (0.944x) | 32.87 ms (0.989x) |
| `library3372_weighted_union_find` | OK | 1.990 ms (1.89x) | 30.48 ms (1.06x) | 3.441 ms (1.07x) | 35.91 ms (1.08x) |
| `naive` | SKIP | - | - | - | - |

## deep_tree_small

頂点数 $N = 2048$、クエリ数 $Q = 8000$ で、深い木が形成されるように併合を行った後に参照するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.70 us (1.00x) | 30.09 us (1.00x) | 7.15 us (1.00x) | 40.01 us (1.00x) |
| `path_halving` | OK | 2.34 us (0.865x) | 35.43 us (1.18x) | 7.19 us (1.01x) | 45.07 us (1.13x) |
| `recursive_dsu` | OK | 2.40 us (0.889x) | 32.14 us (1.07x) | 6.69 us (0.937x) | 41.38 us (1.03x) |
| `library3372_weighted_union_find` | OK | 5.28 us (1.95x) | 31.38 us (1.04x) | 7.40 us (1.04x) | 44.18 us (1.10x) |
| `naive` | OK | 5.10 us (1.89x) | 188.1 us (6.25x) | 8.69 us (1.22x) | 201.7 us (5.04x) |

## deep_tree_large

頂点数 $N = 2^{19}$、クエリ数 $Q = 2 \times 10^6$ で、深い木が形成されるように併合を行った後に参照するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 1.068 ms (1.00x) | 8.798 ms (1.00x) | 2.222 ms (1.00x) | 12.15 ms (1.00x) |
| `path_halving` | OK | 878.0 us (0.822x) | 10.64 ms (1.21x) | 2.054 ms (0.924x) | 13.64 ms (1.12x) |
| `recursive_dsu` | OK | 857.9 us (0.803x) | 9.380 ms (1.07x) | 1.975 ms (0.889x) | 12.23 ms (1.01x) |
| `library3372_weighted_union_find` | OK | 2.035 ms (1.90x) | 9.426 ms (1.07x) | 2.326 ms (1.05x) | 13.86 ms (1.14x) |
| `naive` | SKIP | - | - | - | - |

## path_small

頂点数 $N = 2000$、クエリ数 $Q = 8000$ で、長いパスが形成されるように併合を行うケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.67 us (1.00x) | 64.92 us (1.00x) | 7.37 us (1.00x) | 75.13 us (1.00x) |
| `path_halving` | OK | 2.35 us (0.877x) | 62.45 us (0.962x) | 6.75 us (0.915x) | 71.55 us (0.952x) |
| `recursive_dsu` | OK | 2.40 us (0.896x) | 66.01 us (1.02x) | 6.81 us (0.923x) | 75.27 us (1.00x) |
| `library3372_weighted_union_find` | OK | 5.44 us (2.03x) | 66.77 us (1.03x) | 7.89 us (1.07x) | 80.34 us (1.07x) |
| `naive` | OK | 5.29 us (1.98x) | 234.0 us (3.60x) | 8.80 us (1.19x) | 248.3 us (3.31x) |

## path_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ で、長いパスが形成されるように併合を行うケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 982.1 us (1.00x) | 23.89 ms (1.00x) | 2.263 ms (1.00x) | 27.19 ms (1.00x) |
| `path_halving` | OK | 836.2 us (0.851x) | 21.19 ms (0.887x) | 2.036 ms (0.900x) | 24.07 ms (0.885x) |
| `recursive_dsu` | OK | 854.3 us (0.870x) | 21.66 ms (0.907x) | 2.064 ms (0.912x) | 24.80 ms (0.912x) |
| `library3372_weighted_union_find` | OK | 1.951 ms (1.99x) | 25.13 ms (1.05x) | 2.447 ms (1.08x) | 29.37 ms (1.08x) |
| `naive` | SKIP | - | - | - | - |

## adversarial_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ で、探索コストが高くなりやすい敵対的なクエリ順を含むケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 1.023 ms (1.00x) | 9.864 ms (1.00x) | 2.151 ms (1.00x) | 13.23 ms (1.00x) |
| `path_halving` | OK | 848.6 us (0.830x) | 9.052 ms (0.918x) | 1.797 ms (0.836x) | 11.79 ms (0.891x) |
| `recursive_dsu` | OK | 815.8 us (0.798x) | 9.793 ms (0.993x) | 1.924 ms (0.895x) | 12.49 ms (0.944x) |
| `library3372_weighted_union_find` | OK | 1.989 ms (1.95x) | 10.10 ms (1.02x) | 2.214 ms (1.03x) | 14.84 ms (1.12x) |
| `naive` | SKIP | - | - | - | - |

## random_huge

頂点数 $N = 10^7$、クエリ数 $Q = 2 \times 10^6$ のランダムな混合クエリを処理する超巨大ケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 13.94 ms (1.00x) | 47.46 ms (1.00x) | 557.5 ms (1.00x) | 620.3 ms (1.00x) |
| `path_halving` | OK | 14.44 ms (1.04x) | 38.83 ms (0.818x) | 521.6 ms (0.935x) | 574.8 ms (0.927x) |
| `recursive_dsu` | OK | 13.97 ms (1.00x) | 40.21 ms (0.847x) | 539.5 ms (0.968x) | 593.6 ms (0.957x) |
| `library3372_weighted_union_find` | OK | 28.28 ms (2.03x) | 55.57 ms (1.17x) | 531.4 ms (0.953x) | 613.9 ms (0.990x) |
| `naive` | SKIP | - | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
