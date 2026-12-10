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
| `library3372` | OK | 130.5 us (1.00x) | 134.3 us (1.00x) | 267.6 us (1.00x) |
| `iterative_dfs` | OK | 303.2 us (2.32x) | 82.38 us (0.614x) | 388.9 us (1.45x) |
| `recursive_dfs` | OK | 290.5 us (2.23x) | 53.63 us (0.399x) | 345.1 us (1.29x) |

## dag_large

頂点数 $N = 500000$、辺数 $M = 2000000$ の閉路を含まない有向非巡回グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.69 ms (1.00x) | 45.43 ms (1.00x) | 57.12 ms (1.00x) |
| `iterative_dfs` | OK | 137.6 ms (11.8x) | 87.44 ms (1.92x) | 225.1 ms (3.94x) |
| `recursive_dfs` | OK | 129.1 ms (11.0x) | 77.42 ms (1.70x) | 206.5 ms (3.62x) |

## forest_small

頂点数 $N = 2000$、辺数 $M = 1800$ の閉路を含まない無向森のケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.07 us (1.00x) | 15.71 us (1.00x) | 26.94 us (1.00x) |
| `iterative_dfs` | OK | 87.59 us (7.91x) | 41.86 us (2.67x) | 129.6 us (4.81x) |
| `recursive_dfs` | OK | 85.32 us (7.71x) | 33.76 us (2.15x) | 119.7 us (4.44x) |

## forest_large

頂点数 $N = 500000$、辺数 $M = 450000$ の閉路を含まない無向森のケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.639 ms (1.00x) | 5.507 ms (1.00x) | 8.166 ms (1.00x) |
| `iterative_dfs` | OK | 58.67 ms (22.2x) | 64.51 ms (11.7x) | 120.8 ms (14.8x) |
| `recursive_dfs` | OK | 58.01 ms (22.0x) | 53.30 ms (9.68x) | 111.1 ms (13.6x) |

## long_cycle_directed

頂点数 $N = 500000$ の大きな閉路 1 つだけからなる有向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.744 ms (1.00x) | 30.60 ms (1.00x) | 33.36 ms (1.00x) |
| `iterative_dfs` | OK | 25.03 ms (9.12x) | 154.9 ms (5.06x) | 182.4 ms (5.47x) |
| `recursive_dfs` | OK | 23.64 ms (8.61x) | 173.8 ms (5.68x) | 201.0 ms (6.03x) |

## long_cycle_undirected

頂点数 $N = 500000$ の大きな閉路 1 つだけからなる無向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 3.598 ms (1.00x) | 49.37 ms (1.00x) | 52.59 ms (1.00x) |
| `iterative_dfs` | OK | 60.52 ms (16.8x) | 140.2 ms (2.84x) | 199.7 ms (3.80x) |
| `recursive_dfs` | OK | 61.32 ms (17.0x) | 169.4 ms (3.43x) | 228.1 ms (4.34x) |

## random_directed_small

頂点数 $N = 2000$、辺数 $M = 8000$ のランダムな有向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 36.14 us (1.00x) | 36.86 us (1.00x) | 73.10 us (1.00x) |
| `iterative_dfs` | OK | 175.6 us (4.86x) | 7.80 us (0.212x) | 183.5 us (2.51x) |
| `recursive_dfs` | OK | 168.3 us (4.66x) | 4.85 us (0.131x) | 173.0 us (2.37x) |

## random_undirected_small

頂点数 $N = 2000$、辺数 $M = 8000$ のランダムな無向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 36.33 us (1.00x) | 13.08 us (1.00x) | 49.42 us (1.00x) |
| `iterative_dfs` | OK | 283.0 us (7.79x) | 9.43 us (0.721x) | 292.6 us (5.92x) |
| `recursive_dfs` | OK | 279.0 us (7.68x) | 6.92 us (0.529x) | 286.0 us (5.79x) |

## random_directed_large

頂点数 $N = 500000$、辺数 $M = 2000000$ のランダムな有向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.86 ms (1.00x) | 21.22 ms (1.00x) | 33.08 ms (1.00x) |
| `iterative_dfs` | OK | 161.6 ms (13.6x) | 3.211 ms (0.151x) | 164.8 ms (4.98x) |
| `recursive_dfs` | OK | 149.2 ms (12.6x) | 2.477 ms (0.117x) | 151.6 ms (4.58x) |

## random_undirected_large

頂点数 $N = 500000$、辺数 $M = 2000000$ のランダムな無向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.97 ms (1.00x) | 9.151 ms (1.00x) | 21.16 ms (1.00x) |
| `iterative_dfs` | OK | 270.3 ms (22.6x) | 3.339 ms (0.365x) | 273.8 ms (12.9x) |
| `recursive_dfs` | OK | 270.0 ms (22.5x) | 2.437 ms (0.266x) | 272.4 ms (12.9x) |

## broom_undirected_large

頂点数 $N = 500000$、辺数 $M = 500000$ で、探索が深くなりやすい無向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.828 ms (1.00x) | 29.22 ms (1.00x) | 32.47 ms (1.00x) |
| `iterative_dfs` | OK | 33.69 ms (11.9x) | 28.14 ms (0.963x) | 61.83 ms (1.90x) |
| `recursive_dfs` | OK | 35.45 ms (12.5x) | 38.65 ms (1.32x) | 74.10 ms (2.28x) |

## late_cycle_directed_large

頂点数 $N = 500000$、辺数 $M = 2000000$ で、探索の終盤になって初めて閉路が見つかる有向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.90 ms (1.00x) | 81.00 ms (1.00x) | 92.84 ms (1.00x) |
| `iterative_dfs` | OK | 154.8 ms (13.0x) | 151.6 ms (1.87x) | 309.8 ms (3.34x) |
| `recursive_dfs` | OK | 157.8 ms (13.3x) | 184.1 ms (2.27x) | 335.5 ms (3.61x) |

## self_loop_directed_large

頂点数 $N = 500000$、辺数 $M = 2000000$ で、多数の自己ループを含む有向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.02 ms (1.00x) | 2.973 ms (1.00x) | 15.08 ms (1.00x) |
| `iterative_dfs` | OK | 132.8 ms (11.1x) | 13.16 ms (4.43x) | 146.2 ms (9.69x) |
| `recursive_dfs` | OK | 132.3 ms (11.0x) | 10.26 ms (3.45x) | 142.7 ms (9.46x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
