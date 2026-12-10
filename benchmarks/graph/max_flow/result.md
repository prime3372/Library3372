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
| `library3372` | OK | 50.22 us (1.00x) | 82.02 us (1.00x) | 29.15 us (1.00x) | 162.1 us (1.00x) |
| `dinic` | OK | 113.3 us (2.26x) | 47.04 us (0.574x) | 44.44 us (1.52x) | 205.2 us (1.27x) |
| `edmonds_karp` | OK | 111.2 us (2.21x) | 56.01 us (0.683x) | 45.56 us (1.56x) | 214.0 us (1.32x) |

## random_sparse

頂点数 $N = 20000$、辺数 $M = 100000$、最大容量 $1000000$ のランダムな容量付き有向グラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.105 ms (1.00x) | 3.769 ms (1.00x) | 1.413 ms (1.00x) | 7.287 ms (1.00x) |
| `dinic` | OK | 5.082 ms (2.41x) | 2.164 ms (0.574x) | 1.190 ms (0.842x) | 8.504 ms (1.17x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## random_dense

頂点数 $N = 2000$、辺数 $M = 200000$、最大容量 $1000000$ のランダムな容量付き有向グラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 4.418 ms (1.00x) | 4.968 ms (1.00x) | 2.881 ms (1.00x) | 12.33 ms (1.00x) |
| `dinic` | OK | 5.506 ms (1.25x) | 1.400 ms (0.282x) | 2.158 ms (0.749x) | 9.083 ms (0.737x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## bipartite_unit

左右各 $50000$ 頂点、辺数 $250000$ の二部マッチング相当のグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 8.541 ms (1.00x) | 37.88 ms (1.00x) | 6.510 ms (1.00x) | 55.05 ms (1.00x) |
| `dinic` | OK | 24.47 ms (2.87x) | 61.30 ms (1.62x) | 7.898 ms (1.21x) | 97.55 ms (1.77x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## unit_deep_path

頂点数 $N = 100000$、辺数 $M = 200000$ で、単位容量の長いパスを含むグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 4.282 ms (1.00x) | 5.958 ms (1.00x) | 2.992 ms (1.00x) | 13.20 ms (1.00x) |
| `dinic` | OK | 12.96 ms (3.03x) | 4.791 ms (0.804x) | 3.404 ms (1.14x) | 21.26 ms (1.61x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## disconnected_max

頂点数 $N = 200000$、辺数 $M = 500000$ で、始点と終点が非連結なグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 10.28 ms (1.00x) | 17.98 ms (1.00x) | 13.40 ms (1.00x) | 41.74 ms (1.00x) |
| `dinic` | OK | 47.63 ms (4.63x) | 6.812 ms (0.379x) | 22.31 ms (1.66x) | 77.27 ms (1.85x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## grid_300x300

$300 \times 300$ の格子グラフ上で最大容量 $1000$ のフローを流すケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 4.164 ms (1.00x) | 5.225 ms (1.00x) | 2.644 ms (1.00x) | 12.32 ms (1.00x) |
| `dinic` | OK | 5.841 ms (1.40x) | 2.740 ms (0.524x) | 1.710 ms (0.647x) | 10.48 ms (0.850x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## layered_deep

多層の深いネットワークグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 3.984 ms (1.00x) | 50.60 ms (1.00x) | 2.364 ms (1.00x) | 56.92 ms (1.00x) |
| `dinic` | OK | 4.078 ms (1.02x) | 321.6 ms (6.35x) | 1.479 ms (0.626x) | 327.1 ms (5.75x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## dinic_worst_small

標準的な Dinic 法の増加パス探索回数が大きくなりやすいグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 224.2 us (1.00x) | 548.3 us (1.00x) | 103.8 us (1.00x) | 889.1 us (1.00x) |
| `dinic` | OK | 246.7 us (1.10x) | 10.73 ms (19.6x) | 74.98 us (0.722x) | 11.06 ms (12.4x) |
| `edmonds_karp` | OK | 244.3 us (1.09x) | 25.78 ms (47.0x) | 89.31 us (0.860x) | 26.15 ms (29.4x) |

## dinic_worst_large

標準的な Dinic 法の増加パス探索回数が大きくなりやすいグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 1.057 ms (1.00x) | 13.94 ms (1.00x) | 806.9 us (1.00x) | 15.79 ms (1.00x) |
| `dinic` | OK | 1.703 ms (1.61x) | 2097 ms (150x) | 631.4 us (0.782x) | 2099 ms (133x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## hlpp_worst_small

Push-Relabel 系アルゴリズムの再ラベル回数が大きくなりやすいグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 121.9 us (1.00x) | 13.25 ms (1.00x) | 111.9 us (1.00x) | 13.48 ms (1.00x) |
| `dinic` | OK | 185.6 us (1.52x) | 4.063 ms (0.307x) | 64.55 us (0.577x) | 4.325 ms (0.321x) |
| `edmonds_karp` | OK | 180.4 us (1.48x) | 15.32 ms (1.16x) | 71.56 us (0.640x) | 15.59 ms (1.16x) |

## hlpp_worst_large

Push-Relabel 系アルゴリズムの再ラベル回数が大きくなりやすいグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 4.117 ms (1.00x) | 858.4 ms (1.00x) | 3.047 ms (1.00x) | 865.7 ms (1.00x) |
| `dinic` | OK | 4.047 ms (0.983x) | 198.6 ms (0.231x) | 1.682 ms (0.552x) | 204.6 ms (0.236x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## iter_killer

頂点数 $N = 20000$、辺数 $M = 40000$ で、現在弧最適化の反復が多く発生するグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 4.259 ms (1.00x) | 5.494 ms (1.00x) | 2.855 ms (1.00x) | 12.65 ms (1.00x) |
| `dinic` | OK | 6.987 ms (1.64x) | 2.869 ms (0.522x) | 1.794 ms (0.628x) | 11.67 ms (0.922x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## push_back_killer

逆辺や容量比によって増加パスが多く発生しやすいグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 114.2 us (1.00x) | 89.16 us (1.00x) | 25.54 us (1.00x) | 231.3 us (1.00x) |
| `dinic` | OK | 155.2 us (1.36x) | 50.57 us (0.567x) | 29.01 us (1.14x) | 235.3 us (1.02x) |
| `edmonds_karp` | OK | 150.7 us (1.32x) | 4.138 ms (46.4x) | 28.47 us (1.11x) | 4.326 ms (18.7x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
