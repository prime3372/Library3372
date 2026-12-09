# cycle_detection

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::CycleDetection` による実装です。 |
| `iterative_dfs` | スタックを用いた反復 DFS による実装です。 |
| `recursive_dfs` | 再帰 DFS による一般的な閉路検出の実装です。 |
| `library3372_strongly_connected_components` | 有向グラフで `library3372::StronglyConnectedComponents` を併用する実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `add` | 辺の追加時間です。 |
| `detect` | 閉路検出の実行時間です。 |
| `total` | 辺の追加と閉路検出を含めた全体の実行時間です。 |

## dag_small

頂点数 $N = 2000$、辺数 $M = 20000$ の閉路を含まない有向非巡回グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 161.4 us (1.00x) | 144.8 us (1.00x) | 308.3 us (1.00x) |
| `iterative_dfs` | OK | 325.2 us (2.01x) | 88.23 us (0.610x) | 413.7 us (1.34x) |
| `recursive_dfs` | OK | 330.4 us (2.05x) | 56.55 us (0.391x) | 387.7 us (1.26x) |
| `library3372_strongly_connected_components` | OK | 161.4 us (1.00x) | 101.3 us (0.700x) | 263.6 us (0.855x) |

## dag_large

頂点数 $N = 500000$、辺数 $M = 2000000$ の閉路を含まない有向非巡回グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 13.55 ms (1.00x) | 47.82 ms (1.00x) | 61.37 ms (1.00x) |
| `iterative_dfs` | OK | 150.8 ms (11.1x) | 92.06 ms (1.93x) | 242.8 ms (3.96x) |
| `recursive_dfs` | OK | 147.9 ms (10.9x) | 83.38 ms (1.74x) | 227.7 ms (3.71x) |
| `library3372_strongly_connected_components` | OK | 13.97 ms (1.03x) | 53.17 ms (1.11x) | 67.13 ms (1.09x) |

## forest_small

頂点数 $N = 2000$、辺数 $M = 1800$ の閉路を含まない無向森のケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 10.99 us (1.00x) | 17.18 us (1.00x) | 28.27 us (1.00x) |
| `iterative_dfs` | OK | 92.29 us (8.39x) | 46.31 us (2.70x) | 139.2 us (4.92x) |
| `recursive_dfs` | OK | 91.83 us (8.35x) | 36.11 us (2.10x) | 127.9 us (4.52x) |
| `library3372_strongly_connected_components` | SKIP | - | - | - |

## forest_large

頂点数 $N = 500000$、辺数 $M = 450000$ の閉路を含まない無向森のケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 3.043 ms (1.00x) | 5.855 ms (1.00x) | 8.977 ms (1.00x) |
| `iterative_dfs` | OK | 63.01 ms (20.7x) | 70.52 ms (12.0x) | 133.1 ms (14.8x) |
| `recursive_dfs` | OK | 64.00 ms (21.0x) | 57.71 ms (9.86x) | 121.7 ms (13.6x) |
| `library3372_strongly_connected_components` | SKIP | - | - | - |

## long_cycle_directed

頂点数 $N = 500000$ の大きな閉路 1 つだけからなる有向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.980 ms (1.00x) | 31.67 ms (1.00x) | 34.69 ms (1.00x) |
| `iterative_dfs` | OK | 24.24 ms (8.14x) | 130.5 ms (4.12x) | 159.0 ms (4.58x) |
| `recursive_dfs` | OK | 23.58 ms (7.91x) | 177.2 ms (5.59x) | 200.8 ms (5.79x) |
| `library3372_strongly_connected_components` | OK | 3.037 ms (1.02x) | 54.97 ms (1.74x) | 58.10 ms (1.67x) |

## long_cycle_undirected

頂点数 $N = 500000$ の大きな閉路 1 つだけからなる無向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 3.358 ms (1.00x) | 53.98 ms (1.00x) | 57.33 ms (1.00x) |
| `iterative_dfs` | OK | 63.69 ms (19.0x) | 134.6 ms (2.49x) | 198.3 ms (3.46x) |
| `recursive_dfs` | OK | 64.99 ms (19.4x) | 178.2 ms (3.30x) | 246.9 ms (4.31x) |
| `library3372_strongly_connected_components` | SKIP | - | - | - |

## random_directed_small

頂点数 $N = 2000$、辺数 $M = 8000$ のランダムな有向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 40.28 us (1.00x) | 40.53 us (1.00x) | 81.16 us (1.00x) |
| `iterative_dfs` | OK | 179.4 us (4.45x) | 8.53 us (0.211x) | 187.8 us (2.31x) |
| `recursive_dfs` | OK | 185.1 us (4.59x) | 5.82 us (0.144x) | 191.4 us (2.36x) |
| `library3372_strongly_connected_components` | OK | 43.14 us (1.07x) | 108.3 us (2.67x) | 151.7 us (1.87x) |

## random_undirected_small

頂点数 $N = 2000$、辺数 $M = 8000$ のランダムな無向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 40.25 us (1.00x) | 13.82 us (1.00x) | 54.74 us (1.00x) |
| `iterative_dfs` | OK | 297.5 us (7.39x) | 9.97 us (0.721x) | 307.9 us (5.62x) |
| `recursive_dfs` | OK | 304.8 us (7.57x) | 7.71 us (0.558x) | 312.7 us (5.71x) |
| `library3372_strongly_connected_components` | SKIP | - | - | - |

## random_directed_large

頂点数 $N = 500000$、辺数 $M = 2000000$ のランダムな有向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.27 ms (1.00x) | 21.34 ms (1.00x) | 33.49 ms (1.00x) |
| `iterative_dfs` | OK | 151.2 ms (12.3x) | 3.264 ms (0.153x) | 154.5 ms (4.61x) |
| `recursive_dfs` | OK | 158.1 ms (12.9x) | 2.457 ms (0.115x) | 160.6 ms (4.80x) |
| `library3372_strongly_connected_components` | OK | 13.41 ms (1.09x) | 105.3 ms (4.94x) | 124.7 ms (3.72x) |

## random_undirected_large

頂点数 $N = 500000$、辺数 $M = 2000000$ のランダムな無向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.07 ms (1.00x) | 9.405 ms (1.00x) | 21.39 ms (1.00x) |
| `iterative_dfs` | OK | 271.8 ms (22.5x) | 2.976 ms (0.316x) | 274.7 ms (12.8x) |
| `recursive_dfs` | OK | 275.2 ms (22.8x) | 2.228 ms (0.237x) | 277.5 ms (13.0x) |
| `library3372_strongly_connected_components` | SKIP | - | - | - |

## broom_undirected_large

頂点数 $N = 500000$、辺数 $M = 500000$ で、探索が深くなりやすい無向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.797 ms (1.00x) | 28.39 ms (1.00x) | 31.18 ms (1.00x) |
| `iterative_dfs` | OK | 33.59 ms (12.0x) | 20.16 ms (0.710x) | 56.17 ms (1.80x) |
| `recursive_dfs` | OK | 32.07 ms (11.5x) | 37.26 ms (1.31x) | 69.30 ms (2.22x) |
| `library3372_strongly_connected_components` | SKIP | - | - | - |

## late_cycle_directed_large

頂点数 $N = 500000$、辺数 $M = 2000000$ で、探索の終盤になって初めて閉路が見つかる有向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.88 ms (1.00x) | 78.80 ms (1.00x) | 90.69 ms (1.00x) |
| `iterative_dfs` | OK | 152.9 ms (12.9x) | 146.0 ms (1.85x) | 294.0 ms (3.24x) |
| `recursive_dfs` | OK | 153.2 ms (12.9x) | 166.6 ms (2.11x) | 322.8 ms (3.56x) |
| `library3372_strongly_connected_components` | OK | 12.63 ms (1.06x) | 103.9 ms (1.32x) | 116.5 ms (1.28x) |

## self_loop_directed_large

頂点数 $N = 500000$、辺数 $M = 2000000$ で、多数の自己ループを含む有向グラフのケースです。

| solution | status | add | detect | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.84 ms (1.00x) | 2.938 ms (1.00x) | 14.77 ms (1.00x) |
| `iterative_dfs` | OK | 130.3 ms (11.0x) | 13.36 ms (4.55x) | 143.8 ms (9.74x) |
| `recursive_dfs` | OK | 133.3 ms (11.3x) | 10.36 ms (3.53x) | 143.2 ms (9.70x) |
| `library3372_strongly_connected_components` | OK | 12.46 ms (1.05x) | 0.03 us (0.00000987x) | 12.46 ms (0.844x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
