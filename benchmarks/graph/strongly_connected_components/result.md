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
| `library3372` | OK | 38.58 us (1.00x) | 72.68 us (1.00x) | 111.7 us (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 38.14 us (0.989x) | 67.45 us (0.928x) | 106.0 us (0.949x) |
| `kosaraju` | OK | 234.3 us (6.07x) | 81.45 us (1.12x) | 317.4 us (2.84x) |
| `naive` | OK | 111.3 us (2.88x) | 34.23 ms (471x) | 34.36 ms (308x) |

## random_sparse_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 5 \times 10^5$ のランダムな有向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.999 ms (1.00x) | 41.63 ms (1.00x) | 44.62 ms (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 2.994 ms (0.998x) | 23.32 ms (0.560x) | 26.31 ms (0.590x) |
| `kosaraju` | OK | 85.86 ms (28.6x) | 82.76 ms (1.99x) | 161.4 ms (3.62x) |
| `naive` | SKIP | - | - | - |

## random_dense_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ のランダムな有向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 14.12 ms (1.00x) | 91.01 ms (1.00x) | 103.2 ms (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 12.57 ms (0.890x) | 89.37 ms (0.982x) | 100.8 ms (0.977x) |
| `kosaraju` | OK | 335.0 ms (23.7x) | 230.0 ms (2.53x) | 564.8 ms (5.47x) |
| `naive` | SKIP | - | - | - |

## path_cycle_small

頂点数 $N = 1500$、辺数 $M = 1548$ で、多数の短いパスや閉路を含むグラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.19 us (1.00x) | 82.51 us (1.00x) | 93.71 us (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 11.38 us (1.02x) | 72.68 us (0.881x) | 84.31 us (0.900x) |
| `kosaraju` | OK | 72.32 us (6.46x) | 57.90 us (0.702x) | 130.1 us (1.39x) |
| `naive` | OK | 34.96 us (3.12x) | 7.324 ms (88.8x) | 7.360 ms (78.5x) |

## path_cycle_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 500498$ で、多数の短いパスや閉路を含むグラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.958 ms (1.00x) | 57.83 ms (1.00x) | 60.72 ms (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 3.084 ms (1.04x) | 46.77 ms (0.809x) | 49.88 ms (0.821x) |
| `kosaraju` | OK | 70.10 ms (23.7x) | 68.70 ms (1.19x) | 138.8 ms (2.29x) |
| `naive` | SKIP | - | - | - |

## pure_dag_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ の純粋な有向非巡回グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 14.42 ms (1.00x) | 71.47 ms (1.00x) | 85.89 ms (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 14.48 ms (1.00x) | 54.63 ms (0.764x) | 69.63 ms (0.811x) |
| `kosaraju` | OK | 298.4 ms (20.7x) | 146.2 ms (2.05x) | 444.6 ms (5.18x) |
| `naive` | SKIP | - | - | - |

## single_scc_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ で、全体が 1 つの強連結成分になるグラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.45 ms (1.00x) | 139.2 ms (1.00x) | 151.7 ms (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 13.06 ms (1.05x) | 133.6 ms (0.960x) | 146.0 ms (0.963x) |
| `kosaraju` | OK | 328.6 ms (26.4x) | 276.3 ms (1.98x) | 604.9 ms (3.99x) |
| `naive` | SKIP | - | - | - |

## random_1m

頂点数 $N = 10^6$、辺数 $M = 2 \times 10^6$ のランダムな有向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.41 ms (1.00x) | 209.6 ms (1.00x) | 222.0 ms (1.00x) |
| `library3372_strongly_connected_components_build_ids` | OK | 12.41 ms (1.000x) | 183.6 ms (0.876x) | 196.5 ms (0.885x) |
| `kosaraju` | OK | 393.1 ms (31.7x) | 432.5 ms (2.06x) | 824.5 ms (3.71x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
