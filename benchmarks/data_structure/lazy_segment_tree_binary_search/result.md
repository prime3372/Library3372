# lazy_segment_tree_binary_search

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::LazySegmentTree` の `max_right` と `min_left` による実装です。 |
| `standard_bottom_up` | 一般的な非再帰ボトムアップ型遅延評価セグメント木の実装です。 |
| `recursive_lazy_segment_tree` | 再帰による一般的な遅延評価セグメント木の実装です。 |
| `library3372_prod_binary_search` | `library3372::LazySegmentTree` の `prod` と二分探索を組み合わせた実装です。 |
| `naive` | 配列を直接更新・走査する素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `build` | データ構造の構築時間です。 |
| `queries` | 全クエリの処理時間です。 |
| `total` | 構築とクエリ処理を含めた全体の実行時間です。 |

## random_small

要素数 $N = 2000$、クエリ数 $Q = 8000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 16.50 us (1.00x) | 360.3 us (1.00x) | 377.1 us (1.00x) |
| `standard_bottom_up` | OK | 15.84 us (0.960x) | 496.5 us (1.38x) | 512.8 us (1.36x) |
| `recursive_lazy_segment_tree` | OK | 44.59 us (2.70x) | 606.0 us (1.68x) | 651.0 us (1.73x) |
| `library3372_prod_binary_search` | OK | 16.75 us (1.02x) | 2.960 ms (8.22x) | 2.977 ms (7.89x) |
| `naive` | OK | - | 1.068 ms (2.96x) | 1.068 ms (2.83x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.132 ms (1.00x) | 129.4 ms (1.00x) | 135.6 ms (1.00x) |
| `standard_bottom_up` | OK | 5.908 ms (0.963x) | 151.7 ms (1.17x) | 157.6 ms (1.16x) |
| `recursive_lazy_segment_tree` | OK | 14.47 ms (2.36x) | 226.5 ms (1.75x) | 241.7 ms (1.78x) |
| `library3372_prod_binary_search` | OK | 6.057 ms (0.988x) | 1340 ms (10.4x) | 1348 ms (9.94x) |
| `naive` | SKIP | - | - | - |

## deep_search_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、探索距離が長くなりやすい二分探索クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.097 ms (1.00x) | 130.3 ms (1.00x) | 136.6 ms (1.00x) |
| `standard_bottom_up` | OK | 5.939 ms (0.974x) | 139.4 ms (1.07x) | 146.1 ms (1.07x) |
| `recursive_lazy_segment_tree` | OK | 14.33 ms (2.35x) | 211.9 ms (1.63x) | 226.2 ms (1.66x) |
| `library3372_prod_binary_search` | OK | 6.274 ms (1.03x) | 1446 ms (11.1x) | 1452 ms (10.6x) |
| `naive` | SKIP | - | - | - |

## short_search_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、開始位置の近くで探索が終わるクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.028 ms (1.00x) | 148.8 ms (1.00x) | 154.9 ms (1.00x) |
| `standard_bottom_up` | OK | 6.074 ms (1.01x) | 165.9 ms (1.11x) | 171.9 ms (1.11x) |
| `recursive_lazy_segment_tree` | OK | 13.93 ms (2.31x) | 267.2 ms (1.80x) | 282.0 ms (1.82x) |
| `library3372_prod_binary_search` | OK | 5.985 ms (0.993x) | 1280 ms (8.60x) | 1286 ms (8.31x) |
| `naive` | SKIP | - | - | - |

## sparse_apply_large

要素数 $N = 524288$、クエリ数 $Q = 1000000$ で、区間加算の頻度が低く二分探索が大部分を占めるケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.059 ms (1.00x) | 114.1 ms (1.00x) | 120.1 ms (1.00x) |
| `standard_bottom_up` | OK | 5.762 ms (0.951x) | 122.7 ms (1.08x) | 128.4 ms (1.07x) |
| `recursive_lazy_segment_tree` | OK | 17.65 ms (2.91x) | 182.9 ms (1.60x) | 200.5 ms (1.67x) |
| `library3372_prod_binary_search` | OK | 6.226 ms (1.03x) | 1665 ms (14.6x) | 1671 ms (13.9x) |
| `naive` | SKIP | - | - | - |

## dense_apply_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ で、区間加算の頻度が高いケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.07 ms (1.00x) | 160.1 ms (1.00x) | 171.1 ms (1.00x) |
| `standard_bottom_up` | OK | 13.86 ms (1.25x) | 183.7 ms (1.15x) | 197.5 ms (1.15x) |
| `recursive_lazy_segment_tree` | OK | 14.89 ms (1.35x) | 273.1 ms (1.71x) | 288.3 ms (1.68x) |
| `library3372_prod_binary_search` | OK | 13.37 ms (1.21x) | 994.2 ms (6.21x) | 1005 ms (5.88x) |
| `naive` | SKIP | - | - | - |

## random_huge

要素数 $N = 10000000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理する超巨大ケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 156.8 ms (1.00x) | 585.4 ms (1.00x) | 742.1 ms (1.00x) |
| `standard_bottom_up` | OK | 184.8 ms (1.18x) | 571.2 ms (0.976x) | 756.0 ms (1.02x) |
| `recursive_lazy_segment_tree` | OK | 288.2 ms (1.84x) | 631.2 ms (1.08x) | 929.8 ms (1.25x) |
| `library3372_prod_binary_search` | OK | 159.7 ms (1.02x) | 3998 ms (6.83x) | 4148 ms (5.59x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
