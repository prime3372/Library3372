# topological_sort

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::TopologicalSort` による実装です。 |
| `dfs_postorder` | CSR 形式と反復 DFS の帰りがけ順による実装です。 |
| `library3372_strongly_connected_components` | `library3372::StronglyConnectedComponents` による別解法です。 |
| `std_vector_adj` | 隣接リストと `std::queue` を用いた Kahn 法による実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `add` | 辺の追加時間です。 |
| `sort` | トポロジカルソートの実行時間です。 |
| `total` | 辺の追加とトポロジカルソートを含めた全体の実行時間です。 |

## random_dag_small

頂点数 $N = 2000$、辺数 $M = 20000$ のランダムな有向非巡回グラフのケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 129.9 us (1.00x) | 79.78 us (1.00x) | 210.7 us (1.00x) |
| `dfs_postorder` | OK | 129.2 us (0.994x) | 80.22 us (1.01x) | 209.6 us (0.995x) |
| `library3372_strongly_connected_components` | OK | 133.4 us (1.03x) | 125.7 us (1.58x) | 259.9 us (1.23x) |
| `std_vector_adj` | OK | 254.9 us (1.96x) | 44.17 us (0.554x) | 299.6 us (1.42x) |

## random_dag_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ のランダムな有向非巡回グラフのケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.58 ms (1.00x) | 33.98 ms (1.00x) | 45.22 ms (1.00x) |
| `dfs_postorder` | OK | 11.30 ms (0.975x) | 33.56 ms (0.988x) | 45.24 ms (1.00x) |
| `library3372_strongly_connected_components` | OK | 12.21 ms (1.05x) | 69.41 ms (2.04x) | 81.20 ms (1.80x) |
| `std_vector_adj` | OK | 115.4 ms (9.96x) | 46.17 ms (1.36x) | 162.5 ms (3.59x) |

## layered_dag_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$、層数 $20$ の層状有向非巡回グラフのケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.56 ms (1.00x) | 35.22 ms (1.00x) | 46.67 ms (1.00x) |
| `dfs_postorder` | OK | 11.67 ms (1.01x) | 35.75 ms (1.01x) | 47.16 ms (1.01x) |
| `library3372_strongly_connected_components` | OK | 12.29 ms (1.06x) | 71.72 ms (2.04x) | 84.29 ms (1.81x) |
| `std_vector_adj` | OK | 118.7 ms (10.3x) | 42.73 ms (1.21x) | 161.4 ms (3.46x) |

## chain_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 499999$ の単一の有向パスのケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.806 ms (1.00x) | 20.40 ms (1.00x) | 23.08 ms (1.00x) |
| `dfs_postorder` | OK | 2.878 ms (1.03x) | 21.23 ms (1.04x) | 24.36 ms (1.06x) |
| `library3372_strongly_connected_components` | OK | 2.932 ms (1.05x) | 76.06 ms (3.73x) | 78.86 ms (3.42x) |
| `std_vector_adj` | OK | 26.43 ms (9.42x) | 16.84 ms (0.825x) | 44.07 ms (1.91x) |

## late_cycle_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ で、頂点 $0, \dots, N - 3$ が有向非巡回グラフ、頂点 $N - 2, N - 1$ が独立した長さ $2$ の有向閉路となるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 13.24 ms (1.00x) | 37.18 ms (1.00x) | 49.70 ms (1.00x) |
| `dfs_postorder` | OK | 11.97 ms (0.904x) | 35.59 ms (0.957x) | 47.55 ms (0.957x) |
| `library3372_strongly_connected_components` | OK | 13.14 ms (0.992x) | 75.47 ms (2.03x) | 89.26 ms (1.80x) |
| `std_vector_adj` | OK | 126.2 ms (9.53x) | 41.91 ms (1.13x) | 168.9 ms (3.40x) |

## self_loop_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ で、辺列の末尾に自己辺を含むグラフのケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.91 ms (1.00x) | 3.179 ms (1.00x) | 16.20 ms (1.00x) |
| `dfs_postorder` | OK | 12.07 ms (0.935x) | 24.54 ms (7.72x) | 37.49 ms (2.31x) |
| `library3372_strongly_connected_components` | OK | 13.60 ms (1.05x) | 0.02 us (0.00000661x) | 13.60 ms (0.839x) |
| `std_vector_adj` | OK | 129.5 ms (10.0x) | 44.86 ms (14.1x) | 171.7 ms (10.6x) |

## random_cycle_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ の自己辺を含まないランダムな有向グラフのケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 13.49 ms (1.00x) | 17.90 ms (1.00x) | 31.40 ms (1.00x) |
| `dfs_postorder` | OK | 12.16 ms (0.902x) | 17.40 ms (0.972x) | 30.28 ms (0.964x) |
| `library3372_strongly_connected_components` | OK | 13.04 ms (0.967x) | 96.25 ms (5.38x) | 109.4 ms (3.49x) |
| `std_vector_adj` | OK | 142.1 ms (10.5x) | 946.8 us (0.0529x) | 143.0 ms (4.56x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
