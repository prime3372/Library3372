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

頂点数 $N = 1500$、辺数 $M = 6000$、最大重み 1000000000 のランダムな無向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 75.75 us (1.00x) | 240.5 us (1.00x) | 318.4 us (1.00x) |
| `std_sort` | OK | 74.88 us (0.989x) | 239.0 us (0.994x) | 315.4 us (0.990x) |
| `prim_pq` | OK | 245.5 us (3.24x) | 451.0 us (1.88x) | 700.8 us (2.20x) |

## random_sparse

頂点数 $N = 500000$、辺数 $M = 500000$、最大重み 1000000000 のランダムな無向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.681 ms (1.00x) | 33.30 ms (1.00x) | 40.28 ms (1.00x) |
| `std_sort` | OK | 6.697 ms (1.00x) | 33.20 ms (0.997x) | 39.90 ms (0.991x) |
| `prim_pq` | OK | 74.38 ms (11.1x) | 119.2 ms (3.58x) | 195.0 ms (4.84x) |

## random_dense

頂点数 $N = 500000$、辺数 $M = 2000000$、最大重み 1000000000 のランダムな無向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 24.70 ms (1.00x) | 120.8 ms (1.00x) | 146.1 ms (1.00x) |
| `std_sort` | OK | 25.49 ms (1.03x) | 136.4 ms (1.13x) | 162.2 ms (1.11x) |
| `prim_pq` | OK | 313.5 ms (12.7x) | 458.9 ms (3.80x) | 772.4 ms (5.29x) |

## small_weight_dense

頂点数 $N = 500000$、辺数 $M = 2000000$、最大重み 1000 のランダムな無向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 24.45 ms (1.00x) | 117.8 ms (1.00x) | 142.5 ms (1.00x) |
| `std_sort` | OK | 27.46 ms (1.12x) | 105.9 ms (0.899x) | 133.4 ms (0.936x) |
| `prim_pq` | OK | 303.9 ms (12.4x) | 479.8 ms (4.07x) | 787.3 ms (5.52x) |

## complete_dense

頂点数 $N = 1500$、最大重み 1000000000 の完全グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 20.41 ms (1.00x) | 31.22 ms (1.00x) | 53.13 ms (1.00x) |
| `std_sort` | OK | 22.27 ms (1.09x) | 63.07 ms (2.02x) | 84.48 ms (1.59x) |
| `prim_pq` | OK | 19.32 ms (0.946x) | 157.5 ms (5.05x) | 176.8 ms (3.33x) |

## dense_filter_large

頂点数 $N = 50000$、辺数 $M = 2000000$、最大重み 1000000000 のランダムな無向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 27.35 ms (1.00x) | 66.95 ms (1.00x) | 92.93 ms (1.00x) |
| `std_sort` | OK | 26.16 ms (0.957x) | 123.7 ms (1.85x) | 150.9 ms (1.62x) |
| `prim_pq` | OK | 96.32 ms (3.52x) | 345.0 ms (5.15x) | 439.4 ms (4.73x) |

## all_equal_filter_large

頂点数 $N = 50000$、辺数 $M = 2000000$ で、すべての辺の重みが等しいケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.15 ms (1.00x) | 37.68 ms (1.00x) | 62.96 ms (1.00x) |
| `std_sort` | OK | 25.64 ms (1.02x) | 17.51 ms (0.465x) | 43.26 ms (0.687x) |
| `prim_pq` | OK | 94.23 ms (3.75x) | 357.6 ms (9.49x) | 451.5 ms (7.17x) |

## filter_worst_large

頂点数 $N = 50000$、辺数 $M = 2000000$ で、辺のフィルタリング処理の負荷が大きくなるケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.44 ms (1.00x) | 74.97 ms (1.00x) | 102.2 ms (1.00x) |
| `std_sort` | OK | 25.44 ms (0.962x) | 117.5 ms (1.57x) | 147.0 ms (1.44x) |
| `prim_pq` | OK | 73.72 ms (2.79x) | 263.0 ms (3.51x) | 336.7 ms (3.29x) |

## adversarial_heavy_first

頂点数 $N = 500000$、辺数 $M = 2000000$ で、重い辺から先に並んでいる敵対的なケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 24.61 ms (1.00x) | 128.0 ms (1.00x) | 152.6 ms (1.00x) |
| `std_sort` | OK | 27.79 ms (1.13x) | 158.2 ms (1.24x) | 184.8 ms (1.21x) |
| `prim_pq` | OK | 309.8 ms (12.6x) | 460.5 ms (3.60x) | 773.7 ms (5.07x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
