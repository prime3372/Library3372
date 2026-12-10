# lazy_segment_tree

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::LazySegmentTree` による実装です。 |
| `bottom_up_naive_push` | ボトムアップ実装で遅延伝播の区間判定を単純化した実装です。 |
| `recursive_lazy_segment_tree` | 再帰による一般的な遅延評価セグメント木の実装です。 |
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
| `library3372` | OK | 16.30 us (1.00x) | 1.192 ms (1.00x) | 1.209 ms (1.00x) |
| `bottom_up_naive_push` | OK | 15.58 us (0.956x) | 982.8 us (0.824x) | 998.2 us (0.826x) |
| `recursive_lazy_segment_tree` | OK | 43.28 us (2.66x) | 1.171 ms (0.982x) | 1.217 ms (1.01x) |
| `naive` | OK | - | 1.086 ms (0.911x) | 1.086 ms (0.898x) |

## build_heavy_large

要素数 $N = 1000000$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 14.44 ms (1.00x) | 26.46 us (1.00x) | 14.47 ms (1.00x) |
| `bottom_up_naive_push` | OK | 13.40 ms (0.928x) | 12.79 us (0.483x) | 13.41 ms (0.927x) |
| `recursive_lazy_segment_tree` | OK | 33.09 ms (2.29x) | 19.04 us (0.720x) | 33.11 ms (2.29x) |
| `naive` | OK | - | 413.9 us (15.6x) | 413.9 us (0.0286x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.276 ms (1.00x) | 352.4 ms (1.00x) | 358.6 ms (1.00x) |
| `bottom_up_naive_push` | OK | 5.885 ms (0.938x) | 319.0 ms (0.905x) | 324.9 ms (0.906x) |
| `recursive_lazy_segment_tree` | OK | 13.89 ms (2.21x) | 461.0 ms (1.31x) | 474.9 ms (1.32x) |
| `naive` | SKIP | - | - | - |

## apply_prod_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、区間更新と区間和取得を中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.948 ms (1.00x) | 378.4 ms (1.00x) | 384.5 ms (1.00x) |
| `bottom_up_naive_push` | OK | 5.789 ms (0.973x) | 378.4 ms (1.00x) | 384.6 ms (1.00x) |
| `recursive_lazy_segment_tree` | OK | 14.43 ms (2.43x) | 498.0 ms (1.32x) | 512.3 ms (1.33x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、短い区間への操作を中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.679 ms (1.00x) | 239.4 ms (1.00x) | 245.0 ms (1.00x) |
| `bottom_up_naive_push` | OK | 5.936 ms (1.05x) | 117.8 ms (0.492x) | 123.7 ms (0.505x) |
| `recursive_lazy_segment_tree` | OK | 13.97 ms (2.46x) | 214.5 ms (0.896x) | 228.5 ms (0.933x) |
| `naive` | OK | - | 12.20 ms (0.0510x) | 12.20 ms (0.0498x) |

## odd_endpoints_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ で、区間の端点が奇数の位置に偏るケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 10.74 ms (1.00x) | 364.9 ms (1.00x) | 376.2 ms (1.00x) |
| `bottom_up_naive_push` | OK | 11.55 ms (1.08x) | 342.0 ms (0.937x) | 353.4 ms (0.939x) |
| `recursive_lazy_segment_tree` | OK | 14.98 ms (1.40x) | 485.6 ms (1.33x) | 500.7 ms (1.33x) |
| `naive` | SKIP | - | - | - |

## sparse_apply_large

要素数 $N = 524288$、クエリ数 $Q = 1000000$ で、更新の頻度が低く取得が多いケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.806 ms (1.00x) | 304.8 ms (1.00x) | 311.8 ms (1.00x) |
| `bottom_up_naive_push` | OK | 5.673 ms (0.977x) | 263.1 ms (0.863x) | 268.7 ms (0.862x) |
| `recursive_lazy_segment_tree` | OK | 14.60 ms (2.51x) | 379.6 ms (1.25x) | 394.0 ms (1.26x) |
| `naive` | SKIP | - | - | - |

## random_huge

要素数 $N = 10000000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理する超巨大ケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 160.6 ms (1.00x) | 1090 ms (1.00x) | 1250 ms (1.00x) |
| `bottom_up_naive_push` | OK | 183.0 ms (1.14x) | 1084 ms (0.994x) | 1267 ms (1.01x) |
| `recursive_lazy_segment_tree` | OK | 284.5 ms (1.77x) | 1307 ms (1.20x) | 1588 ms (1.27x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
