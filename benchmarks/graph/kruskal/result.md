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
| `library3372` | OK | 80.17 us (1.00x) | 242.6 us (1.00x) | 327.2 us (1.00x) |
| `std_sort` | OK | 80.60 us (1.01x) | 239.1 us (0.986x) | 323.2 us (0.988x) |
| `prim_pq` | OK | 254.9 us (3.18x) | 450.7 us (1.86x) | 709.5 us (2.17x) |

## random_sparse

頂点数 $N = 500000$、辺数 $M = 500000$、最大重み 1000000000 のランダムな無向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.869 ms (1.00x) | 33.60 ms (1.00x) | 40.63 ms (1.00x) |
| `std_sort` | OK | 6.901 ms (1.00x) | 36.57 ms (1.09x) | 44.22 ms (1.09x) |
| `prim_pq` | OK | 80.42 ms (11.7x) | 133.2 ms (3.97x) | 205.9 ms (5.07x) |

## random_dense

頂点数 $N = 500000$、辺数 $M = 2000000$、最大重み 1000000000 のランダムな無向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 24.81 ms (1.00x) | 119.8 ms (1.00x) | 144.7 ms (1.00x) |
| `std_sort` | OK | 24.91 ms (1.00x) | 144.5 ms (1.21x) | 169.4 ms (1.17x) |
| `prim_pq` | OK | 309.6 ms (12.5x) | 477.1 ms (3.98x) | 792.1 ms (5.48x) |

## small_weight_dense

頂点数 $N = 500000$、辺数 $M = 2000000$、最大重み 1000 のランダムな無向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 27.96 ms (1.00x) | 118.1 ms (1.00x) | 146.2 ms (1.00x) |
| `std_sort` | OK | 27.83 ms (0.995x) | 98.11 ms (0.831x) | 125.5 ms (0.858x) |
| `prim_pq` | OK | 347.0 ms (12.4x) | 519.9 ms (4.40x) | 848.5 ms (5.80x) |

## complete_dense

頂点数 $N = 1500$、最大重み 1000000000 の完全グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 22.92 ms (1.00x) | 18.27 ms (1.00x) | 41.69 ms (1.00x) |
| `std_sort` | OK | 20.82 ms (0.908x) | 69.35 ms (3.80x) | 90.30 ms (2.17x) |
| `prim_pq` | OK | 20.51 ms (0.894x) | 161.5 ms (8.84x) | 182.0 ms (4.37x) |

## dense_filter_large

頂点数 $N = 50000$、辺数 $M = 2000000$、最大重み 1000000000 のランダムな無向グラフのケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.01 ms (1.00x) | 39.71 ms (1.00x) | 64.49 ms (1.00x) |
| `std_sort` | OK | 24.43 ms (0.977x) | 127.0 ms (3.20x) | 151.1 ms (2.34x) |
| `prim_pq` | OK | 97.43 ms (3.90x) | 361.8 ms (9.11x) | 459.2 ms (7.12x) |

## all_equal_filter_large

頂点数 $N = 50000$、辺数 $M = 2000000$ で、すべての辺の重みが等しいケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.61 ms (1.00x) | 32.77 ms (1.00x) | 60.35 ms (1.00x) |
| `std_sort` | OK | 27.27 ms (1.02x) | 18.14 ms (0.553x) | 46.18 ms (0.765x) |
| `prim_pq` | OK | 94.18 ms (3.54x) | 325.7 ms (9.94x) | 419.8 ms (6.96x) |

## filter_worst_large

頂点数 $N = 50000$、辺数 $M = 2000000$ で、辺のフィルタリング処理の負荷が大きくなるケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 32.60 ms (1.00x) | 52.16 ms (1.00x) | 84.69 ms (1.00x) |
| `std_sort` | OK | 27.27 ms (0.836x) | 123.5 ms (2.37x) | 148.5 ms (1.75x) |
| `prim_pq` | OK | 69.16 ms (2.12x) | 259.9 ms (4.98x) | 329.0 ms (3.89x) |

## adversarial_heavy_first

頂点数 $N = 500000$、辺数 $M = 2000000$ で、重い辺から先に並んでいる敵対的なケースです。

| solution | status | add | build | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.30 ms (1.00x) | 127.8 ms (1.00x) | 153.2 ms (1.00x) |
| `std_sort` | OK | 24.52 ms (0.969x) | 155.9 ms (1.22x) | 183.2 ms (1.20x) |
| `prim_pq` | OK | 305.2 ms (12.1x) | 459.1 ms (3.59x) | 757.8 ms (4.95x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
