# lexicographical_topological_sort

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::LexicographicalTopologicalSort` による実装です。 |
| `csr_std_pq` | CSR 形式と `std::priority_queue` を用いた Kahn 法による実装です。 |
| `std_vector_adj` | 隣接リストと `std::priority_queue` を用いた Kahn 法による実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `add` | 辺の追加時間です。 |
| `sort` | トポロジカルソートの実行時間です。 |
| `total` | 辺の追加とトポロジカルソートを含めた全体の実行時間です。 |

## random_dag_min_small

頂点数 $N = 2000$、辺数 $M = 20000$ のランダムな有向非巡回グラフで辞書順最小のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 133.3 us (1.00x) | 92.60 us (1.00x) | 227.1 us (1.00x) |
| `csr_std_pq` | OK | 133.4 us (1.00x) | 117.1 us (1.26x) | 253.6 us (1.12x) |
| `std_vector_adj` | OK | 255.8 us (1.92x) | 78.37 us (0.846x) | 334.3 us (1.47x) |

## random_dag_min_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ のランダムな有向非巡回グラフで辞書順最小のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.53 ms (1.00x) | 57.70 ms (1.00x) | 70.65 ms (1.00x) |
| `csr_std_pq` | OK | 12.32 ms (0.983x) | 57.23 ms (0.992x) | 69.56 ms (0.984x) |
| `std_vector_adj` | OK | 118.9 ms (9.48x) | 112.9 ms (1.96x) | 237.9 ms (3.37x) |

## random_dag_max_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ のランダムな有向非巡回グラフで辞書順最大のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.86 ms (1.00x) | 49.85 ms (1.00x) | 61.61 ms (1.00x) |
| `csr_std_pq` | OK | 12.45 ms (1.05x) | 59.82 ms (1.20x) | 72.76 ms (1.18x) |
| `std_vector_adj` | OK | 119.5 ms (10.1x) | 107.7 ms (2.16x) | 231.1 ms (3.75x) |

## layered_dag_min_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$、層数 $20$ の層状有向非巡回グラフで辞書順最小のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.97 ms (1.00x) | 50.13 ms (1.00x) | 62.38 ms (1.00x) |
| `csr_std_pq` | OK | 11.81 ms (0.986x) | 55.24 ms (1.10x) | 66.67 ms (1.07x) |
| `std_vector_adj` | OK | 116.8 ms (9.76x) | 102.1 ms (2.04x) | 218.5 ms (3.50x) |

## chain_min_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 499999$ の単一の有向パスで辞書順最小のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 2.885 ms (1.00x) | 18.84 ms (1.00x) | 21.60 ms (1.00x) |
| `csr_std_pq` | OK | 2.909 ms (1.01x) | 19.16 ms (1.02x) | 22.10 ms (1.02x) |
| `std_vector_adj` | OK | 31.87 ms (11.0x) | 29.32 ms (1.56x) | 64.12 ms (2.97x) |

## heap_worst_min_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2.5 \times 10^5$ で、ヒープ操作のコストが高くなる 2 層グラフに対して辞書順最小のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 1.454 ms (1.00x) | 11.39 ms (1.00x) | 13.09 ms (1.00x) |
| `csr_std_pq` | OK | 1.458 ms (1.00x) | 28.83 ms (2.53x) | 30.48 ms (2.33x) |
| `std_vector_adj` | OK | 9.819 ms (6.76x) | 24.58 ms (2.16x) | 34.54 ms (2.64x) |

## heap_worst_max_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2.5 \times 10^5$ で、ヒープ操作のコストが高くなる 2 層グラフに対して辞書順最大のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 1.465 ms (1.00x) | 11.42 ms (1.00x) | 13.20 ms (1.00x) |
| `csr_std_pq` | OK | 1.470 ms (1.00x) | 27.92 ms (2.44x) | 29.44 ms (2.23x) |
| `std_vector_adj` | OK | 9.721 ms (6.64x) | 24.82 ms (2.17x) | 35.31 ms (2.68x) |

## late_cycle_min_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ で、頂点 $0, \dots, N - 3$ が有向非巡回グラフ、頂点 $N - 2, N - 1$ が独立した長さ $2$ の有向閉路となるグラフに対して辞書順最小のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.66 ms (1.00x) | 48.12 ms (1.00x) | 59.90 ms (1.00x) |
| `csr_std_pq` | OK | 12.14 ms (1.04x) | 63.86 ms (1.33x) | 76.00 ms (1.27x) |
| `std_vector_adj` | OK | 126.4 ms (10.8x) | 113.0 ms (2.35x) | 235.3 ms (3.93x) |

## self_loop_min_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ で、辺列の末尾に自己辺を含むグラフに対して辞書順最小のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 11.75 ms (1.00x) | 5.981 ms (1.00x) | 17.88 ms (1.00x) |
| `csr_std_pq` | OK | 11.72 ms (0.998x) | 5.523 ms (0.923x) | 17.32 ms (0.969x) |
| `std_vector_adj` | OK | 107.2 ms (9.12x) | 93.78 ms (15.7x) | 205.1 ms (11.5x) |

## random_cycle_min_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ の自己辺を含まないランダムな有向グラフで辞書順最小のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.08 ms (1.00x) | 18.57 ms (1.00x) | 30.58 ms (1.00x) |
| `csr_std_pq` | OK | 12.18 ms (1.01x) | 19.62 ms (1.06x) | 32.05 ms (1.05x) |
| `std_vector_adj` | OK | 123.8 ms (10.2x) | 2.858 ms (0.154x) | 126.5 ms (4.14x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
