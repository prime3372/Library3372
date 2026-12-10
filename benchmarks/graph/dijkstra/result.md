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

頂点数 $N = 1500$、辺数 $M = 6000$、最大重み $10^9$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 73.38 us (1.00x) | 117.1 us (1.00x) | 191.2 us (1.00x) |
| `std_pq_only` | OK | 73.92 us (1.01x) | 93.84 us (0.801x) | 168.8 us (0.883x) |
| `linear_scan` | OK | 142.0 us (1.93x) | 1.659 ms (14.2x) | 1.811 ms (9.47x) |

## random_sparse_large

頂点数 $N = 300000$、辺数 $M = 600000$、最大重み $10^9$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.26 ms (1.00x) | 41.32 ms (1.00x) | 55.09 ms (1.00x) |
| `std_pq_only` | OK | 11.31 ms (0.923x) | 32.43 ms (0.785x) | 43.97 ms (0.798x) |
| `linear_scan` | SKIP | - | - | - |

## random_dense_large

頂点数 $N = 100000$、辺数 $M = 2000000$、最大重み $10^9$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 24.47 ms (1.00x) | 60.16 ms (1.00x) | 84.64 ms (1.00x) |
| `std_pq_only` | OK | 26.33 ms (1.08x) | 68.87 ms (1.14x) | 95.20 ms (1.12x) |
| `linear_scan` | SKIP | - | - | - |

## random_zero_one

頂点数 $N = 300000$、辺数 $M = 1200000$、最大重み $1$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 21.94 ms (1.00x) | 36.39 ms (1.00x) | 58.32 ms (1.00x) |
| `std_pq_only` | OK | 21.84 ms (0.996x) | 72.04 ms (1.98x) | 94.53 ms (1.62x) |
| `linear_scan` | SKIP | - | - | - |

## random_small_weight_16

頂点数 $N = 300000$、辺数 $M = 1200000$、最大重み $16$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 23.46 ms (1.00x) | 47.68 ms (1.00x) | 71.15 ms (1.00x) |
| `std_pq_only` | OK | 21.41 ms (0.912x) | 69.49 ms (1.46x) | 91.88 ms (1.29x) |
| `linear_scan` | SKIP | - | - | - |

## random_small_weight_200

頂点数 $N = 300000$、辺数 $M = 1200000$、最大重み $200$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 21.11 ms (1.00x) | 17.69 ms (1.00x) | 38.87 ms (1.00x) |
| `std_pq_only` | OK | 22.05 ms (1.04x) | 17.09 ms (0.966x) | 38.79 ms (0.998x) |
| `linear_scan` | SKIP | - | - | - |

## grid_700x700

$700 \times 700$ の格子グラフ上で最大重み $10^6$ の最短経路を求めるケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 27.56 ms (1.00x) | 60.44 ms (1.00x) | 89.21 ms (1.00x) |
| `std_pq_only` | OK | 25.63 ms (0.930x) | 56.82 ms (0.940x) | 82.00 ms (0.919x) |
| `linear_scan` | SKIP | - | - | - |

## grid_700x700_small_w

$700 \times 700$ の格子グラフ上で最大重み $16$ の最短経路を求めるケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.33 ms (1.00x) | 43.52 ms (1.00x) | 68.61 ms (1.00x) |
| `std_pq_only` | OK | 26.45 ms (1.04x) | 54.08 ms (1.24x) | 80.18 ms (1.17x) |
| `linear_scan` | SKIP | - | - | - |

## heap_worst

頂点数 $N = 100000$、辺数 $M = 1500000$ で、優先度付きキューの更新回数が多くなるケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 22.88 ms (1.00x) | 41.27 ms (1.00x) | 65.87 ms (1.00x) |
| `std_pq_only` | OK | 22.54 ms (0.985x) | 101.5 ms (2.46x) | 124.0 ms (1.88x) |
| `linear_scan` | SKIP | - | - | - |

## dial_worst

