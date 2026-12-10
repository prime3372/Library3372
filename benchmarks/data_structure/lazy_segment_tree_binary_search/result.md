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
| `library3372` | OK | 19.22 us (1.00x) | 390.9 us (1.00x) | 409.8 us (1.00x) |
| `standard_bottom_up` | OK | 18.53 us (0.964x) | 537.6 us (1.38x) | 556.9 us (1.36x) |
| `recursive_lazy_segment_tree` | OK | 51.61 us (2.68x) | 657.6 us (1.68x) | 713.4 us (1.74x) |
| `library3372_prod_binary_search` | OK | 19.13 us (0.995x) | 3.170 ms (8.11x) | 3.191 ms (7.79x) |
| `naive` | OK | - | 1.159 ms (2.96x) | 1.159 ms (2.83x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.359 ms (1.00x) | 132.3 ms (1.00x) | 138.4 ms (1.00x) |
| `standard_bottom_up` | OK | 6.111 ms (0.961x) | 171.8 ms (1.30x) | 177.9 ms (1.29x) |
| `recursive_lazy_segment_tree` | OK | 16.09 ms (2.53x) | 252.5 ms (1.91x) | 269.8 ms (1.95x) |
| `library3372_prod_binary_search` | OK | 6.275 ms (0.987x) | 1469 ms (11.1x) | 1476 ms (10.7x) |
| `naive` | SKIP | - | - | - |

## deep_search_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、探索距離が長くなりやすい二分探索クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.451 ms (1.00x) | 129.3 ms (1.00x) | 135.5 ms (1.00x) |
| `standard_bottom_up` | OK | 5.906 ms (0.915x) | 146.6 ms (1.13x) | 152.5 ms (1.13x) |
| `recursive_lazy_segment_tree` | OK | 14.98 ms (2.32x) | 208.2 ms (1.61x) | 223.2 ms (1.65x) |
| `library3372_prod_binary_search` | OK | 7.428 ms (1.15x) | 1637 ms (12.7x) | 1644 ms (12.1x) |
| `naive` | SKIP | - | - | - |

## short_search_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、開始位置の近くで探索が終わるクエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.636 ms (1.00x) | 197.8 ms (1.00x) | 204.1 ms (1.00x) |
| `standard_bottom_up` | OK | 6.178 ms (0.931x) | 206.3 ms (1.04x) | 212.5 ms (1.04x) |
| `recursive_lazy_segment_tree` | OK | 16.71 ms (2.52x) | 282.1 ms (1.43x) | 296.9 ms (1.45x) |
| `library3372_prod_binary_search` | OK | 6.557 ms (0.988x) | 1424 ms (7.20x) | 1430 ms (7.01x) |
| `naive` | SKIP | - | - | - |

## sparse_apply_large

要素数 $N = 524288$、クエリ数 $Q = 1000000$ で、区間加算の頻度が低く二分探索が大部分を占めるケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.712 ms (1.00x) | 155.2 ms (1.00x) | 161.9 ms (1.00x) |
| `standard_bottom_up` | OK | 6.146 ms (0.916x) | 160.2 ms (1.03x) | 166.2 ms (1.03x) |
| `recursive_lazy_segment_tree` | OK | 15.35 ms (2.29x) | 216.6 ms (1.40x) | 232.0 ms (1.43x) |
| `library3372_prod_binary_search` | OK | 6.943 ms (1.03x) | 1847 ms (11.9x) | 1854 ms (11.4x) |
| `naive` | SKIP | - | - | - |

## dense_apply_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ で、区間加算の頻度が高いケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.59 ms (1.00x) | 178.6 ms (1.00x) | 190.2 ms (1.00x) |
| `standard_bottom_up` | OK | 11.68 ms (1.01x) | 193.0 ms (1.08x) | 204.5 ms (1.08x) |
| `recursive_lazy_segment_tree` | OK | 15.13 ms (1.30x) | 290.3 ms (1.63x) | 305.4 ms (1.61x) |
| `library3372_prod_binary_search` | OK | 12.65 ms (1.09x) | 1011 ms (5.66x) | 1024 ms (5.38x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
