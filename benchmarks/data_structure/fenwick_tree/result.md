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
| `library3372` | OK | 7.39 us (1.00x) | 152.1 us (1.00x) | 159.6 us (1.00x) |
| `simple_bit` | OK | 8.31 us (1.12x) | 166.7 us (1.10x) | 175.4 us (1.10x) |
| `library3372_segment_tree` | OK | 13.25 us (1.79x) | 147.1 us (0.967x) | 161.1 us (1.01x) |
| `library3372_range_add_range_sum` | OK | 14.47 us (1.96x) | 185.9 us (1.22x) | 201.4 us (1.26x) |
| `naive` | OK | 7.20 us (0.975x) | 434.3 us (2.85x) | 443.5 us (2.78x) |

## build_heavy_large

要素数 $N = 10^6$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.023 ms (1.00x) | 2.80 us (1.00x) | 6.026 ms (1.00x) |
| `simple_bit` | OK | 6.738 ms (1.12x) | 2.47 us (0.882x) | 6.741 ms (1.12x) |
| `library3372_segment_tree` | OK | 11.47 ms (1.90x) | 4.46 us (1.59x) | 11.47 ms (1.90x) |
| `library3372_range_add_range_sum` | OK | 13.24 ms (2.20x) | 4.38 us (1.57x) | 13.25 ms (2.20x) |
| `naive` | OK | 5.373 ms (0.892x) | 655.9 us (234x) | 6.052 ms (1.00x) |

## random_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 10^6$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.194 ms (1.00x) | 35.95 ms (1.00x) | 38.11 ms (1.00x) |
| `simple_bit` | OK | 2.809 ms (1.28x) | 41.78 ms (1.16x) | 44.27 ms (1.16x) |
| `library3372_segment_tree` | OK | 4.210 ms (1.92x) | 40.79 ms (1.13x) | 45.89 ms (1.20x) |
| `library3372_range_add_range_sum` | OK | 4.759 ms (2.17x) | 55.40 ms (1.54x) | 60.30 ms (1.58x) |
| `naive` | SKIP | - | - | - |

## binary_search_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 10^6$ で、二分探索クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.399 ms (1.00x) | 70.52 ms (1.00x) | 72.67 ms (1.00x) |
| `simple_bit` | OK | 2.595 ms (1.08x) | 69.25 ms (0.982x) | 71.84 ms (0.989x) |
| `library3372_segment_tree` | OK | 4.181 ms (1.74x) | 59.02 ms (0.837x) | 63.12 ms (0.869x) |
| `library3372_range_add_range_sum` | OK | 4.600 ms (1.92x) | 118.0 ms (1.67x) | 123.0 ms (1.69x) |
| `naive` | SKIP | - | - | - |

## point_add_range_sum_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 10^6$ で、一点加算と区間和取得のみで構成されたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.356 ms (1.00x) | 18.49 ms (1.00x) | 20.95 ms (1.00x) |
| `simple_bit` | OK | 2.848 ms (1.21x) | 20.45 ms (1.11x) | 23.48 ms (1.12x) |
| `library3372_segment_tree` | OK | 5.111 ms (2.17x) | 36.46 ms (1.97x) | 41.58 ms (1.98x) |
| `library3372_range_add_range_sum` | OK | 4.556 ms (1.93x) | 30.85 ms (1.67x) | 35.30 ms (1.68x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 5 \times 10^5$、クエリ数 $Q = 10^6$ で、短い区間への区間和クエリを中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.250 ms (1.00x) | 15.90 ms (1.00x) | 18.15 ms (1.00x) |
| `simple_bit` | OK | 2.641 ms (1.17x) | 21.83 ms (1.37x) | 24.41 ms (1.35x) |
| `library3372_segment_tree` | OK | 4.530 ms (2.01x) | 16.69 ms (1.05x) | 21.55 ms (1.19x) |
| `library3372_range_add_range_sum` | OK | 4.538 ms (2.02x) | 26.51 ms (1.67x) | 31.94 ms (1.76x) |
| `naive` | OK | 2.169 ms (0.964x) | 9.551 ms (0.601x) | 11.73 ms (0.646x) |

## random_524288

要素数 $N = 2^{19}$、クエリ数 $Q = 10^6$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.654 ms (1.00x) | 36.58 ms (1.00x) | 39.09 ms (1.00x) |
| `simple_bit` | OK | 2.756 ms (1.04x) | 38.55 ms (1.05x) | 41.30 ms (1.06x) |
| `library3372_segment_tree` | OK | 4.403 ms (1.66x) | 38.48 ms (1.05x) | 42.95 ms (1.10x) |
| `library3372_range_add_range_sum` | OK | 5.018 ms (1.89x) | 59.12 ms (1.62x) | 65.67 ms (1.68x) |
| `naive` | SKIP | - | - | - |

## random_524289

要素数 $N = 524289$、クエリ数 $Q = 10^6$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.723 ms (1.00x) | 40.51 ms (1.00x) | 43.23 ms (1.00x) |
| `simple_bit` | OK | 2.856 ms (1.05x) | 39.18 ms (0.967x) | 42.85 ms (0.991x) |
| `library3372_segment_tree` | OK | 12.68 ms (4.66x) | 46.45 ms (1.15x) | 56.62 ms (1.31x) |
| `library3372_range_add_range_sum` | OK | 5.977 ms (2.20x) | 61.57 ms (1.52x) | 67.55 ms (1.56x) |
| `naive` | SKIP | - | - | - |

## random_huge

要素数 $N = 10^7$、クエリ数 $Q = 10^6$ のランダムな混合クエリを処理する超巨大ケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 49.81 ms (1.00x) | 224.5 ms (1.00x) | 274.3 ms (1.00x) |
| `simple_bit` | OK | 50.21 ms (1.01x) | 235.5 ms (1.05x) | 285.7 ms (1.04x) |
| `library3372_segment_tree` | OK | 113.1 ms (2.27x) | 242.4 ms (1.08x) | 355.5 ms (1.30x) |
| `library3372_range_add_range_sum` | OK | 94.28 ms (1.89x) | 338.2 ms (1.51x) | 431.4 ms (1.57x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
