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
| `library3372` | OK | 72.48 us (1.00x) | 117.4 us (1.00x) | 191.6 us (1.00x) |
| `std_pq_only` | OK | 73.96 us (1.02x) | 93.60 us (0.797x) | 169.4 us (0.884x) |
| `linear_scan` | OK | 142.9 us (1.97x) | 1.640 ms (14.0x) | 1.785 ms (9.31x) |

## random_sparse_large

頂点数 $N = 300000$、辺数 $M = 600000$、最大重み 1000000000 のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.22 ms (1.00x) | 40.25 ms (1.00x) | 51.47 ms (1.00x) |
| `std_pq_only` | OK | 11.77 ms (1.05x) | 33.02 ms (0.820x) | 45.57 ms (0.885x) |
| `linear_scan` | SKIP | - | - | - |

## random_dense_large

頂点数 $N = 100000$、辺数 $M = 2000000$、最大重み 1000000000 のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.62 ms (1.00x) | 57.20 ms (1.00x) | 83.82 ms (1.00x) |
| `std_pq_only` | OK | 27.78 ms (1.04x) | 66.44 ms (1.16x) | 94.42 ms (1.13x) |
| `linear_scan` | SKIP | - | - | - |

## random_zero_one

頂点数 $N = 300000$、辺数 $M = 1200000$、最大重み 1 のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 24.04 ms (1.00x) | 36.18 ms (1.00x) | 61.11 ms (1.00x) |
| `std_pq_only` | OK | 21.79 ms (0.907x) | 68.95 ms (1.91x) | 92.81 ms (1.52x) |
| `linear_scan` | SKIP | - | - | - |

## random_small_weight_16

頂点数 $N = 300000$、辺数 $M = 1200000$、最大重み 16 のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 23.18 ms (1.00x) | 43.39 ms (1.00x) | 66.33 ms (1.00x) |
| `std_pq_only` | OK | 22.32 ms (0.963x) | 73.56 ms (1.70x) | 96.92 ms (1.46x) |
| `linear_scan` | SKIP | - | - | - |

## random_small_weight_200

頂点数 $N = 300000$、辺数 $M = 1200000$、最大重み 200 のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 21.67 ms (1.00x) | 17.48 ms (1.00x) | 38.90 ms (1.00x) |
| `std_pq_only` | OK | 21.44 ms (0.989x) | 17.12 ms (0.980x) | 38.36 ms (0.986x) |
| `linear_scan` | SKIP | - | - | - |

## grid_700x700

$700 \times 700$ の格子グラフ上で最大重み 1000000 の最短経路を求めるケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.00 ms (1.00x) | 61.67 ms (1.00x) | 86.55 ms (1.00x) |
| `std_pq_only` | OK | 25.52 ms (1.02x) | 53.36 ms (0.865x) | 78.88 ms (0.911x) |
| `linear_scan` | SKIP | - | - | - |

## grid_700x700_small_w

$700 \times 700$ の格子グラフ上で最大重み 16 の最短経路を求めるケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 24.99 ms (1.00x) | 41.31 ms (1.00x) | 66.25 ms (1.00x) |
| `std_pq_only` | OK | 27.60 ms (1.10x) | 61.48 ms (1.49x) | 89.09 ms (1.34x) |
| `linear_scan` | SKIP | - | - | - |

## heap_worst

頂点数 $N = 100000$、辺数 $M = 1500000$ で、優先度付きキューの更新回数が多くなるケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 23.93 ms (1.00x) | 40.42 ms (1.00x) | 62.91 ms (1.00x) |
| `std_pq_only` | OK | 22.73 ms (0.950x) | 99.66 ms (2.47x) | 122.1 ms (1.94x) |
| `linear_scan` | SKIP | - | - | - |

## dial_worst

