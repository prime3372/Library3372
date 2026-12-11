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
| `library3372` | OK | 51.05 us (1.00x) | 109.6 us (1.00x) | 161.1 us (1.00x) |
| `kosaraju` | OK | 229.8 us (4.50x) | 128.4 us (1.17x) | 359.6 us (2.23x) |
| `naive` | OK | 130.0 us (2.55x) | 86.84 ms (792x) | 86.98 ms (540x) |

## random_unsat_large

変数数 $N = 5 \times 10^5$、節数 $M = 1500000$ の充足不能になりやすいランダムなケースです。

| solution | status | add | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 31.75 ms (1.00x) | 230.1 ms (1.00x) | 261.8 ms (1.00x) |
| `kosaraju` | OK | 571.2 ms (18.0x) | 489.9 ms (2.13x) | 1061 ms (4.05x) |
| `naive` | SKIP | - | - | - |

## phase_transition_large

変数数 $N = 5 \times 10^5$、節数 $M = 5 \times 10^5$ で、充足可能と不能の相転移付近にあるランダムなケースです。

| solution | status | add | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 7.886 ms (1.00x) | 63.84 ms (1.00x) | 71.72 ms (1.00x) |
| `kosaraju` | OK | 181.6 ms (23.0x) | 154.9 ms (2.43x) | 337.9 ms (4.71x) |
| `naive` | SKIP | - | - | - |

## planted_small

変数数 $N = 1500$、節数 $M = 3000$ で、解が存在するように構成されたケースです。

| solution | status | add | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 52.64 us (1.00x) | 98.67 us (1.00x) | 153.4 us (1.00x) |
| `kosaraju` | OK | 232.2 us (4.41x) | 131.6 us (1.33x) | 366.1 us (2.39x) |
| `naive` | OK | 135.1 us (2.57x) | 50.65 ms (513x) | 50.83 ms (331x) |

## planted_large

変数数 $N = 5 \times 10^5$、節数 $M = 1500000$ で、解が存在するように構成されたケースです。

| solution | status | add | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 30.80 ms (1.00x) | 229.4 ms (1.00x) | 260.2 ms (1.00x) |
| `kosaraju` | OK | 567.1 ms (18.4x) | 461.1 ms (2.01x) | 1027 ms (3.95x) |
| `naive` | SKIP | - | - | - |

## max_large

変数数 $N = 10^6$、節数 $M = 2 \times 10^6$ で、解が存在するように構成されたケースです。

| solution | status | add | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 34.82 ms (1.00x) | 513.0 ms (1.00x) | 547.1 ms (1.00x) |
| `kosaraju` | OK | 812.3 ms (23.3x) | 800.1 ms (1.56x) | 1629 ms (2.98x) |
| `naive` | SKIP | - | - | - |

## chain_large

変数数 $N = 5 \times 10^5$、節数 $M = 999999$ で、含意グラフが長い鎖状になるケースです。

| solution | status | add | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 13.73 ms (1.00x) | 84.34 ms (1.00x) | 97.73 ms (1.00x) |
| `kosaraju` | OK | 68.09 ms (4.96x) | 61.61 ms (0.730x) | 129.7 ms (1.33x) |
| `naive` | SKIP | - | - | - |

## cross_chain_large

変数数 $N = 5 \times 10^5$、節数 $M = 5 \times 10^5$ で、含意グラフが交差する鎖状構造を持つケースです。

| solution | status | add | solve | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 7.026 ms (1.00x) | 60.49 ms (1.00x) | 68.07 ms (1.00x) |
| `kosaraju` | OK | 53.24 ms (7.58x) | 40.40 ms (0.668x) | 91.91 ms (1.35x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
