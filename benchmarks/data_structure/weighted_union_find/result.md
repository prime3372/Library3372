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
| `library3372` | OK | 7.28 us (1.00x) | 107.0 us (1.00x) | 11.67 us (1.00x) | 126.2 us (1.00x) |
| `recursive_dsu` | OK | 7.20 us (0.989x) | 101.3 us (0.947x) | 11.27 us (0.965x) | 120.0 us (0.951x) |
| `naive` | OK | 9.46 us (1.30x) | 368.3 us (3.44x) | 13.25 us (1.14x) | 391.9 us (3.10x) |

## random_sparse_large

頂点数 $N = 500000$、クエリ数 $Q = 250000$ のランダムなクエリ列を処理するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.892 ms (1.00x) | 4.054 ms (1.00x) | 19.45 ms (1.00x) | 26.40 ms (1.00x) |
| `recursive_dsu` | OK | 2.683 ms (0.928x) | 3.707 ms (0.914x) | 22.08 ms (1.14x) | 28.80 ms (1.09x) |
| `naive` | SKIP | - | - | - | - |

## random_dense_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ のランダムなクエリ列を処理するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.835 ms (1.00x) | 40.43 ms (1.00x) | 3.637 ms (1.00x) | 46.87 ms (1.00x) |
| `recursive_dsu` | OK | 2.867 ms (1.01x) | 37.36 ms (0.924x) | 3.292 ms (0.905x) | 43.56 ms (0.929x) |
| `naive` | SKIP | - | - | - | - |

## deep_tree_small

頂点数 $N = 2048$、クエリ数 $Q = 8000$ で、深い木が形成されるように併合を行った後に参照するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 9.12 us (1.00x) | 56.71 us (1.00x) | 7.46 us (1.00x) | 73.61 us (1.00x) |
| `recursive_dsu` | OK | 8.93 us (0.978x) | 49.66 us (0.876x) | 7.04 us (0.944x) | 65.76 us (0.893x) |
| `naive` | OK | 11.58 us (1.27x) | 338.5 us (5.97x) | 8.43 us (1.13x) | 358.8 us (4.87x) |

## deep_tree_large

頂点数 $N = 524288$、クエリ数 $Q = 2000000$ で、深い木が形成されるように併合を行った後に参照するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 3.116 ms (1.00x) | 16.41 ms (1.00x) | 2.388 ms (1.00x) | 22.18 ms (1.00x) |
| `recursive_dsu` | OK | 2.843 ms (0.912x) | 15.38 ms (0.937x) | 2.190 ms (0.917x) | 21.73 ms (0.980x) |
| `naive` | SKIP | - | - | - | - |

## path_small

頂点数 $N = 2000$、クエリ数 $Q = 8000$ で、長いパスが形成されるように併合を行うケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 7.31 us (1.00x) | 88.08 us (1.00x) | 7.88 us (1.00x) | 103.4 us (1.00x) |
| `recursive_dsu` | OK | 7.20 us (0.985x) | 86.74 us (0.985x) | 7.41 us (0.941x) | 101.6 us (0.982x) |
| `naive` | OK | 9.47 us (1.30x) | 404.1 us (4.59x) | 9.61 us (1.22x) | 424.5 us (4.11x) |

## path_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ で、長いパスが形成されるように併合を行うケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 3.255 ms (1.00x) | 34.02 ms (1.00x) | 2.392 ms (1.00x) | 39.56 ms (1.00x) |
| `recursive_dsu` | OK | 2.803 ms (0.861x) | 32.99 ms (0.970x) | 2.195 ms (0.918x) | 38.65 ms (0.977x) |
| `naive` | SKIP | - | - | - | - |

## consistent_64bit_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ で、すべての制約に矛盾がない 64 bit ポテンシャル差を与えるケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 3.016 ms (1.00x) | 35.89 ms (1.00x) | 2.747 ms (1.00x) | 41.63 ms (1.00x) |
| `recursive_dsu` | OK | 2.821 ms (0.935x) | 35.39 ms (0.986x) | 3.893 ms (1.42x) | 42.14 ms (1.01x) |
| `naive` | SKIP | - | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
