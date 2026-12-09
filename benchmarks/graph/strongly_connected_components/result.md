# strongly_connected_components

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::StronglyConnectedComponents::build()` による実装です。 |
| `library3372_strongly_connected_components_build_ids` | `library3372::StronglyConnectedComponents::build_ids()` を用いてグループ一覧を構築しない実装です。 |
| `kosaraju` | Kosaraju のアルゴリズムによる実装です。 |
| `naive` | 全頂点対の到達可能性を探索する素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `add` | 辺の追加時間です。 |
| `build` | 強連結成分分解の実行時間です。 |
| `total` | 辺の追加と分解を含めた全体の実行時間です。 |

## random_small

頂点数 $N = 1500$、辺数 $M = 6000$ のランダムな有向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 33.24 us (1.00x) | 66.74 us (1.00x) | 100.9 us (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 33.48 us (1.01x) | 61.81 us (0.926x) | 95.13 us (0.943x) |
| `kosaraju` | OK | 214.6 us (6.46x) | 75.74 us (1.13x) | 291.0 us (2.88x) |
| `naive` | OK | 104.2 us (3.13x) | 33.13 ms (496x) | 33.26 ms (330x) |

## random_sparse_large

頂点数 $N = 500000$、辺数 $M = 500000$ のランダムな有向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.751 ms (1.00x) | 39.02 ms (1.00x) | 41.77 ms (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 2.771 ms (1.01x) | 23.07 ms (0.591x) | 25.91 ms (0.620x) |
| `kosaraju` | OK | 78.85 ms (28.7x) | 75.93 ms (1.95x) | 155.4 ms (3.72x) |
| `naive` | SKIP | - | - | - |

## random_dense_large

頂点数 $N = 500000$、辺数 $M = 2000000$ のランダムな有向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.87 ms (1.00x) | 87.13 ms (1.00x) | 99.15 ms (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 11.81 ms (0.994x) | 85.32 ms (0.979x) | 97.15 ms (0.980x) |
| `kosaraju` | OK | 326.5 ms (27.5x) | 208.7 ms (2.40x) | 535.3 ms (5.40x) |
| `naive` | SKIP | - | - | - |

## path_cycle_small

頂点数 $N = 1500$ で、多数の短いパスや閉路を含むグラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 9.84 us (1.00x) | 74.21 us (1.00x) | 84.07 us (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 9.73 us (0.989x) | 63.67 us (0.858x) | 73.68 us (0.876x) |
| `kosaraju` | OK | 64.76 us (6.58x) | 52.37 us (0.706x) | 117.6 us (1.40x) |
| `naive` | OK | 31.29 us (3.18x) | 7.035 ms (94.8x) | 7.068 ms (84.1x) |

## path_cycle_large

頂点数 $N = 500000$ で、多数の短いパスや閉路を含むグラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.727 ms (1.00x) | 52.16 ms (1.00x) | 54.88 ms (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 2.825 ms (1.04x) | 43.28 ms (0.830x) | 45.99 ms (0.838x) |
| `kosaraju` | OK | 67.63 ms (24.8x) | 62.64 ms (1.20x) | 130.3 ms (2.37x) |
| `naive` | SKIP | - | - | - |

## pure_dag_large

頂点数 $N = 500000$、辺数 $M = 2000000$ の純粋な有向非巡回グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.85 ms (1.00x) | 63.73 ms (1.00x) | 75.58 ms (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 11.61 ms (0.980x) | 48.17 ms (0.756x) | 59.75 ms (0.791x) |
| `kosaraju` | OK | 274.9 ms (23.2x) | 140.5 ms (2.20x) | 415.4 ms (5.50x) |
| `naive` | SKIP | - | - | - |

## single_scc_large

頂点数 $N = 500000$、辺数 $M = 2000000$ で、全体が 1 つの強連結成分になるグラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.36 ms (1.00x) | 97.67 ms (1.00x) | 109.0 ms (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 11.78 ms (1.04x) | 97.26 ms (0.996x) | 110.8 ms (1.02x) |
| `kosaraju` | OK | 321.8 ms (28.3x) | 244.6 ms (2.50x) | 566.4 ms (5.20x) |
| `naive` | SKIP | - | - | - |

## random_1m

頂点数 $N = 1000000$、辺数 $M = 2000000$ のランダムな有向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.59 ms (1.00x) | 169.3 ms (1.00x) | 181.4 ms (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 11.63 ms (1.00x) | 146.9 ms (0.868x) | 158.3 ms (0.873x) |
| `kosaraju` | OK | 368.2 ms (31.8x) | 401.5 ms (2.37x) | 767.1 ms (4.23x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
