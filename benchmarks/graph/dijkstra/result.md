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
| `library3372` | OK | 75.00 us (1.00x) | 70.88 us (1.00x) | 147.3 us (1.00x) |
| `std_pq_only` | OK | 76.87 us (1.03x) | 89.72 us (1.27x) | 168.6 us (1.14x) |
| `linear_scan` | OK | 141.3 us (1.88x) | 1.570 ms (22.1x) | 1.719 ms (11.7x) |

## random_sparse_large

頂点数 $N = 3 \times 10^5$、辺数 $M = 6 \times 10^5$、最大重み $10^9$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 14.47 ms (1.00x) | 50.00 ms (1.00x) | 67.31 ms (1.00x) |
| `std_pq_only` | OK | 14.56 ms (1.01x) | 49.09 ms (0.982x) | 66.65 ms (0.990x) |
| `linear_scan` | SKIP | - | - | - |

## random_dense_large

頂点数 $N = 10^5$、辺数 $M = 2 \times 10^6$、最大重み $10^9$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 28.04 ms (1.00x) | 49.82 ms (1.00x) | 77.86 ms (1.00x) |
| `std_pq_only` | OK | 26.12 ms (0.931x) | 69.55 ms (1.40x) | 95.64 ms (1.23x) |
| `linear_scan` | SKIP | - | - | - |

## random_zero_one

頂点数 $N = 3 \times 10^5$、辺数 $M = 1200000$、最大重み $1$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.77 ms (1.00x) | 42.15 ms (1.00x) | 68.99 ms (1.00x) |
| `std_pq_only` | OK | 32.31 ms (1.21x) | 107.0 ms (2.54x) | 140.6 ms (2.04x) |
| `linear_scan` | SKIP | - | - | - |

## random_small_weight_16

頂点数 $N = 3 \times 10^5$、辺数 $M = 1200000$、最大重み $16$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.55 ms (1.00x) | 46.34 ms (1.00x) | 71.90 ms (1.00x) |
| `std_pq_only` | OK | 29.06 ms (1.14x) | 97.17 ms (2.10x) | 128.3 ms (1.78x) |
| `linear_scan` | SKIP | - | - | - |

## random_small_weight_200

頂点数 $N = 3 \times 10^5$、辺数 $M = 1200000$、最大重み $200$ のランダムな有向グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 29.96 ms (1.00x) | 22.37 ms (1.00x) | 52.33 ms (1.00x) |
| `std_pq_only` | OK | 33.00 ms (1.10x) | 21.46 ms (0.959x) | 58.62 ms (1.12x) |
| `linear_scan` | SKIP | - | - | - |

## grid_700x700

頂点数 $N = 490000$、辺数 $M = 1957200$ の $700 \times 700$ 格子グラフ上で最大重み $10^6$ の最短経路を求めるケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 33.44 ms (1.00x) | 72.59 ms (1.00x) | 106.0 ms (1.00x) |
| `std_pq_only` | OK | 38.06 ms (1.14x) | 78.98 ms (1.09x) | 117.0 ms (1.10x) |
| `linear_scan` | SKIP | - | - | - |

## grid_700x700_small_w

頂点数 $N = 490000$、辺数 $M = 1957200$ の $700 \times 700$ 格子グラフ上で最大重み $16$ の最短経路を求めるケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 34.45 ms (1.00x) | 43.96 ms (1.00x) | 79.42 ms (1.00x) |
| `std_pq_only` | OK | 32.68 ms (0.949x) | 73.58 ms (1.67x) | 107.2 ms (1.35x) |
| `linear_scan` | SKIP | - | - | - |

## heap_worst

頂点数 $N = 10^5$、辺数 $M = 1500000$ で、優先度付きキューの更新回数が多くなるケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 29.25 ms (1.00x) | 38.82 ms (1.00x) | 70.39 ms (1.00x) |
| `std_pq_only` | OK | 28.99 ms (0.991x) | 170.4 ms (4.39x) | 199.4 ms (2.83x) |
| `linear_scan` | SKIP | - | - | - |

## dial_worst

