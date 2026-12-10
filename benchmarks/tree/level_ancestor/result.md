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
| `library3372` | OK | 49.28 us (1.00x) | 34.41 us (1.00x) | 84.19 us (1.00x) |
| `binary_lifting` | OK | 30.04 us (0.610x) | 48.26 us (1.40x) | 79.08 us (0.939x) |
| `naive` | OK | 14.65 us (0.297x) | 42.46 us (1.23x) | 57.10 us (0.678x) |

## random_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ で、`up` と `jump` をランダムに混ぜたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 57.50 ms (1.00x) | 30.10 ms (1.00x) | 86.85 ms (1.00x) |
| `binary_lifting` | OK | 53.54 ms (0.931x) | 461.2 ms (15.3x) | 518.1 ms (5.97x) |
| `naive` | SKIP | - | - | - |

## up_only_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ で、`up` クエリのみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 60.41 ms (1.00x) | 15.39 ms (1.00x) | 75.56 ms (1.00x) |
| `binary_lifting` | OK | 53.68 ms (0.889x) | 8.538 ms (0.555x) | 62.40 ms (0.826x) |
| `naive` | SKIP | - | - | - |

## jump_only_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ で、`jump` クエリのみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 56.88 ms (1.00x) | 35.60 ms (1.00x) | 92.48 ms (1.00x) |
| `binary_lifting` | OK | 53.25 ms (0.936x) | 928.7 ms (26.1x) | 979.7 ms (10.6x) |
| `naive` | SKIP | - | - | - |

## chain_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ のチェーン木で、`up` と `jump` をランダムに混ぜたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 52.92 ms (1.00x) | 10.88 ms (1.00x) | 63.73 ms (1.00x) |
| `binary_lifting` | OK | 162.5 ms (3.07x) | 306.1 ms (28.1x) | 468.6 ms (7.35x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
