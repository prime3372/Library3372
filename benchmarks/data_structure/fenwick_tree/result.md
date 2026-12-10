# fenwick_tree

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::FenwickTree` による実装です。 |
| `simple_bit` | 一般的な Fenwick Tree と二分探索の実装です。 |
| `library3372_segment_tree` | `library3372::SegmentTree` による実装です。 |
| `library3372_range_add_range_sum` | `library3372::RangeAddRangeSum` による実装です。 |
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
| `library3372` | OK | 16.66 us (1.00x) | 336.6 us (1.00x) | 354.3 us (1.00x) |
| `simple_bit` | OK | 19.05 us (1.14x) | 369.6 us (1.10x) | 391.4 us (1.10x) |
| `library3372_segment_tree` | OK | 29.54 us (1.77x) | 326.4 us (0.970x) | 355.9 us (1.00x) |
| `library3372_range_add_range_sum` | OK | 31.30 us (1.88x) | 420.3 us (1.25x) | 455.8 us (1.29x) |
| `naive` | OK | 16.69 us (1.00x) | 984.1 us (2.92x) | 1.002 ms (2.83x) |

## build_heavy_large

要素数 $N = 1000000$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 7.596 ms (1.00x) | 3.26 us (1.00x) | 7.600 ms (1.00x) |
| `simple_bit` | OK | 9.113 ms (1.20x) | 2.80 us (0.860x) | 9.116 ms (1.20x) |
| `library3372_segment_tree` | OK | 14.71 ms (1.94x) | 4.94 us (1.51x) | 14.71 ms (1.94x) |
| `library3372_range_add_range_sum` | OK | 16.00 ms (2.11x) | 5.14 us (1.58x) | 16.00 ms (2.11x) |
| `naive` | OK | 7.087 ms (0.933x) | 699.6 us (215x) | 7.791 ms (1.03x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 3.687 ms (1.00x) | 60.57 ms (1.00x) | 64.25 ms (1.00x) |
| `simple_bit` | OK | 4.360 ms (1.18x) | 66.71 ms (1.10x) | 71.07 ms (1.11x) |
| `library3372_segment_tree` | OK | 7.085 ms (1.92x) | 67.55 ms (1.12x) | 74.58 ms (1.16x) |
| `library3372_range_add_range_sum` | OK | 7.400 ms (2.01x) | 94.07 ms (1.55x) | 101.3 ms (1.58x) |
| `naive` | SKIP | - | - | - |

## binary_search_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、二分探索クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 3.775 ms (1.00x) | 115.2 ms (1.00x) | 119.0 ms (1.00x) |
| `simple_bit` | OK | 5.305 ms (1.41x) | 118.6 ms (1.03x) | 123.9 ms (1.04x) |
| `library3372_segment_tree` | OK | 7.656 ms (2.03x) | 97.90 ms (0.850x) | 105.2 ms (0.884x) |
| `library3372_range_add_range_sum` | OK | 7.814 ms (2.07x) | 220.7 ms (1.92x) | 231.9 ms (1.95x) |
| `naive` | SKIP | - | - | - |

## point_add_range_sum_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、一点加算と区間和取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 3.794 ms (1.00x) | 29.76 ms (1.00x) | 33.63 ms (1.00x) |
| `simple_bit` | OK | 4.423 ms (1.17x) | 29.86 ms (1.00x) | 34.23 ms (1.02x) |
| `library3372_segment_tree` | OK | 7.397 ms (1.95x) | 59.42 ms (2.00x) | 66.71 ms (1.98x) |
| `library3372_range_add_range_sum` | OK | 7.633 ms (2.01x) | 52.95 ms (1.78x) | 60.54 ms (1.80x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、短い区間への区間和クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 3.827 ms (1.00x) | 27.46 ms (1.00x) | 31.49 ms (1.00x) |
| `simple_bit` | OK | 4.525 ms (1.18x) | 35.51 ms (1.29x) | 40.16 ms (1.28x) |
| `library3372_segment_tree` | OK | 7.409 ms (1.94x) | 32.52 ms (1.18x) | 39.72 ms (1.26x) |
| `library3372_range_add_range_sum` | OK | 7.578 ms (1.98x) | 42.95 ms (1.56x) | 50.41 ms (1.60x) |
| `naive` | OK | 3.654 ms (0.955x) | 17.04 ms (0.620x) | 20.74 ms (0.659x) |

## random_524288

要素数 $N = 524288$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.086 ms (1.00x) | 63.87 ms (1.00x) | 67.65 ms (1.00x) |
| `simple_bit` | OK | 4.654 ms (1.14x) | 68.19 ms (1.07x) | 74.53 ms (1.10x) |
| `library3372_segment_tree` | OK | 7.597 ms (1.86x) | 67.66 ms (1.06x) | 74.59 ms (1.10x) |
| `library3372_range_add_range_sum` | OK | 7.692 ms (1.88x) | 97.52 ms (1.53x) | 104.9 ms (1.55x) |
| `naive` | SKIP | - | - | - |

## random_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.404 ms (1.00x) | 84.02 ms (1.00x) | 88.49 ms (1.00x) |
| `simple_bit` | OK | 5.194 ms (1.18x) | 85.61 ms (1.02x) | 90.81 ms (1.03x) |
| `library3372_segment_tree` | OK | 15.18 ms (3.45x) | 116.7 ms (1.39x) | 129.9 ms (1.47x) |
| `library3372_range_add_range_sum` | OK | 8.318 ms (1.89x) | 104.9 ms (1.25x) | 113.2 ms (1.28x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
