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
| `library3372` | OK | 6.54 us (1.00x) | 155.7 us (1.00x) | 162.5 us (1.00x) |
| `standard_bottom_up` | OK | 6.84 us (1.05x) | 238.8 us (1.53x) | 245.9 us (1.51x) |
| `recursive_segment_tree` | OK | 17.05 us (2.61x) | 493.0 us (3.17x) | 510.6 us (3.14x) |
| `library3372_lazy_segment_tree` | OK | 6.49 us (0.993x) | 264.8 us (1.70x) | 271.5 us (1.67x) |
| `naive` | OK | - | 132.4 us (0.851x) | 132.4 us (0.815x) |

## build_heavy_large

要素数 $N = 1000000$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.175 ms (1.00x) | 1.11 us (1.00x) | 4.176 ms (1.00x) |
| `standard_bottom_up` | OK | 4.673 ms (1.12x) | 1.06 us (0.955x) | 4.674 ms (1.12x) |
| `recursive_segment_tree` | OK | 8.100 ms (1.94x) | 3.14 us (2.83x) | 8.104 ms (1.94x) |
| `library3372_lazy_segment_tree` | OK | 4.739 ms (1.13x) | 2.05 us (1.85x) | 4.741 ms (1.14x) |
| `naive` | OK | - | 116.2 us (105x) | 116.2 us (0.0278x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.155 ms (1.00x) | 30.87 ms (1.00x) | 33.07 ms (1.00x) |
| `standard_bottom_up` | OK | 2.516 ms (1.17x) | 52.77 ms (1.71x) | 55.24 ms (1.67x) |
| `recursive_segment_tree` | OK | 4.872 ms (2.26x) | 107.6 ms (3.49x) | 113.1 ms (3.42x) |
| `library3372_lazy_segment_tree` | OK | 2.549 ms (1.18x) | 53.94 ms (1.75x) | 56.92 ms (1.72x) |
| `naive` | SKIP | - | - | - |

## binary_search_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、二分探索クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.175 ms (1.00x) | 31.03 ms (1.00x) | 33.20 ms (1.00x) |
| `standard_bottom_up` | OK | 2.519 ms (1.16x) | 57.93 ms (1.87x) | 60.68 ms (1.83x) |
| `recursive_segment_tree` | OK | 5.098 ms (2.34x) | 95.99 ms (3.09x) | 101.0 ms (3.04x) |
| `library3372_lazy_segment_tree` | OK | 2.551 ms (1.17x) | 45.17 ms (1.46x) | 47.60 ms (1.43x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、短い区間への区間最大値クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.172 ms (1.00x) | 12.56 ms (1.00x) | 14.77 ms (1.00x) |
| `standard_bottom_up` | OK | 2.438 ms (1.12x) | 17.42 ms (1.39x) | 19.86 ms (1.34x) |
| `recursive_segment_tree` | OK | 5.132 ms (2.36x) | 72.87 ms (5.80x) | 78.19 ms (5.29x) |
| `library3372_lazy_segment_tree` | OK | 2.569 ms (1.18x) | 34.27 ms (2.73x) | 36.74 ms (2.49x) |
| `naive` | OK | - | 9.527 ms (0.759x) | 9.527 ms (0.645x) |

## point_set_prod_524288

要素数 $N = 524288$、クエリ数 $Q = 1000000$ で、一点変更と区間最大値取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.381 ms (1.00x) | 34.13 ms (1.00x) | 36.33 ms (1.00x) |
| `standard_bottom_up` | OK | 2.757 ms (1.16x) | 54.11 ms (1.59x) | 57.27 ms (1.58x) |
| `recursive_segment_tree` | OK | 5.225 ms (2.19x) | 110.6 ms (3.24x) | 116.1 ms (3.19x) |
| `library3372_lazy_segment_tree` | OK | 2.466 ms (1.04x) | 61.30 ms (1.80x) | 63.70 ms (1.75x) |
| `naive` | SKIP | - | - | - |

## point_set_prod_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ で、一点変更と区間最大値取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 3.886 ms (1.00x) | 32.10 ms (1.00x) | 35.99 ms (1.00x) |
| `standard_bottom_up` | OK | 4.684 ms (1.21x) | 56.99 ms (1.78x) | 61.68 ms (1.71x) |
| `recursive_segment_tree` | OK | 5.359 ms (1.38x) | 108.5 ms (3.38x) | 113.9 ms (3.16x) |
| `library3372_lazy_segment_tree` | OK | 4.382 ms (1.13x) | 61.27 ms (1.91x) | 65.97 ms (1.83x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
