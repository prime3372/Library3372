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
| `library3372` | OK | 73.41 us (1.00x) | 74.06 us (1.00x) | 148.5 us (1.00x) |
| `std_pq_only` | OK | 76.80 us (1.05x) | 94.32 us (1.27x) | 174.1 us (1.17x) |
| `linear_scan` | OK | 145.9 us (1.99x) | 1.649 ms (22.3x) | 1.802 ms (12.1x) |

## random_sparse_large

頂点数 $N = 300000$、辺数 $M = 600000$、最大重み $10^9$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.92 ms (1.00x) | 32.26 ms (1.00x) | 44.18 ms (1.00x) |
| `std_pq_only` | OK | 11.83 ms (0.992x) | 34.85 ms (1.08x) | 46.68 ms (1.06x) |
| `linear_scan` | SKIP | - | - | - |

## random_dense_large

頂点数 $N = 100000$、辺数 $M = 2000000$、最大重み $10^9$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.65 ms (1.00x) | 51.09 ms (1.00x) | 76.63 ms (1.00x) |
| `std_pq_only` | OK | 27.32 ms (1.07x) | 67.05 ms (1.31x) | 94.37 ms (1.23x) |
| `linear_scan` | SKIP | - | - | - |

## random_zero_one

頂点数 $N = 300000$、辺数 $M = 1200000$、最大重み $1$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 21.90 ms (1.00x) | 34.63 ms (1.00x) | 56.52 ms (1.00x) |
| `std_pq_only` | OK | 24.12 ms (1.10x) | 81.23 ms (2.35x) | 105.5 ms (1.87x) |
| `linear_scan` | SKIP | - | - | - |

## random_small_weight_16

頂点数 $N = 300000$、辺数 $M = 1200000$、最大重み $16$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.80 ms (1.00x) | 51.24 ms (1.00x) | 81.44 ms (1.00x) |
| `std_pq_only` | OK | 22.45 ms (0.870x) | 80.24 ms (1.57x) | 102.3 ms (1.26x) |
| `linear_scan` | SKIP | - | - | - |

## random_small_weight_200

頂点数 $N = 300000$、辺数 $M = 1200000$、最大重み $200$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 23.86 ms (1.00x) | 16.62 ms (1.00x) | 40.66 ms (1.00x) |
| `std_pq_only` | OK | 23.05 ms (0.966x) | 19.31 ms (1.16x) | 42.84 ms (1.05x) |
| `linear_scan` | SKIP | - | - | - |

## grid_700x700

$700 \times 700$ の格子グラフ上で最大重み $10^6$ の最短経路を求めるケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 30.41 ms (1.00x) | 56.91 ms (1.00x) | 87.52 ms (1.00x) |
| `std_pq_only` | OK | 29.29 ms (0.963x) | 57.11 ms (1.00x) | 86.84 ms (0.992x) |
| `linear_scan` | SKIP | - | - | - |

## grid_700x700_small_w

$700 \times 700$ の格子グラフ上で最大重み $16$ の最短経路を求めるケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 29.37 ms (1.00x) | 39.26 ms (1.00x) | 68.34 ms (1.00x) |
| `std_pq_only` | OK | 26.14 ms (0.890x) | 54.75 ms (1.39x) | 80.89 ms (1.18x) |
| `linear_scan` | SKIP | - | - | - |

## heap_worst

頂点数 $N = 100000$、辺数 $M = 1500000$ で、優先度付きキューの更新回数が多くなるケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 24.99 ms (1.00x) | 38.28 ms (1.00x) | 62.93 ms (1.00x) |
| `std_pq_only` | OK | 24.17 ms (0.967x) | 101.8 ms (2.66x) | 125.4 ms (1.99x) |
| `linear_scan` | SKIP | - | - | - |

## dial_worst

