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

頂点数 $N = 500$、辺数 $M = 3000$、最大容量 $10^6$ のランダムな容量付き有向グラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 38.12 us (1.00x) | 77.62 us (1.00x) | 49.16 us (1.00x) | 166.5 us (1.00x) |
| `dinic` | OK | 121.2 us (3.18x) | 48.05 us (0.619x) | 46.35 us (0.943x) | 217.7 us (1.31x) |
| `edmonds_karp` | OK | 119.3 us (3.13x) | 57.56 us (0.742x) | 48.20 us (0.981x) | 226.8 us (1.36x) |

## random_sparse

頂点数 $N = 20000$、辺数 $M = 10^5$、最大容量 $10^6$ のランダムな容量付き有向グラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 1.522 ms (1.00x) | 3.802 ms (1.00x) | 1.085 ms (1.00x) | 6.532 ms (1.00x) |
| `dinic` | OK | 5.285 ms (3.47x) | 2.228 ms (0.586x) | 1.209 ms (1.11x) | 8.759 ms (1.34x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## random_dense

頂点数 $N = 2000$、辺数 $M = 2 \times 10^5$、最大容量 $10^6$ のランダムな容量付き有向グラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 3.218 ms (1.00x) | 4.433 ms (1.00x) | 2.132 ms (1.00x) | 9.833 ms (1.00x) |
| `dinic` | OK | 6.072 ms (1.89x) | 1.460 ms (0.329x) | 2.462 ms (1.15x) | 10.36 ms (1.05x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## bipartite_unit

頂点数 $N = 100002$、辺数 $M = 350000$ の左右各 $50000$ 頂点の二部マッチング相当のグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 6.146 ms (1.00x) | 36.71 ms (1.00x) | 3.649 ms (1.00x) | 46.65 ms (1.00x) |
| `dinic` | OK | 24.00 ms (3.91x) | 64.30 ms (1.75x) | 7.153 ms (1.96x) | 95.52 ms (2.05x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## unit_deep_path

頂点数 $N = 10^5$、辺数 $M = 2 \times 10^5$ で、単位容量の長いパスを含むグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 3.207 ms (1.00x) | 5.780 ms (1.00x) | 2.221 ms (1.00x) | 11.95 ms (1.00x) |
| `dinic` | OK | 13.21 ms (4.12x) | 4.786 ms (0.828x) | 3.397 ms (1.53x) | 21.79 ms (1.82x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## disconnected_max

頂点数 $N = 2 \times 10^5$、辺数 $M = 5 \times 10^5$ で、始点と終点が非連結なグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 6.819 ms (1.00x) | 15.46 ms (1.00x) | 13.44 ms (1.00x) | 36.72 ms (1.00x) |
| `dinic` | OK | 55.02 ms (8.07x) | 7.154 ms (0.463x) | 23.75 ms (1.77x) | 85.63 ms (2.33x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## grid_300x300

頂点数 $N = 90000$、辺数 $M = 179400$ の $300 \times 300$ 格子グラフ上で最大容量 $1000$ のフローを流すケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.971 ms (1.00x) | 4.960 ms (1.00x) | 1.816 ms (1.00x) | 9.953 ms (1.00x) |
| `dinic` | OK | 6.585 ms (2.22x) | 3.601 ms (0.726x) | 1.784 ms (0.982x) | 12.33 ms (1.24x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## layered_deep

頂点数 $N = 40002$、辺数 $M = 159992$ の多層の深いネットワークグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.846 ms (1.00x) | 57.08 ms (1.00x) | 1.625 ms (1.00x) | 61.55 ms (1.00x) |
| `dinic` | OK | 4.039 ms (1.42x) | 340.9 ms (5.97x) | 1.530 ms (0.941x) | 346.4 ms (5.63x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## dinic_worst_small

頂点数 $N = 302$、辺数 $M = 9399$ で、標準的な Dinic 法の増加パス探索回数が大きくなりやすいグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 175.6 us (1.00x) | 572.3 us (1.00x) | 83.64 us (1.00x) | 840.8 us (1.00x) |
| `dinic` | OK | 262.4 us (1.49x) | 11.18 ms (19.5x) | 90.36 us (1.08x) | 11.57 ms (13.8x) |
| `edmonds_karp` | OK | 264.5 us (1.51x) | 27.25 ms (47.6x) | 107.2 us (1.28x) | 27.62 ms (32.8x) |

## dinic_worst_large

頂点数 $N = 7502$、辺数 $M = 59999$ で、標準的な Dinic 法の増加パス探索回数が大きくなりやすいグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 729.0 us (1.00x) | 14.22 ms (1.00x) | 587.5 us (1.00x) | 15.61 ms (1.00x) |
| `dinic` | OK | 1.766 ms (2.42x) | 2190 ms (154x) | 620.7 us (1.06x) | 2192 ms (140x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## hlpp_worst_small

頂点数 $N = 612$、辺数 $M = 7874$ で、Push-Relabel 系アルゴリズムの再ラベル回数が大きくなりやすいグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 72.15 us (1.00x) | 13.09 ms (1.00x) | 93.58 us (1.00x) | 13.25 ms (1.00x) |
| `dinic` | OK | 196.8 us (2.73x) | 4.138 ms (0.316x) | 59.12 us (0.632x) | 4.388 ms (0.331x) |
| `edmonds_karp` | OK | 181.3 us (2.51x) | 15.04 ms (1.15x) | 66.01 us (0.705x) | 15.28 ms (1.15x) |

## hlpp_worst_large

頂点数 $N = 2092$、辺数 $M = 155359$ で、Push-Relabel 系アルゴリズムの再ラベル回数が大きくなりやすいグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.845 ms (1.00x) | 877.0 ms (1.00x) | 1.890 ms (1.00x) | 882.5 ms (1.00x) |
| `dinic` | OK | 4.133 ms (1.45x) | 208.5 ms (0.238x) | 2.063 ms (1.09x) | 214.6 ms (0.243x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## iter_killer

頂点数 $N = 100005$、辺数 $M = 200002$ で、現在弧最適化の反復が多く発生するグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 2.914 ms (1.00x) | 4.992 ms (1.00x) | 1.979 ms (1.00x) | 9.844 ms (1.00x) |
| `dinic` | OK | 7.199 ms (2.47x) | 3.057 ms (0.612x) | 1.940 ms (0.980x) | 12.55 ms (1.28x) |
| `edmonds_karp` | SKIP | - | - | - | - |

## push_back_killer

頂点数 $N = 2402$、辺数 $M = 5200$ で、逆辺や容量比によって増加パスが多く発生しやすいグラフのケースです。

| solution | status | build | flow | post | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 79.35 us (1.00x) | 86.17 us (1.00x) | 21.55 us (1.00x) | 189.3 us (1.00x) |
| `dinic` | OK | 164.9 us (2.08x) | 52.02 us (0.604x) | 30.14 us (1.40x) | 248.9 us (1.31x) |
| `edmonds_karp` | OK | 157.5 us (1.99x) | 4.243 ms (49.2x) | 30.01 us (1.39x) | 4.447 ms (23.5x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
