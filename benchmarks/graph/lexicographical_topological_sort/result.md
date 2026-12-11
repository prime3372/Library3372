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
| `library3372` | OK | 141.8 us (1.00x) | 93.44 us (1.00x) | 236.7 us (1.00x) |
| `csr_std_pq` | OK | 138.2 us (0.974x) | 116.8 us (1.25x) | 257.0 us (1.09x) |
| `std_vector_adj` | OK | 259.4 us (1.83x) | 78.67 us (0.842x) | 340.9 us (1.44x) |

## random_dag_min_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ のランダムな有向非巡回グラフで辞書順最小のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.07 ms (1.00x) | 47.12 ms (1.00x) | 59.50 ms (1.00x) |
| `csr_std_pq` | OK | 11.99 ms (0.993x) | 59.90 ms (1.27x) | 73.61 ms (1.24x) |
| `std_vector_adj` | OK | 107.9 ms (8.94x) | 98.80 ms (2.10x) | 206.2 ms (3.47x) |

## random_dag_max_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ のランダムな有向非巡回グラフで辞書順最大のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.18 ms (1.00x) | 59.47 ms (1.00x) | 71.71 ms (1.00x) |
| `csr_std_pq` | OK | 11.85 ms (0.974x) | 57.99 ms (0.975x) | 69.84 ms (0.974x) |
| `std_vector_adj` | OK | 120.3 ms (9.88x) | 118.3 ms (1.99x) | 238.9 ms (3.33x) |

## layered_dag_min_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$、層数 $20$ の層状有向非巡回グラフで辞書順最小のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 13.62 ms (1.00x) | 60.42 ms (1.00x) | 73.47 ms (1.00x) |
| `csr_std_pq` | OK | 12.76 ms (0.936x) | 62.39 ms (1.03x) | 75.07 ms (1.02x) |
| `std_vector_adj` | OK | 139.8 ms (10.3x) | 129.9 ms (2.15x) | 268.4 ms (3.65x) |

## chain_min_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 499999$ の単一の有向パスで辞書順最小のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 3.182 ms (1.00x) | 20.24 ms (1.00x) | 23.35 ms (1.00x) |
| `csr_std_pq` | OK | 3.129 ms (0.983x) | 20.72 ms (1.02x) | 24.04 ms (1.03x) |
| `std_vector_adj` | OK | 32.37 ms (10.2x) | 48.94 ms (2.42x) | 81.98 ms (3.51x) |

## heap_worst_min_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2.5 \times 10^5$ で、ヒープ操作のコストが高くなる 2 層グラフに対して辞書順最小のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 1.499 ms (1.00x) | 11.50 ms (1.00x) | 13.12 ms (1.00x) |
| `csr_std_pq` | OK | 1.500 ms (1.00x) | 28.56 ms (2.48x) | 30.12 ms (2.30x) |
| `std_vector_adj` | OK | 10.12 ms (6.75x) | 24.72 ms (2.15x) | 34.85 ms (2.66x) |

## heap_worst_max_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2.5 \times 10^5$ で、ヒープ操作のコストが高くなる 2 層グラフに対して辞書順最大のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 1.675 ms (1.00x) | 11.43 ms (1.00x) | 13.22 ms (1.00x) |
| `csr_std_pq` | OK | 1.517 ms (0.906x) | 28.68 ms (2.51x) | 30.34 ms (2.29x) |
| `std_vector_adj` | OK | 9.797 ms (5.85x) | 25.27 ms (2.21x) | 35.85 ms (2.71x) |

## late_cycle_min_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ で、終盤に長さ $2$ の有向閉路を含むグラフに対して辞書順最小のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.96 ms (1.00x) | 50.61 ms (1.00x) | 63.61 ms (1.00x) |
| `csr_std_pq` | OK | 12.25 ms (0.946x) | 63.83 ms (1.26x) | 75.94 ms (1.19x) |
| `std_vector_adj` | OK | 119.2 ms (9.20x) | 112.3 ms (2.22x) | 233.2 ms (3.67x) |

## self_loop_min_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ で、辺列の末尾に自己辺を含むグラフに対して辞書順最小のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.32 ms (1.00x) | 6.357 ms (1.00x) | 19.14 ms (1.00x) |
| `csr_std_pq` | OK | 12.45 ms (1.01x) | 5.712 ms (0.899x) | 18.32 ms (0.957x) |
| `std_vector_adj` | OK | 120.1 ms (9.75x) | 117.5 ms (18.5x) | 235.7 ms (12.3x) |

## random_cycle_min_large

頂点数 $N = 5 \times 10^5$、辺数 $M = 2 \times 10^6$ の有向閉路を含むランダムな有向グラフで辞書順最小のトポロジカル順序を求めるケースです。

| solution | status | add | sort | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 12.73 ms (1.00x) | 3.075 ms (1.00x) | 15.84 ms (1.00x) |
| `csr_std_pq` | OK | 12.69 ms (0.997x) | 2.845 ms (0.925x) | 15.70 ms (0.991x) |
| `std_vector_adj` | OK | 144.0 ms (11.3x) | 3.084 ms (1.00x) | 146.9 ms (9.28x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
