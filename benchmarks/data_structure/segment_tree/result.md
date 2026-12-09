# segment_tree

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::SegmentTree` による実装です。 |
| `standard_bottom_up` | 一般的な非再帰ボトムアップ型セグメント木の実装です。 |
| `recursive_segment_tree` | 再帰による一般的なセグメント木の実装です。 |
| `library3372_lazy_segment_tree` | `library3372::LazySegmentTree` による実装です。 |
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
| `library3372` | OK | 6.34 us (1.00x) | 154.1 us (1.00x) | 160.5 us (1.00x) |
| `standard_bottom_up` | OK | 6.75 us (1.07x) | 238.6 us (1.55x) | 245.8 us (1.53x) |
| `recursive_segment_tree` | OK | 17.23 us (2.72x) | 493.8 us (3.20x) | 511.6 us (3.19x) |
| `library3372_lazy_segment_tree` | OK | 6.55 us (1.03x) | 263.0 us (1.71x) | 269.7 us (1.68x) |
| `naive` | OK | - | 131.9 us (0.856x) | 131.9 us (0.822x) |

## build_heavy_large

要素数 $N = 1000000$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.268 ms (1.00x) | 1.15 us (1.00x) | 4.269 ms (1.00x) |
| `standard_bottom_up` | OK | 4.797 ms (1.12x) | 1.35 us (1.17x) | 4.798 ms (1.12x) |
| `recursive_segment_tree` | OK | 8.233 ms (1.93x) | 3.33 us (2.88x) | 8.236 ms (1.93x) |
| `library3372_lazy_segment_tree` | OK | 4.961 ms (1.16x) | 1.99 us (1.72x) | 4.964 ms (1.16x) |
| `naive` | OK | - | 133.1 us (115x) | 133.1 us (0.0312x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.265 ms (1.00x) | 31.89 ms (1.00x) | 34.17 ms (1.00x) |
| `standard_bottom_up` | OK | 2.469 ms (1.09x) | 50.43 ms (1.58x) | 53.00 ms (1.55x) |
| `recursive_segment_tree` | OK | 5.635 ms (2.49x) | 115.5 ms (3.62x) | 120.6 ms (3.53x) |
| `library3372_lazy_segment_tree` | OK | 2.721 ms (1.20x) | 60.56 ms (1.90x) | 63.00 ms (1.84x) |
| `naive` | SKIP | - | - | - |

## binary_search_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、二分探索クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.240 ms (1.00x) | 30.90 ms (1.00x) | 33.25 ms (1.00x) |
| `standard_bottom_up` | OK | 2.510 ms (1.12x) | 62.91 ms (2.04x) | 66.28 ms (1.99x) |
| `recursive_segment_tree` | OK | 5.120 ms (2.29x) | 98.71 ms (3.19x) | 103.7 ms (3.12x) |
| `library3372_lazy_segment_tree` | OK | 2.632 ms (1.18x) | 47.33 ms (1.53x) | 50.03 ms (1.50x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、短い区間への区間最大値クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.261 ms (1.00x) | 13.56 ms (1.00x) | 15.82 ms (1.00x) |
| `standard_bottom_up` | OK | 2.494 ms (1.10x) | 18.91 ms (1.39x) | 21.39 ms (1.35x) |
| `recursive_segment_tree` | OK | 5.169 ms (2.29x) | 76.44 ms (5.64x) | 81.51 ms (5.15x) |
| `library3372_lazy_segment_tree` | OK | 2.639 ms (1.17x) | 37.64 ms (2.78x) | 40.54 ms (2.56x) |
| `naive` | OK | - | 9.739 ms (0.718x) | 9.739 ms (0.616x) |

## point_set_prod_524288

要素数 $N = 524288$、クエリ数 $Q = 1000000$ で、一点変更と区間最大値取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.272 ms (1.00x) | 31.84 ms (1.00x) | 34.04 ms (1.00x) |
| `standard_bottom_up` | OK | 2.706 ms (1.19x) | 57.77 ms (1.81x) | 60.38 ms (1.77x) |
| `recursive_segment_tree` | OK | 5.644 ms (2.48x) | 112.5 ms (3.53x) | 118.2 ms (3.47x) |
| `library3372_lazy_segment_tree` | OK | 2.524 ms (1.11x) | 61.73 ms (1.94x) | 64.29 ms (1.89x) |
| `naive` | SKIP | - | - | - |

## point_set_prod_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ で、一点変更と区間最大値取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.158 ms (1.00x) | 32.89 ms (1.00x) | 37.04 ms (1.00x) |
| `standard_bottom_up` | OK | 4.831 ms (1.16x) | 59.49 ms (1.81x) | 64.58 ms (1.74x) |
| `recursive_segment_tree` | OK | 5.337 ms (1.28x) | 118.0 ms (3.59x) | 123.1 ms (3.32x) |
| `library3372_lazy_segment_tree` | OK | 6.722 ms (1.62x) | 71.62 ms (2.18x) | 78.05 ms (2.11x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
