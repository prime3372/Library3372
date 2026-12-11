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
| `library3372` | OK | 47.75 us (1.00x) | 34.15 us (1.00x) | 81.81 us (1.00x) |
| `binary_lifting` | OK | 29.15 us (0.610x) | 47.49 us (1.39x) | 76.95 us (0.941x) |
| `naive` | OK | 14.40 us (0.302x) | 42.08 us (1.23x) | 56.60 us (0.692x) |

## random_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ で、`up` と `jump` をランダムに混ぜたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 57.10 ms (1.00x) | 28.57 ms (1.00x) | 87.54 ms (1.00x) |
| `binary_lifting` | OK | 53.69 ms (0.940x) | 453.6 ms (15.9x) | 507.3 ms (5.79x) |
| `naive` | SKIP | - | - | - |

## up_only_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ で、`up` クエリのみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 59.81 ms (1.00x) | 15.15 ms (1.00x) | 74.96 ms (1.00x) |
| `binary_lifting` | OK | 55.42 ms (0.927x) | 9.035 ms (0.597x) | 63.49 ms (0.847x) |
| `naive` | SKIP | - | - | - |

## jump_only_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ で、`jump` クエリのみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 57.63 ms (1.00x) | 36.53 ms (1.00x) | 94.17 ms (1.00x) |
| `binary_lifting` | OK | 53.15 ms (0.922x) | 874.0 ms (23.9x) | 927.1 ms (9.85x) |
| `naive` | SKIP | - | - | - |

## chain_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ のチェーン木で、`up` と `jump` をランダムに混ぜたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 52.28 ms (1.00x) | 11.84 ms (1.00x) | 64.70 ms (1.00x) |
| `binary_lifting` | OK | 149.7 ms (2.86x) | 271.5 ms (22.9x) | 433.6 ms (6.70x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