頂点数 $N = 300000$ で、最大辺重み $8$ に対して距離幅が大きくなりやすいケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.603 ms (1.00x) | 5.426 ms (1.00x) | 11.04 ms (1.00x) |
| `std_pq_only` | OK | 5.603 ms (1.000x) | 5.444 ms (1.00x) | 11.27 ms (1.02x) |
| `linear_scan` | SKIP | - | - | - |

## unreachable_dense

頂点数 $N = 300000$、辺数 $M = 2000000$ で、始点から到達不能な頂点が多い密グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 27.22 ms (1.00x) | 28.17 ms (1.00x) | 54.66 ms (1.00x) |
| `std_pq_only` | OK | 25.92 ms (0.952x) | 31.00 ms (1.10x) | 58.14 ms (1.06x) |
| `linear_scan` | SKIP | - | - | - |

## dial_long_scan

頂点数 $N = 30000$、辺数 $M = 2000000$ で、重みが大きい少数の辺によってバケット探索が長くなりやすいケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.85 ms (1.00x) | 28.02 ms (1.00x) | 54.89 ms (1.00x) |
| `std_pq_only` | OK | 25.49 ms (0.949x) | 34.86 ms (1.24x) | 60.51 ms (1.10x) |
| `linear_scan` | SKIP | - | - | - |

## stale_pop_killer

古い距離エントリが優先度付きキューに大量に残るように構成されたケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.86 ms (1.00x) | 45.85 ms (1.00x) | 71.68 ms (1.00x) |
| `std_pq_only` | OK | 23.13 ms (0.894x) | 82.38 ms (1.80x) | 108.2 ms (1.51x) |
| `linear_scan` | SKIP | - | - | - |

## max_heap_killer

最大ヒープ系や特定のヒープ操作に対して更新が多く発生するように構成されたケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.16 us (1.00x) | 3.36 us (1.00x) | 5.50 us (1.00x) |
| `std_pq_only` | OK | 2.02 us (0.934x) | 3.06 us (0.911x) | 5.14 us (0.936x) |
| `linear_scan` | OK | 2.56 us (1.19x) | 3.05 us (0.907x) | 5.62 us (1.02x) |

## spfa_killer

頂点数 $N = 80000$ で、SPFA が最悪時間計算量に陥りやすい構造を持つグラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.697 ms (1.00x) | 19.13 ms (1.00x) | 25.83 ms (1.00x) |
| `std_pq_only` | OK | 7.284 ms (1.09x) | 25.23 ms (1.32x) | 32.51 ms (1.26x) |
| `linear_scan` | SKIP | - | - | - |

## large_dist_radix

頂点数 $N = 450000$、辺数 $M = 1400000$ で、最短距離が極めて大きくなるコーナーケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.06 ms (1.00x) | 86.05 ms (1.00x) | 108.3 ms (1.00x) |
| `std_pq_only` | OK | 23.66 ms (0.944x) | 84.10 ms (0.977x) | 109.4 ms (1.01x) |
| `linear_scan` | SKIP | - | - | - |

## zero_one_corner

頂点数 $N = 4000$、辺数 $M = 10000$ の 0-1 重みに関するコーナーケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 164.5 us (1.00x) | 138.6 us (1.00x) | 304.4 us (1.00x) |
| `std_pq_only` | OK | 170.8 us (1.04x) | 231.6 us (1.67x) | 406.6 us (1.34x) |
| `linear_scan` | OK | 277.1 us (1.68x) | 10.79 ms (77.8x) | 11.08 ms (36.4x) |

## dial_corner

頂点数 $N = 4000$、辺数 $M = 400000$ で、小重み最適化に対するコーナーケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.156 ms (1.00x) | 3.817 ms (1.00x) | 9.984 ms (1.00x) |
| `std_pq_only` | OK | 5.994 ms (0.974x) | 4.719 ms (1.24x) | 10.76 ms (1.08x) |
| `linear_scan` | OK | 4.911 ms (0.798x) | 12.58 ms (3.30x) | 17.54 ms (1.76x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