頂点数 $N = 300000$ で、最大辺重み 2000 に対して距離幅が大きくなりやすいケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.681 ms (1.00x) | 9.724 ms (1.00x) | 15.41 ms (1.00x) |
| `std_pq_only` | OK | 5.637 ms (0.992x) | 5.697 ms (0.586x) | 11.26 ms (0.731x) |
| `linear_scan` | SKIP | - | - | - |

## unreachable_dense

頂点数 $N = 300000$、辺数 $M = 2000000$ で、始点から到達不能な頂点が多い密グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.56 ms (1.00x) | 29.89 ms (1.00x) | 55.94 ms (1.00x) |
| `std_pq_only` | OK | 25.72 ms (1.01x) | 29.95 ms (1.00x) | 56.23 ms (1.01x) |
| `linear_scan` | SKIP | - | - | - |

## dial_long_scan

頂点数 $N = 30000$、辺数 $M = 2000000$ で、重みが大きい少数の辺によってバケット探索が長くなりやすいケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.78 ms (1.00x) | 30.38 ms (1.00x) | 56.06 ms (1.00x) |
| `std_pq_only` | OK | 26.40 ms (1.02x) | 31.63 ms (1.04x) | 58.03 ms (1.04x) |
| `linear_scan` | SKIP | - | - | - |

## stale_pop_killer

古い距離エントリが優先度付きキューに大量に残るように構成されたケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 23.12 ms (1.00x) | 44.26 ms (1.00x) | 67.35 ms (1.00x) |
| `std_pq_only` | OK | 24.74 ms (1.07x) | 76.58 ms (1.73x) | 101.7 ms (1.51x) |
| `linear_scan` | SKIP | - | - | - |

## max_heap_killer

最大ヒープ系や特定のヒープ操作に対して更新が多く発生するように構成されたケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.24 us (1.00x) | 4.37 us (1.00x) | 6.59 us (1.00x) |
| `std_pq_only` | OK | 2.17 us (0.968x) | 3.17 us (0.727x) | 5.41 us (0.821x) |
| `linear_scan` | OK | 2.70 us (1.21x) | 3.13 us (0.716x) | 5.90 us (0.895x) |

## spfa_killer

頂点数 $N = 80000$ で、SPFA が最悪時間計算量に陥りやすい構造を持つグラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.897 ms (1.00x) | 28.12 ms (1.00x) | 34.77 ms (1.00x) |
| `std_pq_only` | OK | 6.915 ms (1.00x) | 25.39 ms (0.903x) | 32.49 ms (0.935x) |
| `linear_scan` | SKIP | - | - | - |

## large_dist_radix

頂点数 $N = 450000$、辺数 $M = 1400000$ で、最短距離が極めて大きくなるコーナーケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 22.37 ms (1.00x) | 121.7 ms (1.00x) | 144.1 ms (1.00x) |
| `std_pq_only` | OK | 23.89 ms (1.07x) | 85.39 ms (0.701x) | 107.4 ms (0.746x) |
| `linear_scan` | SKIP | - | - | - |

## zero_one_corner

頂点数 $N = 4000$、辺数 $M = 10000$ の 0-1 重みに関するコーナーケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 160.9 us (1.00x) | 148.6 us (1.00x) | 310.0 us (1.00x) |
| `std_pq_only` | OK | 164.0 us (1.02x) | 229.3 us (1.54x) | 394.5 us (1.27x) |
| `linear_scan` | OK | 269.0 us (1.67x) | 10.58 ms (71.2x) | 10.85 ms (35.0x) |

## dial_corner

頂点数 $N = 4000$、辺数 $M = 400000$ で、小重み最適化に対するコーナーケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.217 ms (1.00x) | 4.260 ms (1.00x) | 10.57 ms (1.00x) |
| `std_pq_only` | OK | 6.340 ms (1.02x) | 4.844 ms (1.14x) | 11.23 ms (1.06x) |
| `linear_scan` | OK | 5.130 ms (0.825x) | 12.88 ms (3.02x) | 18.10 ms (1.71x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
