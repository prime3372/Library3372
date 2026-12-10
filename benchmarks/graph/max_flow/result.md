# max_flow

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::MaxFlow` による実装です。 |
| `dinic` | 標準的な Dinic 法の実装です。 |
| `edmonds_karp` | Edmonds-Karp 法による実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `build` | グラフへの辺の追加と構築時間です。 |
| `flow` | 最大フローの計算時間です。 |
| `post` | 最小カットの復元などの後処理時間です。 |
| `total` | 構築から後処理を含めた全体の実行時間です。 |

## random_small

頂点数 $N = 500$、辺数 $M = 3000$、最大容量 $1000000$ のランダムな容量付き有向グラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 58.36 us (1.00x) | 91.30 us (1.00x) | 30.92 us (1.00x) | 180.5 us (1.00x) |
| `dinic` | OK | 129.6 us (2.22x) | 50.64 us (0.555x) | 49.03 us (1.59x) | 231.8 us (1.28x) |
| `edmonds_karp` | OK | 125.3 us (2.15x) | 60.21 us (0.659x) | 49.70 us (1.61x) | 236.6 us (1.31x) |

## random_sparse

頂点数 $N = 20000$、辺数 $M = 100000$、最大容量 $1000000$ のランダムな容量付き有向グラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.251 ms (1.00x) | 4.000 ms (1.00x) | 1.516 ms (1.00x) | 7.806 ms (1.00x) |
| `dinic` | OK | 5.448 ms (2.42x) | 2.242 ms (0.560x) | 1.282 ms (0.846x) | 8.966 ms (1.15x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## random_dense

頂点数 $N = 2000$、辺数 $M = 200000$、最大容量 $1000000$ のランダムな容量付き有向グラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 4.742 ms (1.00x) | 5.376 ms (1.00x) | 3.225 ms (1.00x) | 13.33 ms (1.00x) |
| `dinic` | OK | 6.331 ms (1.34x) | 1.484 ms (0.276x) | 2.300 ms (0.713x) | 10.12 ms (0.759x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## bipartite_unit

左右各 $50000$ 頂点、辺数 $250000$ の二部マッチング相当のグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 9.276 ms (1.00x) | 39.46 ms (1.00x) | 5.639 ms (1.00x) | 54.35 ms (1.00x) |
| `dinic` | OK | 27.24 ms (2.94x) | 67.72 ms (1.72x) | 7.614 ms (1.35x) | 102.6 ms (1.89x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## unit_deep_path

頂点数 $N = 100000$、辺数 $M = 200000$ で、単位容量の長いパスを含むグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 4.856 ms (1.00x) | 6.297 ms (1.00x) | 3.303 ms (1.00x) | 14.65 ms (1.00x) |
| `dinic` | OK | 14.93 ms (3.07x) | 5.412 ms (0.859x) | 3.767 ms (1.14x) | 24.14 ms (1.65x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## disconnected_max

頂点数 $N = 200000$、辺数 $M = 500000$ で、始点と終点が非連結なグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 11.51 ms (1.00x) | 19.04 ms (1.00x) | 13.97 ms (1.00x) | 44.73 ms (1.00x) |
| `dinic` | OK | 52.10 ms (4.53x) | 7.369 ms (0.387x) | 22.83 ms (1.63x) | 83.27 ms (1.86x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## grid_300x300

$300 \times 300$ の格子グラフ上で最大容量 $1000$ のフローを流すケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 4.515 ms (1.00x) | 5.476 ms (1.00x) | 2.782 ms (1.00x) | 12.93 ms (1.00x) |
| `dinic` | OK | 6.303 ms (1.40x) | 3.080 ms (0.562x) | 1.906 ms (0.685x) | 11.30 ms (0.874x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## layered_deep

多層の深いネットワークグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 4.299 ms (1.00x) | 52.58 ms (1.00x) | 2.475 ms (1.00x) | 59.03 ms (1.00x) |
| `dinic` | OK | 4.120 ms (0.958x) | 340.5 ms (6.48x) | 1.491 ms (0.602x) | 346.2 ms (5.86x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## dinic_worst_small

標準的な Dinic 法の増加パス探索回数が大きくなりやすいグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 242.5 us (1.00x) | 591.3 us (1.00x) | 114.3 us (1.00x) | 954.8 us (1.00x) |
| `dinic` | OK | 265.9 us (1.10x) | 11.16 ms (18.9x) | 88.63 us (0.775x) | 11.52 ms (12.1x) |
| `edmonds_karp` | OK | 260.1 us (1.07x) | 26.90 ms (45.5x) | 109.6 us (0.959x) | 27.30 ms (28.6x) |

## dinic_worst_large

標準的な Dinic 法の増加パス探索回数が大きくなりやすいグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 1.113 ms (1.00x) | 14.70 ms (1.00x) | 932.5 us (1.00x) | 16.73 ms (1.00x) |
| `dinic` | OK | 1.756 ms (1.58x) | 2099 ms (143x) | 766.5 us (0.822x) | 2102 ms (126x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## hlpp_worst_small

Push-Relabel 系アルゴリズムの再ラベル回数が大きくなりやすいグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 138.5 us (1.00x) | 13.73 ms (1.00x) | 135.1 us (1.00x) | 13.99 ms (1.00x) |
| `dinic` | OK | 217.2 us (1.57x) | 4.329 ms (0.315x) | 81.67 us (0.605x) | 4.615 ms (0.330x) |
| `edmonds_karp` | OK | 202.6 us (1.46x) | 16.03 ms (1.17x) | 97.57 us (0.722x) | 16.33 ms (1.17x) |

## hlpp_worst_large

Push-Relabel 系アルゴリズムの再ラベル回数が大きくなりやすいグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 4.415 ms (1.00x) | 889.7 ms (1.00x) | 3.129 ms (1.00x) | 898.1 ms (1.00x) |
| `dinic` | OK | 4.267 ms (0.966x) | 205.0 ms (0.230x) | 1.867 ms (0.597x) | 211.2 ms (0.235x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## iter_killer

頂点数 $N = 20000$、辺数 $M = 40000$ で、現在弧最適化の反復が多く発生するグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 4.845 ms (1.00x) | 5.664 ms (1.00x) | 2.948 ms (1.00x) | 13.45 ms (1.00x) |
| `dinic` | OK | 7.494 ms (1.55x) | 2.989 ms (0.528x) | 1.882 ms (0.638x) | 12.45 ms (0.926x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## push_back_killer

逆辺や容量比によって増加パスが多く発生しやすいグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 121.7 us (1.00x) | 95.42 us (1.00x) | 27.53 us (1.00x) | 247.3 us (1.00x) |
| `dinic` | OK | 169.3 us (1.39x) | 52.84 us (0.554x) | 31.77 us (1.15x) | 254.3 us (1.03x) |
| `edmonds_karp` | OK | 162.6 us (1.34x) | 4.252 ms (44.6x) | 30.24 us (1.10x) | 4.456 ms (18.0x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
