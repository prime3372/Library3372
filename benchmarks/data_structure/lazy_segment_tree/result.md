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
| `library3372` | OK | 17.16 us (1.00x) | 1.263 ms (1.00x) | 1.285 ms (1.00x) |
| `bottom_up_naive_push` | OK | 16.62 us (0.969x) | 1.028 ms (0.814x) | 1.046 ms (0.814x) |
| `recursive_lazy_segment_tree` | OK | 45.85 us (2.67x) | 1.226 ms (0.970x) | 1.274 ms (0.992x) |
| `naive` | OK | - | 1.152 ms (0.912x) | 1.152 ms (0.897x) |

## build_heavy_large

要素数 $N = 1000000$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.33 ms (1.00x) | 16.82 us (1.00x) | 11.35 ms (1.00x) |
| `bottom_up_naive_push` | OK | 11.33 ms (1.00x) | 10.28 us (0.611x) | 11.34 ms (0.999x) |
| `recursive_lazy_segment_tree` | OK | 26.88 ms (2.37x) | 14.74 us (0.876x) | 26.89 ms (2.37x) |
| `naive` | OK | - | 474.4 us (28.2x) | 474.4 us (0.0418x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.709 ms (1.00x) | 358.3 ms (1.00x) | 366.4 ms (1.00x) |
| `bottom_up_naive_push` | OK | 5.607 ms (0.982x) | 334.7 ms (0.934x) | 340.5 ms (0.929x) |
| `recursive_lazy_segment_tree` | OK | 13.71 ms (2.40x) | 456.0 ms (1.27x) | 469.3 ms (1.28x) |
| `naive` | SKIP | - | - | - |

## apply_prod_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、区間更新と区間和取得を中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.592 ms (1.00x) | 394.7 ms (1.00x) | 400.2 ms (1.00x) |
| `bottom_up_naive_push` | OK | 5.544 ms (0.991x) | 354.4 ms (0.898x) | 359.9 ms (0.899x) |
| `recursive_lazy_segment_tree` | OK | 13.78 ms (2.46x) | 499.3 ms (1.26x) | 513.4 ms (1.28x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、短い区間への操作を中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.760 ms (1.00x) | 244.7 ms (1.00x) | 250.5 ms (1.00x) |
| `bottom_up_naive_push` | OK | 5.982 ms (1.04x) | 129.2 ms (0.528x) | 135.8 ms (0.542x) |
| `recursive_lazy_segment_tree` | OK | 13.95 ms (2.42x) | 227.6 ms (0.930x) | 243.4 ms (0.972x) |
| `naive` | OK | - | 13.50 ms (0.0552x) | 13.50 ms (0.0539x) |

## odd_endpoints_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ で、区間の端点が奇数の位置に偏るケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 10.17 ms (1.00x) | 371.4 ms (1.00x) | 381.9 ms (1.00x) |
| `bottom_up_naive_push` | OK | 11.06 ms (1.09x) | 355.7 ms (0.958x) | 367.0 ms (0.961x) |
| `recursive_lazy_segment_tree` | OK | 14.69 ms (1.44x) | 511.7 ms (1.38x) | 526.3 ms (1.38x) |
| `naive` | SKIP | - | - | - |

## sparse_apply_large

要素数 $N = 524288$、クエリ数 $Q = 1000000$ で、更新の頻度が低く取得が多いケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.768 ms (1.00x) | 323.0 ms (1.00x) | 328.8 ms (1.00x) |
| `bottom_up_naive_push` | OK | 5.656 ms (0.981x) | 270.6 ms (0.838x) | 276.2 ms (0.840x) |
| `recursive_lazy_segment_tree` | OK | 14.15 ms (2.45x) | 356.3 ms (1.10x) | 370.4 ms (1.13x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
