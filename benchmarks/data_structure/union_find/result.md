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
| `library3372` | OK | 2.73 us (1.00x) | 91.65 us (1.00x) | 10.58 us (1.00x) | 105.1 us (1.00x) |
| `path_halving` | OK | 2.45 us (0.899x) | 87.17 us (0.951x) | 9.86 us (0.932x) | 99.77 us (0.949x) |
| `recursive_dsu` | OK | 2.40 us (0.882x) | 88.83 us (0.969x) | 9.88 us (0.934x) | 101.2 us (0.963x) |
| `library3372_weighted_union_find` | OK | 5.39 us (1.98x) | 90.72 us (0.990x) | 10.74 us (1.02x) | 107.2 us (1.02x) |
| `naive` | OK | 5.15 us (1.89x) | 233.0 us (2.54x) | 12.41 us (1.17x) | 250.9 us (2.39x) |

## random_sparse_large

頂点数 $N = 500000$、クエリ数 $Q = 250000$ のランダムなクエリ列を処理するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 916.7 us (1.00x) | 2.266 ms (1.00x) | 18.27 ms (1.00x) | 21.58 ms (1.00x) |
| `path_halving` | OK | 756.6 us (0.825x) | 2.245 ms (0.991x) | 18.47 ms (1.01x) | 21.44 ms (0.994x) |
| `recursive_dsu` | OK | 754.2 us (0.823x) | 2.152 ms (0.950x) | 18.63 ms (1.02x) | 21.54 ms (0.998x) |
| `library3372_weighted_union_find` | OK | 1.872 ms (2.04x) | 2.849 ms (1.26x) | 18.95 ms (1.04x) | 23.58 ms (1.09x) |
| `naive` | SKIP | - | - | - | - |

## random_dense_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ のランダムなクエリ列を処理するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 1.024 ms (1.00x) | 29.82 ms (1.00x) | 3.211 ms (1.00x) | 34.00 ms (1.00x) |
| `path_halving` | OK | 793.9 us (0.776x) | 28.99 ms (0.972x) | 3.614 ms (1.13x) | 34.01 ms (1.00x) |
| `recursive_dsu` | OK | 880.3 us (0.860x) | 28.82 ms (0.967x) | 3.045 ms (0.948x) | 32.61 ms (0.959x) |
| `library3372_weighted_union_find` | OK | 1.941 ms (1.90x) | 31.43 ms (1.05x) | 3.399 ms (1.06x) | 36.95 ms (1.09x) |
| `naive` | SKIP | - | - | - | - |

## deep_tree_small

頂点数 $N = 2048$、クエリ数 $Q = 8000$ で、深い木が形成されるように併合を行った後に参照するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.88 us (1.00x) | 32.64 us (1.00x) | 7.54 us (1.00x) | 43.27 us (1.00x) |
| `path_halving` | OK | 2.50 us (0.870x) | 38.19 us (1.17x) | 7.59 us (1.01x) | 48.67 us (1.12x) |
| `recursive_dsu` | OK | 2.48 us (0.863x) | 34.57 us (1.06x) | 6.94 us (0.921x) | 44.02 us (1.02x) |
| `library3372_weighted_union_find` | OK | 5.68 us (1.97x) | 34.13 us (1.05x) | 7.92 us (1.05x) | 47.78 us (1.10x) |
| `naive` | OK | 5.36 us (1.86x) | 204.7 us (6.27x) | 9.31 us (1.23x) | 219.8 us (5.08x) |

## deep_tree_large

頂点数 $N = 524288$、クエリ数 $Q = 2000000$ で、深い木が形成されるように併合を行った後に参照するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 1.089 ms (1.00x) | 8.780 ms (1.00x) | 2.278 ms (1.00x) | 12.32 ms (1.00x) |
| `path_halving` | OK | 906.1 us (0.832x) | 10.62 ms (1.21x) | 2.132 ms (0.936x) | 13.69 ms (1.11x) |
| `recursive_dsu` | OK | 922.5 us (0.847x) | 9.866 ms (1.12x) | 2.027 ms (0.890x) | 13.01 ms (1.06x) |
| `library3372_weighted_union_find` | OK | 2.134 ms (1.96x) | 9.303 ms (1.06x) | 2.350 ms (1.03x) | 13.89 ms (1.13x) |
| `naive` | SKIP | - | - | - | - |

## path_small

頂点数 $N = 2000$、クエリ数 $Q = 8000$ で、長いパスが形成されるように併合を行うケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.71 us (1.00x) | 68.97 us (1.00x) | 7.55 us (1.00x) | 79.39 us (1.00x) |
| `path_halving` | OK | 2.37 us (0.874x) | 66.50 us (0.964x) | 6.92 us (0.916x) | 75.85 us (0.955x) |
| `recursive_dsu` | OK | 2.39 us (0.881x) | 70.20 us (1.02x) | 6.91 us (0.914x) | 79.66 us (1.00x) |
| `library3372_weighted_union_find` | OK | 5.34 us (1.97x) | 70.93 us (1.03x) | 7.92 us (1.05x) | 84.33 us (1.06x) |
| `naive` | OK | 5.16 us (1.91x) | 249.0 us (3.61x) | 8.66 us (1.15x) | 262.9 us (3.31x) |

## path_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ で、長いパスが形成されるように併合を行うケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 975.7 us (1.00x) | 21.36 ms (1.00x) | 2.307 ms (1.00x) | 24.73 ms (1.00x) |
| `path_halving` | OK | 826.8 us (0.847x) | 24.13 ms (1.13x) | 2.149 ms (0.932x) | 27.00 ms (1.09x) |
| `recursive_dsu` | OK | 816.1 us (0.836x) | 22.54 ms (1.06x) | 2.079 ms (0.901x) | 25.61 ms (1.04x) |
| `library3372_weighted_union_find` | OK | 1.974 ms (2.02x) | 24.52 ms (1.15x) | 2.504 ms (1.09x) | 29.14 ms (1.18x) |
| `naive` | SKIP | - | - | - | - |

## adversarial_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ で、探索コストが高くなりやすい敵対的なクエリ順を含むケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 1.006 ms (1.00x) | 9.716 ms (1.00x) | 2.170 ms (1.00x) | 13.11 ms (1.00x) |
| `path_halving` | OK | 854.3 us (0.850x) | 8.978 ms (0.924x) | 1.865 ms (0.860x) | 11.75 ms (0.896x) |
| `recursive_dsu` | OK | 848.0 us (0.843x) | 10.07 ms (1.04x) | 1.936 ms (0.892x) | 12.87 ms (0.982x) |
| `library3372_weighted_union_find` | OK | 1.953 ms (1.94x) | 10.01 ms (1.03x) | 2.238 ms (1.03x) | 14.40 ms (1.10x) |
| `naive` | SKIP | - | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