頂点数 $N = 3 \times 10^5$、辺数 $M = 299999$ で、最大辺重み $8$ に対して距離幅が大きくなりやすいケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.521 ms (1.00x) | 6.728 ms (1.00x) | 13.23 ms (1.00x) |
| `std_pq_only` | OK | 6.482 ms (0.994x) | 6.927 ms (1.03x) | 13.76 ms (1.04x) |
| `linear_scan` | SKIP | - | - | - |

## unreachable_dense

頂点数 $N = 3 \times 10^5$、辺数 $M = 2 \times 10^6$ で、始点から到達不能な頂点が多い密グラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.23 ms (1.00x) | 30.20 ms (1.00x) | 55.23 ms (1.00x) |
| `std_pq_only` | OK | 26.49 ms (1.05x) | 31.41 ms (1.04x) | 57.90 ms (1.05x) |
| `linear_scan` | SKIP | - | - | - |

## dial_long_scan

頂点数 $N = 30000$、辺数 $M = 2 \times 10^6$ で、重みが大きい少数の辺によってバケット探索が長くなりやすいケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.53 ms (1.00x) | 32.37 ms (1.00x) | 57.12 ms (1.00x) |
| `std_pq_only` | OK | 32.43 ms (1.22x) | 39.99 ms (1.24x) | 73.26 ms (1.28x) |
| `linear_scan` | SKIP | - | - | - |

## stale_pop_killer

頂点数 $N = 360005$、辺数 $M = 1600000$ で、古い距離エントリが優先度付きキューに大量に残るように構成されたケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 23.04 ms (1.00x) | 44.97 ms (1.00x) | 68.01 ms (1.00x) |
| `std_pq_only` | OK | 23.29 ms (1.01x) | 84.89 ms (1.89x) | 108.2 ms (1.59x) |
| `linear_scan` | SKIP | - | - | - |

## max_heap_killer

頂点数 $N = 61$、辺数 $M = 90$ で、最大ヒープ系や特定のヒープ操作に対して更新が多く発生するように構成されたケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.45 us (1.00x) | 4.25 us (1.00x) | 6.80 us (1.00x) |
| `std_pq_only` | OK | 2.29 us (0.937x) | 3.21 us (0.756x) | 5.54 us (0.816x) |
| `linear_scan` | OK | 2.76 us (1.13x) | 3.03 us (0.714x) | 5.76 us (0.847x) |

## spfa_killer

頂点数 $N = 399997$、辺数 $M = 479995$ で、SPFA が最悪時間計算量に陥りやすい構造を持つグラフのケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 9.652 ms (1.00x) | 30.85 ms (1.00x) | 38.68 ms (1.00x) |
| `std_pq_only` | OK | 10.50 ms (1.09x) | 27.92 ms (0.905x) | 38.42 ms (0.993x) |
| `linear_scan` | SKIP | - | - | - |

## large_dist_radix

頂点数 $N = 450000$、辺数 $M = 1400000$ で、最短距離が極めて大きくなるコーナーケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 23.01 ms (1.00x) | 97.68 ms (1.00x) | 127.4 ms (1.00x) |
| `std_pq_only` | OK | 23.17 ms (1.01x) | 95.28 ms (0.975x) | 118.2 ms (0.928x) |
| `linear_scan` | SKIP | - | - | - |

## zero_one_corner

頂点数 $N = 4000$、辺数 $M = 10000$ の 0-1 重みに関するコーナーケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 151.2 us (1.00x) | 132.3 us (1.00x) | 284.8 us (1.00x) |
| `std_pq_only` | OK | 154.8 us (1.02x) | 217.1 us (1.64x) | 373.2 us (1.31x) |
| `linear_scan` | OK | 254.6 us (1.68x) | 10.30 ms (77.9x) | 10.57 ms (37.1x) |

## dial_corner

頂点数 $N = 4000$、辺数 $M = 4 \times 10^5$ で、小重み最適化に対するコーナーケースです。

| solution | status | build | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 9.227 ms (1.00x) | 5.254 ms (1.00x) | 14.71 ms (1.00x) |
| `std_pq_only` | OK | 8.793 ms (0.953x) | 6.449 ms (1.23x) | 15.39 ms (1.05x) |
| `linear_scan` | OK | 7.260 ms (0.787x) | 14.15 ms (2.69x) | 22.66 ms (1.54x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
