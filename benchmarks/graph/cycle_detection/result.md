# cycle_detection

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::CycleDetection` による実装です。 |
| `iterative_dfs` | スタックを用いた反復 DFS による実装です。 |
| `recursive_dfs` | 再帰 DFS による一般的な閉路検出の実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `add` | 辺の追加時間です。 |
| `detect` | 閉路検出の実行時間です。 |
| `total` | 辺の追加と閉路検出を含めた全体の実行時間です。 |

## dag_small

頂点数 $N = 2000$、辺数 $M = 20000$ の閉路を含まない有向非巡回グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 129.8 us (1.00x) | 134.2 us (1.00x) | 267.0 us (1.00x) |
| `iterative_dfs` | OK | 301.1 us (2.32x) | 82.50 us (0.615x) | 385.9 us (1.45x) |
| `recursive_dfs` | OK | 291.2 us (2.24x) | 53.77 us (0.401x) | 347.6 us (1.30x) |

## dag_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ の閉路を含まない有向非巡回グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 13.38 ms (1.00x) | 45.36 ms (1.00x) | 57.90 ms (1.00x) |
| `iterative_dfs` | OK | 135.8 ms (10.2x) | 81.40 ms (1.79x) | 215.5 ms (3.72x) |
| `recursive_dfs` | OK | 129.8 ms (9.70x) | 72.74 ms (1.60x) | 206.9 ms (3.57x) |

## forest_small

頂点数 $N = 2000$、辺数 $M = 1800$ の閉路を含まない無向森のケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 10.14 us (1.00x) | 15.56 us (1.00x) | 25.88 us (1.00x) |
| `iterative_dfs` | OK | 82.15 us (8.10x) | 40.57 us (2.61x) | 122.7 us (4.74x) |
| `recursive_dfs` | OK | 81.46 us (8.03x) | 32.54 us (2.09x) | 114.5 us (4.42x) |

## forest_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 450000$ の閉路を含まない無向森のケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.606 ms (1.00x) | 5.403 ms (1.00x) | 8.046 ms (1.00x) |
| `iterative_dfs` | OK | 57.19 ms (21.9x) | 64.32 ms (11.9x) | 121.3 ms (15.1x) |
| `recursive_dfs` | OK | 57.95 ms (22.2x) | 52.05 ms (9.63x) | 111.9 ms (13.9x) |

## long_cycle_directed

頂点数 $N = 5 \times 10^5$、辺数 $M = 5 \times 10^5$ の大きな閉路 1 つだけからなる有向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.676 ms (1.00x) | 29.64 ms (1.00x) | 32.42 ms (1.00x) |
| `iterative_dfs` | OK | 23.68 ms (8.85x) | 158.8 ms (5.36x) | 181.3 ms (5.59x) |
| `recursive_dfs` | OK | 23.65 ms (8.84x) | 167.5 ms (5.65x) | 190.0 ms (5.86x) |

## long_cycle_undirected

頂点数 $N = 5 \times 10^5$、辺数 $M = 5 \times 10^5$ の大きな閉路 1 つだけからなる無向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.768 ms (1.00x) | 56.82 ms (1.00x) | 59.59 ms (1.00x) |
| `iterative_dfs` | OK | 68.41 ms (24.7x) | 148.0 ms (2.60x) | 216.3 ms (3.63x) |
| `recursive_dfs` | OK | 63.19 ms (22.8x) | 161.3 ms (2.84x) | 233.7 ms (3.92x) |

## random_directed_small

頂点数 $N = 2000$、辺数 $M = 8000$ のランダムな有向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 36.30 us (1.00x) | 36.90 us (1.00x) | 73.18 us (1.00x) |
| `iterative_dfs` | OK | 175.2 us (4.83x) | 7.82 us (0.212x) | 183.4 us (2.51x) |
| `recursive_dfs` | OK | 168.6 us (4.64x) | 4.91 us (0.133x) | 173.6 us (2.37x) |

## random_undirected_small

頂点数 $N = 2000$、辺数 $M = 8000$ のランダムな無向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 36.95 us (1.00x) | 13.05 us (1.00x) | 50.03 us (1.00x) |
| `iterative_dfs` | OK | 283.7 us (7.68x) | 9.55 us (0.732x) | 293.4 us (5.86x) |
| `recursive_dfs` | OK | 279.6 us (7.57x) | 7.20 us (0.552x) | 287.1 us (5.74x) |

## random_directed_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ のランダムな有向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.53 ms (1.00x) | 21.01 ms (1.00x) | 33.33 ms (1.00x) |
| `iterative_dfs` | OK | 149.6 ms (13.0x) | 3.161 ms (0.150x) | 152.8 ms (4.58x) |
| `recursive_dfs` | OK | 154.6 ms (13.4x) | 2.419 ms (0.115x) | 156.9 ms (4.71x) |

## random_undirected_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ のランダムな無向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.79 ms (1.00x) | 8.959 ms (1.00x) | 21.38 ms (1.00x) |
| `iterative_dfs` | OK | 274.6 ms (23.3x) | 2.963 ms (0.331x) | 277.7 ms (13.0x) |
| `recursive_dfs` | OK | 268.1 ms (22.7x) | 2.247 ms (0.251x) | 270.4 ms (12.6x) |

## broom_undirected_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 5 \times 10^5$ で、探索が深くなりやすい無向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.816 ms (1.00x) | 27.56 ms (1.00x) | 30.37 ms (1.00x) |
| `iterative_dfs` | OK | 32.17 ms (11.4x) | 24.88 ms (0.903x) | 58.19 ms (1.92x) |
| `recursive_dfs` | OK | 32.31 ms (11.5x) | 37.73 ms (1.37x) | 69.67 ms (2.29x) |

## late_cycle_directed_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ で、探索の終盤になって初めて閉路が見つかる有向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.11 ms (1.00x) | 88.87 ms (1.00x) | 99.98 ms (1.00x) |
| `iterative_dfs` | OK | 151.7 ms (13.7x) | 155.1 ms (1.74x) | 312.0 ms (3.12x) |
| `recursive_dfs` | OK | 153.0 ms (13.8x) | 169.2 ms (1.90x) | 325.0 ms (3.25x) |

## self_loop_directed_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ で、多数の自己ループを含む有向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.96 ms (1.00x) | 2.924 ms (1.00x) | 14.80 ms (1.00x) |
| `iterative_dfs` | OK | 131.5 ms (11.0x) | 12.75 ms (4.36x) | 144.8 ms (9.78x) |
| `recursive_dfs` | OK | 131.7 ms (11.0x) | 10.25 ms (3.51x) | 142.1 ms (9.60x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
