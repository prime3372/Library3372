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
| `library3372` | OK | 138.4 us (1.00x) | 80.22 us (1.00x) | 220.0 us (1.00x) |
| `dfs_postorder` | OK | 136.4 us (0.985x) | 80.36 us (1.00x) | 216.4 us (0.984x) |
| `library3372_strongly_connected_components` | OK | 141.6 us (1.02x) | 126.6 us (1.58x) | 270.9 us (1.23x) |
| `std_vector_adj` | OK | 264.1 us (1.91x) | 44.47 us (0.554x) | 310.1 us (1.41x) |

## random_dag_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ のランダムな有向非巡回グラフのケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.57 ms (1.00x) | 36.10 ms (1.00x) | 48.33 ms (1.00x) |
| `dfs_postorder` | OK | 11.66 ms (1.01x) | 34.92 ms (0.968x) | 46.78 ms (0.968x) |
| `library3372_strongly_connected_components` | OK | 12.81 ms (1.11x) | 69.72 ms (1.93x) | 82.84 ms (1.71x) |
| `std_vector_adj` | OK | 108.4 ms (9.36x) | 38.82 ms (1.08x) | 147.8 ms (3.06x) |

## layered_dag_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$、層数 $20$ の層状有向非巡回グラフのケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.99 ms (1.00x) | 36.11 ms (1.00x) | 48.15 ms (1.00x) |
| `dfs_postorder` | OK | 11.46 ms (0.956x) | 36.31 ms (1.01x) | 47.75 ms (0.992x) |
| `library3372_strongly_connected_components` | OK | 12.89 ms (1.07x) | 77.14 ms (2.14x) | 89.22 ms (1.85x) |
| `std_vector_adj` | OK | 125.8 ms (10.5x) | 43.18 ms (1.20x) | 169.4 ms (3.52x) |

## chain_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 499999$ の単一の有向パスのケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.963 ms (1.00x) | 21.51 ms (1.00x) | 24.65 ms (1.00x) |
| `dfs_postorder` | OK | 2.779 ms (0.938x) | 22.24 ms (1.03x) | 24.99 ms (1.01x) |
| `library3372_strongly_connected_components` | OK | 3.063 ms (1.03x) | 80.42 ms (3.74x) | 83.64 ms (3.39x) |
| `std_vector_adj` | OK | 28.85 ms (9.74x) | 22.32 ms (1.04x) | 51.54 ms (2.09x) |

## late_cycle_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ で、終盤に長さ $2$ の有向閉路を含むグラフのケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.12 ms (1.00x) | 16.97 ms (1.00x) | 28.94 ms (1.00x) |
| `dfs_postorder` | OK | 12.02 ms (0.991x) | 15.81 ms (0.932x) | 27.76 ms (0.959x) |
| `library3372_strongly_connected_components` | OK | 12.82 ms (1.06x) | 72.65 ms (4.28x) | 86.54 ms (2.99x) |
| `std_vector_adj` | OK | 117.4 ms (9.68x) | 41.71 ms (2.46x) | 159.1 ms (5.50x) |

## self_loop_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ で、辺列の末尾に自己辺を含むグラフのケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.92 ms (1.00x) | 2.865 ms (1.00x) | 14.81 ms (1.00x) |
| `dfs_postorder` | OK | 11.56 ms (0.970x) | 24.33 ms (8.49x) | 35.70 ms (2.41x) |
| `library3372_strongly_connected_components` | OK | 12.49 ms (1.05x) | 0.02 us (0.00000698x) | 12.49 ms (0.843x) |
| `std_vector_adj` | OK | 110.6 ms (9.28x) | 42.25 ms (14.7x) | 153.3 ms (10.4x) |

## random_cycle_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ の有向閉路を含むランダムな有向グラフのケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.32 ms (1.00x) | 1.266 ms (1.00x) | 13.72 ms (1.00x) |
| `dfs_postorder` | OK | 12.16 ms (0.988x) | 16.28 ms (12.9x) | 28.41 ms (2.07x) |
| `library3372_strongly_connected_components` | OK | 13.38 ms (1.09x) | 0.02 us (0.0000166x) | 13.38 ms (0.975x) |
| `std_vector_adj` | OK | 128.9 ms (10.5x) | 915.4 us (0.723x) | 129.8 ms (9.46x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