頂点数 $N = 300000$ で、最大辺重み $8$ に対して距離幅が大きくなりやすいケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.463 ms (1.00x) | 7.865 ms (1.00x) | 13.28 ms (1.00x) |
| `std_pq_only` | OK | 5.454 ms (0.998x) | 5.445 ms (0.692x) | 10.93 ms (0.824x) |
| `linear_scan` | SKIP | - | - | - |

## unreachable_dense

頂点数 $N = 300000$、辺数 $M = 2000000$ で、始点から到達不能な頂点が多い密グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.50 ms (1.00x) | 30.66 ms (1.00x) | 58.23 ms (1.00x) |
| `std_pq_only` | OK | 26.02 ms (0.982x) | 30.47 ms (0.994x) | 55.74 ms (0.957x) |
| `linear_scan` | SKIP | - | - | - |

## dial_long_scan

頂点数 $N = 30000$、辺数 $M = 2000000$ で、重みが大きい少数の辺によってバケット探索が長くなりやすいケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.64 ms (1.00x) | 30.32 ms (1.00x) | 57.70 ms (1.00x) |
| `std_pq_only` | OK | 27.16 ms (1.02x) | 33.59 ms (1.11x) | 60.75 ms (1.05x) |
| `linear_scan` | SKIP | - | - | - |

## stale_pop_killer

古い距離エントリが優先度付きキューに大量に残るように構成されたケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.41 ms (1.00x) | 45.57 ms (1.00x) | 70.21 ms (1.00x) |
| `std_pq_only` | OK | 25.26 ms (0.994x) | 79.69 ms (1.75x) | 104.7 ms (1.49x) |
| `linear_scan` | SKIP | - | - | - |

## max_heap_killer

最大ヒープ系や特定のヒープ操作に対して更新が多く発生するように構成されたケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.30 us (1.00x) | 4.34 us (1.00x) | 6.70 us (1.00x) |
| `std_pq_only` | OK | 2.10 us (0.913x) | 3.17 us (0.730x) | 5.35 us (0.798x) |
| `linear_scan` | OK | 2.73 us (1.19x) | 3.16 us (0.729x) | 5.94 us (0.887x) |

## spfa_killer

頂点数 $N = 80000$ で、SPFA が最悪時間計算量に陥りやすい構造を持つグラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.645 ms (1.00x) | 29.85 ms (1.00x) | 36.32 ms (1.00x) |
| `std_pq_only` | OK | 6.649 ms (1.00x) | 24.91 ms (0.834x) | 31.54 ms (0.868x) |
| `linear_scan` | SKIP | - | - | - |

## large_dist_radix

頂点数 $N = 450000$、辺数 $M = 1400000$ で、最短距離が極めて大きくなるコーナーケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 22.64 ms (1.00x) | 120.9 ms (1.00x) | 145.7 ms (1.00x) |
| `std_pq_only` | OK | 24.68 ms (1.09x) | 87.17 ms (0.721x) | 111.9 ms (0.768x) |
| `linear_scan` | SKIP | - | - | - |

## zero_one_corner

頂点数 $N = 4000$、辺数 $M = 10000$ の 0-1 重みに関するコーナーケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 171.5 us (1.00x) | 154.9 us (1.00x) | 327.7 us (1.00x) |
| `std_pq_only` | OK | 172.0 us (1.00x) | 236.3 us (1.52x) | 413.8 us (1.26x) |
| `linear_scan` | OK | 277.6 us (1.62x) | 10.66 ms (68.8x) | 10.94 ms (33.4x) |

## dial_corner

頂点数 $N = 4000$、辺数 $M = 400000$ で、小重み最適化に対するコーナーケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.602 ms (1.00x) | 4.520 ms (1.00x) | 10.93 ms (1.00x) |
| `std_pq_only` | OK | 6.651 ms (1.01x) | 5.173 ms (1.14x) | 11.87 ms (1.09x) |
| `linear_scan` | OK | 5.544 ms (0.840x) | 13.58 ms (3.00x) | 19.09 ms (1.75x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
