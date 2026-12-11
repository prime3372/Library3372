# kruskal

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::Kruskal` による実装です。 |
| `std_sort` | `std::sort` と Union-Find を組み合わせた通常の Kruskal 法の実装です。 |
| `prim_pq` | `std::priority_queue` を用いた Prim 法の実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `add` | 辺の追加時間です。 |
| `build` | 最小全域森の構築時間です。 |
| `total` | 辺の追加と構築を含めた全体の実行時間です。 |

## random_small

頂点数 $N = 1500$、辺数 $M = 6000$、最大重み $10^9$ のランダムな無向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 81.52 us (1.00x) | 252.8 us (1.00x) | 336.3 us (1.00x) |
| `std_sort` | OK | 81.55 us (1.00x) | 246.7 us (0.976x) | 328.7 us (0.977x) |
| `prim_pq` | OK | 262.4 us (3.22x) | 472.2 us (1.87x) | 738.7 us (2.20x) |

## random_sparse

頂点数 $N = 5 \times 10^5$、辺数 $M = 5 \times 10^5$、最大重み $10^9$ のランダムな無向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 7.522 ms (1.00x) | 35.37 ms (1.00x) | 43.15 ms (1.00x) |
| `std_sort` | OK | 6.792 ms (0.903x) | 36.46 ms (1.03x) | 43.35 ms (1.00x) |
| `prim_pq` | OK | 83.65 ms (11.1x) | 131.5 ms (3.72x) | 211.9 ms (4.91x) |

## random_dense

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$、最大重み $10^9$ のランダムな無向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.78 ms (1.00x) | 123.7 ms (1.00x) | 152.3 ms (1.00x) |
| `std_sort` | OK | 26.45 ms (0.987x) | 143.7 ms (1.16x) | 170.5 ms (1.12x) |
| `prim_pq` | OK | 310.1 ms (11.6x) | 469.4 ms (3.79x) | 782.5 ms (5.14x) |

## small_weight_dense

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$、最大重み $1000$ のランダムな無向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.01 ms (1.00x) | 117.5 ms (1.00x) | 143.5 ms (1.00x) |
| `std_sort` | OK | 26.07 ms (1.00x) | 95.44 ms (0.813x) | 123.0 ms (0.858x) |
| `prim_pq` | OK | 320.7 ms (12.3x) | 509.6 ms (4.34x) | 838.7 ms (5.85x) |

## complete_dense

頂点数 $N = 1500$、辺数 $M = 1124250$、最大重み $10^9$ の完全グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 21.63 ms (1.00x) | 18.95 ms (1.00x) | 40.93 ms (1.00x) |
| `std_sort` | OK | 20.79 ms (0.961x) | 66.93 ms (3.53x) | 87.59 ms (2.14x) |
| `prim_pq` | OK | 20.29 ms (0.938x) | 163.6 ms (8.63x) | 184.8 ms (4.52x) |

## dense_filter_large

頂点数 $N = 50000$、辺数 $M = 2 \times 10^6$、最大重み $10^9$ のランダムな無向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.61 ms (1.00x) | 40.59 ms (1.00x) | 67.19 ms (1.00x) |
| `std_sort` | OK | 28.01 ms (1.05x) | 125.4 ms (3.09x) | 153.4 ms (2.28x) |
| `prim_pq` | OK | 97.81 ms (3.68x) | 349.7 ms (8.62x) | 447.5 ms (6.66x) |

## all_equal_filter_large

頂点数 $N = 50000$、辺数 $M = 2 \times 10^6$ で、すべての辺の重みが等しいケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.29 ms (1.00x) | 35.36 ms (1.00x) | 61.41 ms (1.00x) |
| `std_sort` | OK | 28.62 ms (1.09x) | 18.01 ms (0.509x) | 46.63 ms (0.759x) |
| `prim_pq` | OK | 100.9 ms (3.84x) | 389.7 ms (11.0x) | 490.5 ms (7.99x) |

## filter_worst_large

頂点数 $N = 50000$、辺数 $M = 2 \times 10^6$ で、辺のフィルタリング処理の負荷が大きくなるケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 30.53 ms (1.00x) | 52.57 ms (1.00x) | 83.10 ms (1.00x) |
| `std_sort` | OK | 27.50 ms (0.901x) | 132.7 ms (2.52x) | 160.2 ms (1.93x) |
| `prim_pq` | OK | 76.26 ms (2.50x) | 375.8 ms (7.15x) | 472.0 ms (5.68x) |

## adversarial_heavy_first

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ で、重い辺から先に並んでいる敵対的なケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.67 ms (1.00x) | 136.2 ms (1.00x) | 162.0 ms (1.00x) |
| `std_sort` | OK | 25.85 ms (0.969x) | 176.6 ms (1.30x) | 202.5 ms (1.25x) |
| `prim_pq` | OK | 326.0 ms (12.2x) | 489.2 ms (3.59x) | 816.1 ms (5.04x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
