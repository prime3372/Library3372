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
| `library3372` | OK | 17.96 us (1.00x) | 1.323 ms (1.00x) | 1.340 ms (1.00x) |
| `bottom_up_naive_push` | OK | 17.35 us (0.966x) | 1.082 ms (0.818x) | 1.100 ms (0.821x) |
| `recursive_lazy_segment_tree` | OK | 48.38 us (2.69x) | 1.278 ms (0.966x) | 1.331 ms (0.993x) |
| `naive` | OK | - | 1.209 ms (0.914x) | 1.209 ms (0.902x) |

## build_heavy_large

要素数 $N = 1000000$、クエリ数 $Q = 10$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.70 ms (1.00x) | 17.89 us (1.00x) | 12.72 ms (1.00x) |
| `bottom_up_naive_push` | OK | 12.28 ms (0.966x) | 10.55 us (0.589x) | 12.29 ms (0.966x) |
| `recursive_lazy_segment_tree` | OK | 28.97 ms (2.28x) | 14.88 us (0.831x) | 28.98 ms (2.28x) |
| `naive` | OK | - | 500.2 us (28.0x) | 500.2 us (0.0393x) |

## random_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ のランダムな混合クエリを処理するケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.162 ms (1.00x) | 374.2 ms (1.00x) | 380.4 ms (1.00x) |
| `bottom_up_naive_push` | OK | 5.792 ms (0.940x) | 347.3 ms (0.928x) | 352.9 ms (0.928x) |
| `recursive_lazy_segment_tree` | OK | 14.69 ms (2.38x) | 491.9 ms (1.31x) | 505.5 ms (1.33x) |
| `naive` | SKIP | - | - | - |

## apply_prod_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、区間更新と区間和取得を中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.306 ms (1.00x) | 425.3 ms (1.00x) | 431.6 ms (1.00x) |
| `bottom_up_naive_push` | OK | 6.609 ms (1.05x) | 385.4 ms (0.906x) | 392.0 ms (0.908x) |
| `recursive_lazy_segment_tree` | OK | 14.91 ms (2.36x) | 540.4 ms (1.27x) | 555.3 ms (1.29x) |
| `naive` | SKIP | - | - | - |

## short_range_large

要素数 $N = 500000$、クエリ数 $Q = 1000000$ で、短い区間への操作を中心とするケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 7.342 ms (1.00x) | 261.2 ms (1.00x) | 269.9 ms (1.00x) |
| `bottom_up_naive_push` | OK | 7.040 ms (0.959x) | 137.6 ms (0.527x) | 145.2 ms (0.538x) |
| `recursive_lazy_segment_tree` | OK | 14.80 ms (2.02x) | 236.0 ms (0.903x) | 250.8 ms (0.929x) |
| `naive` | OK | - | 15.40 ms (0.0590x) | 15.40 ms (0.0571x) |

## odd_endpoints_524289

要素数 $N = 524289$、クエリ数 $Q = 1000000$ で、区間の端点が奇数の位置に偏るケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.35 ms (1.00x) | 415.5 ms (1.00x) | 426.8 ms (1.00x) |
| `bottom_up_naive_push` | OK | 12.54 ms (1.11x) | 386.5 ms (0.930x) | 399.1 ms (0.935x) |
| `recursive_lazy_segment_tree` | OK | 15.61 ms (1.38x) | 504.9 ms (1.22x) | 520.6 ms (1.22x) |
| `naive` | SKIP | - | - | - |

## sparse_apply_large

要素数 $N = 524288$、クエリ数 $Q = 1000000$ で、更新の頻度が低く取得が多いケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 6.565 ms (1.00x) | 342.7 ms (1.00x) | 348.6 ms (1.00x) |
| `bottom_up_naive_push` | OK | 6.270 ms (0.955x) | 291.7 ms (0.851x) | 298.2 ms (0.855x) |
| `recursive_lazy_segment_tree` | OK | 15.57 ms (2.37x) | 408.3 ms (1.19x) | 423.3 ms (1.21x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
