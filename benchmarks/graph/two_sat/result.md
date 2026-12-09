# two_sat

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::TwoSat` による実装です。 |
| `kosaraju` | Kosaraju のアルゴリズムに基づく標準的な 2-SAT の実装です。 |
| `naive` | 全探索などを用いる素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `add` | 節の追加時間です。 |
| `solve` | 充足可能性の判定と解の復元時間です。 |
| `total` | 節の追加から解の復元までの全体の実行時間です。 |

## random_small

変数数 $N = 1500$、節数 $M = 3000$ のランダムなケースです。

| solution | status | add | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 33.22 us (1.00x) | 100.3 us (1.00x) | 134.1 us (1.00x) |
| `kosaraju` | OK | 205.6 us (6.19x) | 118.2 us (1.18x) | 326.0 us (2.43x) |
| `naive` | OK | 117.6 us (3.54x) | 82.66 ms (824x) | 82.78 ms (617x) |

## random_unsat_large

変数数 $N = 500000$、節数 $M = 1500000$ の充足不能になりやすいランダムなケースです。

| solution | status | add | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 21.85 ms (1.00x) | 217.4 ms (1.00x) | 239.0 ms (1.00x) |
| `kosaraju` | OK | 563.4 ms (25.8x) | 480.5 ms (2.21x) | 1033 ms (4.32x) |
| `naive` | SKIP | - | - | - |

## phase_transition_large

変数数 $N = 500000$、節数 $M = 500000$ で、充足可能と不能の相転移付近にあるランダムなケースです。

| solution | status | add | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.598 ms (1.00x) | 62.93 ms (1.00x) | 68.65 ms (1.00x) |
| `kosaraju` | OK | 186.9 ms (33.4x) | 153.9 ms (2.44x) | 340.7 ms (4.96x) |
| `naive` | SKIP | - | - | - |

## planted_small

変数数 $N = 1500$、節数 $M = 3000$ で、解が存在するように構成されたケースです。

| solution | status | add | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 34.83 us (1.00x) | 91.29 us (1.00x) | 126.9 us (1.00x) |
| `kosaraju` | OK | 209.3 us (6.01x) | 121.7 us (1.33x) | 331.7 us (2.61x) |
| `naive` | OK | 121.2 us (3.48x) | 48.48 ms (531x) | 48.60 ms (383x) |

## planted_large

変数数 $N = 500000$、節数 $M = 1500000$ で、解が存在するように構成されたケースです。

| solution | status | add | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 22.71 ms (1.00x) | 198.3 ms (1.00x) | 220.2 ms (1.00x) |
| `kosaraju` | OK | 529.7 ms (23.3x) | 423.0 ms (2.13x) | 952.6 ms (4.33x) |
| `naive` | SKIP | - | - | - |

## max_large

変数数 $N = 1000000$、節数 $M = 2000000$ で、解が存在するように構成されたケースです。

| solution | status | add | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.62 ms (1.00x) | 458.0 ms (1.00x) | 482.9 ms (1.00x) |
| `kosaraju` | OK | 785.6 ms (30.7x) | 781.0 ms (1.71x) | 1560 ms (3.23x) |
| `naive` | SKIP | - | - | - |

## chain_large

変数数 $N = 500000$ で、含意グラフが長い鎖状になるケースです。

| solution | status | add | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.72 ms (1.00x) | 80.28 ms (1.00x) | 92.52 ms (1.00x) |
| `kosaraju` | OK | 66.74 ms (5.70x) | 58.43 ms (0.728x) | 124.6 ms (1.35x) |
| `naive` | SKIP | - | - | - |

## cross_chain_large

変数数 $N = 500000$ で、含意グラフが交差する鎖状構造を持つケースです。

| solution | status | add | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 5.771 ms (1.00x) | 55.62 ms (1.00x) | 61.55 ms (1.00x) |
| `kosaraju` | OK | 50.73 ms (8.79x) | 37.46 ms (0.673x) | 87.36 ms (1.42x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
