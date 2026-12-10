# dijkstra

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::Dijkstra` による実装です。 |
| `std_pq_only` | `std::priority_queue` のみを用いる通常の Dijkstra 法の実装です。 |
| `linear_scan` | 優先度付きキューを使わず未確定頂点を線形探索する $O(N^2)$ 時間の実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `build` | グラフへの辺の追加と構築時間です。 |
| `solve` | 最短経路の計算時間です。 |
| `total` | 構築と最短経路計算を含めた全体の実行時間です。 |

## random_small

頂点数 $N = 1500$、辺数 $M = 6000$、最大重み 1000000000 のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 73.09 us (1.00x) | 117.0 us (1.00x) | 189.8 us (1.00x) |
| `std_pq_only` | OK | 74.63 us (1.02x) | 93.73 us (0.801x) | 168.7 us (0.889x) |
| `linear_scan` | OK | 143.0 us (1.96x) | 1.649 ms (14.1x) | 1.800 ms (9.48x) |

## random_sparse_large

頂点数 $N = 300000$、辺数 $M = 600000$、最大重み 1000000000 のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.87 ms (1.00x) | 39.74 ms (1.00x) | 52.05 ms (1.00x) |
| `std_pq_only` | OK | 11.41 ms (0.962x) | 33.36 ms (0.839x) | 45.68 ms (0.878x) |
| `linear_scan` | SKIP | - | - | - |

## random_dense_large

頂点数 $N = 100000$、辺数 $M = 2000000$、最大重み 1000000000 のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 27.57 ms (1.00x) | 57.89 ms (1.00x) | 85.46 ms (1.00x) |
| `std_pq_only` | OK | 26.33 ms (0.955x) | 67.30 ms (1.16x) | 94.79 ms (1.11x) |
| `linear_scan` | SKIP | - | - | - |

## random_zero_one

頂点数 $N = 300000$、辺数 $M = 1200000$、最大重み 1 のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 21.33 ms (1.00x) | 36.18 ms (1.00x) | 57.51 ms (1.00x) |
| `std_pq_only` | OK | 21.40 ms (1.00x) | 72.64 ms (2.01x) | 94.43 ms (1.64x) |
| `linear_scan` | SKIP | - | - | - |

## random_small_weight_16

頂点数 $N = 300000$、辺数 $M = 1200000$、最大重み 16 のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 23.31 ms (1.00x) | 44.22 ms (1.00x) | 67.43 ms (1.00x) |
| `std_pq_only` | OK | 22.13 ms (0.949x) | 72.25 ms (1.63x) | 96.81 ms (1.44x) |
| `linear_scan` | SKIP | - | - | - |

## random_small_weight_200

頂点数 $N = 300000$、辺数 $M = 1200000$、最大重み 200 のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 21.12 ms (1.00x) | 17.30 ms (1.00x) | 38.49 ms (1.00x) |
| `std_pq_only` | OK | 20.98 ms (0.993x) | 17.15 ms (0.991x) | 37.95 ms (0.986x) |
| `linear_scan` | SKIP | - | - | - |

## grid_700x700

$700 \times 700$ の格子グラフ上で最大重み 1000000 の最短経路を求めるケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.32 ms (1.00x) | 59.63 ms (1.00x) | 86.72 ms (1.00x) |
| `std_pq_only` | OK | 25.43 ms (1.00x) | 57.18 ms (0.959x) | 82.46 ms (0.951x) |
| `linear_scan` | SKIP | - | - | - |

## grid_700x700_small_w

$700 \times 700$ の格子グラフ上で最大重み 16 の最短経路を求めるケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.25 ms (1.00x) | 40.38 ms (1.00x) | 65.63 ms (1.00x) |
| `std_pq_only` | OK | 25.10 ms (0.994x) | 52.49 ms (1.30x) | 77.78 ms (1.19x) |
| `linear_scan` | SKIP | - | - | - |

## heap_worst

頂点数 $N = 100000$、辺数 $M = 1500000$ で、優先度付きキューの更新回数が多くなるケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 23.63 ms (1.00x) | 41.06 ms (1.00x) | 66.46 ms (1.00x) |
| `std_pq_only` | OK | 23.90 ms (1.01x) | 101.7 ms (2.48x) | 125.6 ms (1.89x) |
| `linear_scan` | SKIP | - | - | - |

## dial_worst

頂点数 $N = 300000$ で、最大辺重み 8 に対して距離幅が大きくなりやすいケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.611 ms (1.00x) | 8.128 ms (1.00x) | 13.68 ms (1.00x) |
| `std_pq_only` | OK | 5.708 ms (1.02x) | 5.496 ms (0.676x) | 11.18 ms (0.818x) |
| `linear_scan` | SKIP | - | - | - |

## unreachable_dense

頂点数 $N = 300000$、辺数 $M = 2000000$ で、始点から到達不能な頂点が多い密グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.70 ms (1.00x) | 33.39 ms (1.00x) | 59.72 ms (1.00x) |
| `std_pq_only` | OK | 26.12 ms (1.02x) | 31.92 ms (0.956x) | 58.68 ms (0.983x) |
| `linear_scan` | SKIP | - | - | - |

## dial_long_scan

頂点数 $N = 30000$、辺数 $M = 2000000$ で、重みが大きい少数の辺によってバケット探索が長くなりやすいケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 27.52 ms (1.00x) | 33.99 ms (1.00x) | 60.36 ms (1.00x) |
| `std_pq_only` | OK | 27.24 ms (0.990x) | 34.86 ms (1.03x) | 62.11 ms (1.03x) |
| `linear_scan` | SKIP | - | - | - |

## stale_pop_killer

古い距離エントリが優先度付きキューに大量に残るように構成されたケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 24.30 ms (1.00x) | 48.42 ms (1.00x) | 72.75 ms (1.00x) |
| `std_pq_only` | OK | 26.91 ms (1.11x) | 83.45 ms (1.72x) | 109.2 ms (1.50x) |
| `linear_scan` | SKIP | - | - | - |

## max_heap_killer

最大ヒープ系や特定のヒープ操作に対して更新が多く発生するように構成されたケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.38 us (1.00x) | 4.40 us (1.00x) | 6.89 us (1.00x) |
| `std_pq_only` | OK | 2.22 us (0.932x) | 3.29 us (0.748x) | 5.65 us (0.820x) |
| `linear_scan` | OK | 2.79 us (1.18x) | 3.11 us (0.708x) | 5.94 us (0.862x) |

## spfa_killer

頂点数 $N = 80000$ で、SPFA が最悪時間計算量に陥りやすい構造を持つグラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.828 ms (1.00x) | 30.34 ms (1.00x) | 36.88 ms (1.00x) |
| `std_pq_only` | OK | 6.590 ms (0.965x) | 25.04 ms (0.825x) | 31.60 ms (0.857x) |
| `linear_scan` | SKIP | - | - | - |

## large_dist_radix

頂点数 $N = 450000$、辺数 $M = 1400000$ で、最短距離が極めて大きくなるコーナーケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.74 ms (1.00x) | 128.1 ms (1.00x) | 158.6 ms (1.00x) |
| `std_pq_only` | OK | 23.51 ms (0.913x) | 83.72 ms (0.654x) | 107.2 ms (0.676x) |
| `linear_scan` | SKIP | - | - | - |

## zero_one_corner

頂点数 $N = 4000$、辺数 $M = 10000$ の 0-1 重みに関するコーナーケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 155.5 us (1.00x) | 147.4 us (1.00x) | 307.2 us (1.00x) |
| `std_pq_only` | OK | 161.5 us (1.04x) | 229.4 us (1.56x) | 392.3 us (1.28x) |
| `linear_scan` | OK | 265.5 us (1.71x) | 10.70 ms (72.6x) | 10.98 ms (35.7x) |

## dial_corner

頂点数 $N = 4000$、辺数 $M = 400000$ で、小重み最適化に対するコーナーケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 13.17 ms (1.00x) | 8.906 ms (1.00x) | 21.88 ms (1.00x) |
| `std_pq_only` | OK | 12.13 ms (0.921x) | 10.30 ms (1.16x) | 22.98 ms (1.05x) |
| `linear_scan` | OK | 10.81 ms (0.821x) | 28.54 ms (3.20x) | 38.13 ms (1.74x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
