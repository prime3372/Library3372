# level_ancestor

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::LowestCommonAncestor` の `up` と `jump` による実装です。 |
| `binary_lifting` | ダブリングテーブルを用いた一般的な実装です。 |
| `naive` | 親ポインタを 1 辺ずつ辿る素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `build` | 木の前計算時間です。 |
| `queries` | 全クエリの処理時間です。 |
| `total` | 前計算とクエリ処理を含めた全体の実行時間です。 |

## random_small

頂点数 $N = 1000$、クエリ数 $Q = 2000$ で、`up` と `jump` をランダムに混ぜたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 55.50 us (1.00x) | 37.43 us (1.00x) | 93.36 us (1.00x) |
| `binary_lifting` | OK | 33.13 us (0.597x) | 51.64 us (1.38x) | 84.68 us (0.907x) |
| `naive` | OK | 15.86 us (0.286x) | 46.00 us (1.23x) | 62.02 us (0.664x) |

## random_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ で、`up` と `jump` をランダムに混ぜたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 62.16 ms (1.00x) | 32.44 ms (1.00x) | 96.10 ms (1.00x) |
| `binary_lifting` | OK | 58.13 ms (0.935x) | 459.0 ms (14.1x) | 512.1 ms (5.33x) |
| `naive` | SKIP | - | - | - |

## up_only_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ で、`up` クエリのみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 58.40 ms (1.00x) | 16.29 ms (1.00x) | 74.66 ms (1.00x) |
| `binary_lifting` | OK | 52.74 ms (0.903x) | 8.607 ms (0.528x) | 61.27 ms (0.821x) |
| `naive` | SKIP | - | - | - |

## jump_only_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ で、`jump` クエリのみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 61.73 ms (1.00x) | 39.93 ms (1.00x) | 99.56 ms (1.00x) |
| `binary_lifting` | OK | 55.44 ms (0.898x) | 907.2 ms (22.7x) | 961.0 ms (9.65x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
