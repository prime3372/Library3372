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
| `library3372` | OK | 7.86 us (1.00x) | 165.4 us (1.00x) | 173.2 us (1.00x) |
| `simple_bit` | OK | 9.02 us (1.15x) | 181.4 us (1.10x) | 190.6 us (1.10x) |
| `library3372_segment_tree` | OK | 14.03 us (1.78x) | 160.6 us (0.971x) | 175.1 us (1.01x) |
| `library3372_range_add_range_sum` | OK | 15.22 us (1.94x) | 204.7 us (1.24x) | 219.1 us (1.26x) |
| `naive` | OK | 7.40 us (0.941x) | 480.0 us (2.90x) | 487.5 us (2.81x) |

## build_heavy_large

要素数 $N = 1000000$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 4.412 ms (1.00x) | 1.90 us (1.00x) | 4.414 ms (1.00x) |
| `simple_bit` | OK | 5.208 ms (1.18x) | 1.75 us (0.918x) | 5.210 ms (1.18x) |
| `library3372_segment_tree` | OK | 8.374 ms (1.90x) | 2.88 us (1.51x) | 8.377 ms (1.90x) |
| `library3372_range_add_range_sum` | OK | 9.256 ms (2.10x) | 3.30 us (1.73x) | 9.259 ms (2.10x) |
| `naive` | OK | 4.109 ms (0.931x) | 370.2 us (194x) | 4.473 ms (1.01x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.268 ms (1.00x) | 37.31 ms (1.00x) | 39.64 ms (1.00x) |
| `simple_bit` | OK | 2.674 ms (1.18x) | 42.41 ms (1.14x) | 45.38 ms (1.14x) |
| `library3372_segment_tree` | OK | 4.398 ms (1.94x) | 45.03 ms (1.21x) | 51.01 ms (1.29x) |
| `library3372_range_add_range_sum` | OK | 4.935 ms (2.18x) | 61.06 ms (1.64x) | 65.84 ms (1.66x) |
| `naive` | SKIP | - | - | - |

## binary_search_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、二分探索クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 3.001 ms (1.00x) | 75.44 ms (1.00x) | 78.73 ms (1.00x) |
| `simple_bit` | OK | 2.663 ms (0.887x) | 75.79 ms (1.00x) | 78.45 ms (0.996x) |
| `library3372_segment_tree` | OK | 4.346 ms (1.45x) | 62.37 ms (0.827x) | 66.72 ms (0.847x) |
| `library3372_range_add_range_sum` | OK | 4.940 ms (1.65x) | 121.8 ms (1.61x) | 126.4 ms (1.61x) |
| `naive` | SKIP | - | - | - |

## point_add_range_sum_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、一点加算と区間和取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.575 ms (1.00x) | 18.43 ms (1.00x) | 21.73 ms (1.00x) |
| `simple_bit` | OK | 2.752 ms (1.07x) | 19.24 ms (1.04x) | 22.15 ms (1.02x) |
| `library3372_segment_tree` | OK | 4.546 ms (1.77x) | 38.24 ms (2.07x) | 43.08 ms (1.98x) |
| `library3372_range_add_range_sum` | OK | 5.030 ms (1.95x) | 32.63 ms (1.77x) | 37.41 ms (1.72x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、短い区間への区間和クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.430 ms (1.00x) | 17.66 ms (1.00x) | 20.09 ms (1.00x) |
| `simple_bit` | OK | 3.010 ms (1.24x) | 22.72 ms (1.29x) | 25.66 ms (1.28x) |
| `library3372_segment_tree` | OK | 4.771 ms (1.96x) | 17.85 ms (1.01x) | 22.70 ms (1.13x) |
| `library3372_range_add_range_sum` | OK | 5.002 ms (2.06x) | 28.98 ms (1.64x) | 33.45 ms (1.66x) |
| `naive` | OK | 2.330 ms (0.959x) | 9.769 ms (0.553x) | 12.10 ms (0.602x) |

## random_524288

要素数 $N = 524288$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.681 ms (1.00x) | 42.03 ms (1.00x) | 44.71 ms (1.00x) |
| `simple_bit` | OK | 3.277 ms (1.22x) | 44.15 ms (1.05x) | 47.57 ms (1.06x) |
| `library3372_segment_tree` | OK | 5.185 ms (1.93x) | 52.04 ms (1.24x) | 56.96 ms (1.27x) |
| `library3372_range_add_range_sum` | OK | 5.171 ms (1.93x) | 66.25 ms (1.58x) | 71.09 ms (1.59x) |
| `naive` | SKIP | - | - | - |

## random_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.488 ms (1.00x) | 38.46 ms (1.00x) | 40.97 ms (1.00x) |
| `simple_bit` | OK | 2.817 ms (1.13x) | 40.13 ms (1.04x) | 42.95 ms (1.05x) |
| `library3372_segment_tree` | OK | 8.020 ms (3.22x) | 45.28 ms (1.18x) | 55.03 ms (1.34x) |
| `library3372_range_add_range_sum` | OK | 4.863 ms (1.95x) | 61.60 ms (1.60x) | 66.50 ms (1.62x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
