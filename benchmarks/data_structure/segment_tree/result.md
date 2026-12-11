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
| `library3372` | OK | 5.99 us (1.00x) | 146.5 us (1.00x) | 152.5 us (1.00x) |
| `standard_bottom_up` | OK | 6.37 us (1.06x) | 224.2 us (1.53x) | 230.7 us (1.51x) |
| `recursive_segment_tree` | OK | 16.44 us (2.75x) | 462.1 us (3.16x) | 478.9 us (3.14x) |
| `library3372_lazy_segment_tree` | OK | 6.28 us (1.05x) | 248.0 us (1.69x) | 254.4 us (1.67x) |
| `naive` | OK | - | 124.1 us (0.848x) | 124.1 us (0.814x) |

## build_heavy_large

要素数 $N = 1000000$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.039 ms (1.00x) | 1.35 us (1.00x) | 5.040 ms (1.00x) |
| `standard_bottom_up` | OK | 5.371 ms (1.07x) | 1.05 us (0.779x) | 5.372 ms (1.07x) |
| `recursive_segment_tree` | OK | 8.535 ms (1.69x) | 3.29 us (2.44x) | 8.540 ms (1.69x) |
| `library3372_lazy_segment_tree` | OK | 4.856 ms (0.964x) | 2.29 us (1.70x) | 4.858 ms (0.964x) |
| `naive` | OK | - | 112.4 us (83.5x) | 112.4 us (0.0223x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.223 ms (1.00x) | 30.49 ms (1.00x) | 32.91 ms (1.00x) |
| `standard_bottom_up` | OK | 2.429 ms (1.09x) | 50.72 ms (1.66x) | 53.27 ms (1.62x) |
| `recursive_segment_tree` | OK | 5.330 ms (2.40x) | 107.4 ms (3.52x) | 115.4 ms (3.51x) |
| `library3372_lazy_segment_tree` | OK | 2.860 ms (1.29x) | 53.96 ms (1.77x) | 57.51 ms (1.75x) |
| `naive` | SKIP | - | - | - |

## binary_search_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、二分探索クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.248 ms (1.00x) | 30.86 ms (1.00x) | 33.10 ms (1.00x) |
| `standard_bottom_up` | OK | 2.529 ms (1.13x) | 55.99 ms (1.81x) | 58.52 ms (1.77x) |
| `recursive_segment_tree` | OK | 5.278 ms (2.35x) | 90.45 ms (2.93x) | 95.47 ms (2.88x) |
| `library3372_lazy_segment_tree` | OK | 2.552 ms (1.14x) | 44.19 ms (1.43x) | 46.81 ms (1.41x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、短い区間への区間最大値クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.307 ms (1.00x) | 13.19 ms (1.00x) | 15.54 ms (1.00x) |
| `standard_bottom_up` | OK | 2.547 ms (1.10x) | 17.89 ms (1.36x) | 20.48 ms (1.32x) |
| `recursive_segment_tree` | OK | 5.076 ms (2.20x) | 73.30 ms (5.56x) | 78.74 ms (5.07x) |
| `library3372_lazy_segment_tree` | OK | 2.419 ms (1.05x) | 34.38 ms (2.61x) | 37.00 ms (2.38x) |
| `naive` | OK | - | 9.161 ms (0.695x) | 9.161 ms (0.590x) |

## point_set_prod_524288

要素数 $N = 524288$、クエリ数 $Q = 1000000$ で、一点変更と区間最大値取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.271 ms (1.00x) | 31.75 ms (1.00x) | 34.02 ms (1.00x) |
| `standard_bottom_up` | OK | 2.502 ms (1.10x) | 53.23 ms (1.68x) | 55.73 ms (1.64x) |
| `recursive_segment_tree` | OK | 5.302 ms (2.33x) | 105.9 ms (3.34x) | 111.2 ms (3.27x) |
| `library3372_lazy_segment_tree` | OK | 2.606 ms (1.15x) | 59.15 ms (1.86x) | 62.17 ms (1.83x) |
| `naive` | SKIP | - | - | - |

## point_set_prod_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ で、一点変更と区間最大値取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.146 ms (1.00x) | 32.62 ms (1.00x) | 36.78 ms (1.00x) |
| `standard_bottom_up` | OK | 5.052 ms (1.22x) | 57.29 ms (1.76x) | 62.69 ms (1.70x) |
| `recursive_segment_tree` | OK | 5.318 ms (1.28x) | 111.0 ms (3.40x) | 116.9 ms (3.18x) |
| `library3372_lazy_segment_tree` | OK | 4.519 ms (1.09x) | 60.93 ms (1.87x) | 65.82 ms (1.79x) |
| `naive` | SKIP | - | - | - |

## random_huge

要素数 $N = 10000000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理する超巨大ケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 62.39 ms (1.00x) | 121.5 ms (1.00x) | 183.9 ms (1.00x) |
| `standard_bottom_up` | OK | 65.92 ms (1.06x) | 110.0 ms (0.905x) | 176.9 ms (0.962x) |
| `recursive_segment_tree` | OK | 87.15 ms (1.40x) | 244.2 ms (2.01x) | 331.3 ms (1.80x) |
| `library3372_lazy_segment_tree` | OK | 66.59 ms (1.07x) | 250.3 ms (2.06x) | 316.0 ms (1.72x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
