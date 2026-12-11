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
| `library3372` | OK | 6.86 us (1.00x) | 100.5 us (1.00x) | 11.27 us (1.00x) | 118.7 us (1.00x) |
| `recursive_dsu` | OK | 6.82 us (0.994x) | 95.11 us (0.947x) | 10.53 us (0.934x) | 112.6 us (0.949x) |
| `naive` | OK | 9.28 us (1.35x) | 346.3 us (3.45x) | 12.80 us (1.14x) | 369.1 us (3.11x) |

## random_sparse_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 250000$ のランダムなクエリ列を処理するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 3.421 ms (1.00x) | 6.017 ms (1.00x) | 24.22 ms (1.00x) | 33.85 ms (1.00x) |
| `recursive_dsu` | OK | 3.174 ms (0.928x) | 5.471 ms (0.909x) | 29.36 ms (1.21x) | 38.03 ms (1.12x) |
| `naive` | SKIP | - | - | - | - |

## random_dense_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ のランダムなクエリ列を処理するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.819 ms (1.00x) | 41.80 ms (1.00x) | 3.440 ms (1.00x) | 51.08 ms (1.00x) |
| `recursive_dsu` | OK | 2.887 ms (1.02x) | 38.71 ms (0.926x) | 3.624 ms (1.05x) | 45.01 ms (0.881x) |
| `naive` | SKIP | - | - | - | - |

## deep_tree_small

頂点数 $N = 2048$、クエリ数 $Q = 8000$ で、深い木が形成されるように併合を行った後に参照するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 9.01 us (1.00x) | 53.25 us (1.00x) | 7.31 us (1.00x) | 69.96 us (1.00x) |
| `recursive_dsu` | OK | 8.77 us (0.974x) | 46.60 us (0.875x) | 6.93 us (0.948x) | 62.52 us (0.894x) |
| `naive` | OK | 11.28 us (1.25x) | 317.6 us (5.96x) | 8.19 us (1.12x) | 337.2 us (4.82x) |

## deep_tree_large

頂点数 $N = 524288$、クエリ数 $Q = 2 \times 10^6$ で、深い木が形成されるように併合を行った後に参照するケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 3.069 ms (1.00x) | 16.57 ms (1.00x) | 2.324 ms (1.00x) | 22.34 ms (1.00x) |
| `recursive_dsu` | OK | 2.921 ms (0.952x) | 15.77 ms (0.952x) | 2.184 ms (0.940x) | 20.87 ms (0.934x) |
| `naive` | SKIP | - | - | - | - |

## path_small

頂点数 $N = 2000$、クエリ数 $Q = 8000$ で、長いパスが形成されるように併合を行うケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 7.02 us (1.00x) | 82.91 us (1.00x) | 7.42 us (1.00x) | 97.52 us (1.00x) |
| `recursive_dsu` | OK | 6.93 us (0.987x) | 81.62 us (0.984x) | 7.16 us (0.965x) | 95.77 us (0.982x) |
| `naive` | OK | 9.17 us (1.31x) | 379.0 us (4.57x) | 8.76 us (1.18x) | 397.3 us (4.07x) |

## path_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ で、長いパスが形成されるように併合を行うケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.931 ms (1.00x) | 31.61 ms (1.00x) | 2.504 ms (1.00x) | 37.10 ms (1.00x) |
| `recursive_dsu` | OK | 2.716 ms (0.926x) | 34.01 ms (1.08x) | 2.276 ms (0.909x) | 38.85 ms (1.05x) |
| `naive` | SKIP | - | - | - | - |

## consistent_64bit_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ で、すべての制約に矛盾がない 64 bit ポテンシャル差を与えるケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.936 ms (1.00x) | 37.00 ms (1.00x) | 2.770 ms (1.00x) | 43.16 ms (1.00x) |
| `recursive_dsu` | OK | 2.768 ms (0.943x) | 34.33 ms (0.928x) | 2.609 ms (0.942x) | 40.48 ms (0.938x) |
| `naive` | SKIP | - | - | - | - |

## random_huge

頂点数 $N = 10^7$、クエリ数 $Q = 2 \times 10^6$ のランダムな混合クエリを処理する超巨大ケースです。

| solution | status | init | queries | groups | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 47.61 ms (1.00x) | 79.09 ms (1.00x) | 536.6 ms (1.00x) | 664.4 ms (1.00x) |
| `recursive_dsu` | OK | 45.50 ms (0.956x) | 72.41 ms (0.916x) | 546.0 ms (1.02x) | 664.8 ms (1.00x) |
| `naive` | SKIP | - | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
