# tree_diameter

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::TreeDiameter` による実装です。 |
| `std_3bfs` | BFS を 3 回行う一般的な実装です。 |
| `naive` | 全頂点から探索を行う素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `build` | 木への辺の追加と前計算時間です。 |
| `query` | 離心数・中心・端点グループの取得時間です。 |
| `total` | 全体の実行時間です。 |

## random_small

頂点数 $N = 1000$ のランダムな木のケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 47.95 us (1.00x) | 20.78 us (1.00x) | 69.11 us (1.00x) |
| `std_3bfs` | OK | 81.38 us (1.70x) | 21.47 us (1.03x) | 102.9 us (1.49x) |
| `naive` | OK | 4.446 ms (92.7x) | 3.36 us (0.162x) | 4.449 ms (64.4x) |

## random_large

頂点数 $N = 500000$ のランダムな木のケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 55.12 ms (1.00x) | 21.62 ms (1.00x) | 78.01 ms (1.00x) |
| `std_3bfs` | OK | 124.6 ms (2.26x) | 29.71 ms (1.37x) | 154.3 ms (1.98x) |
| `naive` | SKIP | - | - | - |

## line_small

頂点数 $N = 1000$ のパスグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 40.50 us (1.00x) | 14.11 us (1.00x) | 55.04 us (1.00x) |
| `std_3bfs` | OK | 68.04 us (1.68x) | 15.69 us (1.11x) | 83.90 us (1.52x) |
| `naive` | OK | 7.589 ms (187x) | 8.79 us (0.623x) | 7.603 ms (138x) |

## line_large

頂点数 $N = 500000$ のパスグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 102.5 ms (1.00x) | 39.76 ms (1.00x) | 142.3 ms (1.00x) |
| `std_3bfs` | OK | 446.7 ms (4.36x) | 154.3 ms (3.88x) | 602.6 ms (4.24x) |
| `naive` | SKIP | - | - | - |

## binary_small

頂点数 $N = 1000$ の二分木のケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 36.73 us (1.00x) | 21.06 us (1.00x) | 58.45 us (1.00x) |
| `std_3bfs` | OK | 66.60 us (1.81x) | 22.61 us (1.07x) | 89.64 us (1.53x) |
| `naive` | OK | 3.788 ms (103x) | 20.12 us (0.955x) | 3.808 ms (65.1x) |

## binary_large

頂点数 $N = 500000$ の二分木のケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 52.21 ms (1.00x) | 22.32 ms (1.00x) | 73.42 ms (1.00x) |
| `std_3bfs` | OK | 127.7 ms (2.45x) | 26.22 ms (1.17x) | 153.8 ms (2.09x) |
| `naive` | SKIP | - | - | - |

## caterpillar_large

頂点数 $N = 500000$ の毛虫グラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 72.65 ms (1.00x) | 26.43 ms (1.00x) | 99.35 ms (1.00x) |
| `std_3bfs` | OK | 187.3 ms (2.58x) | 46.11 ms (1.74x) | 233.9 ms (2.35x) |
| `naive` | SKIP | - | - | - |

## star_small

頂点数 $N = 1000$ のスターグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 28.39 us (1.00x) | 63.68 us (1.00x) | 93.08 us (1.00x) |
| `std_3bfs` | OK | 45.42 us (1.60x) | 64.05 us (1.01x) | 110.3 us (1.18x) |
| `naive` | OK | 3.328 ms (117x) | 266.0 us (4.18x) | 3.613 ms (38.8x) |

## star_large

頂点数 $N = 500000$ のスターグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 29.02 ms (1.00x) | 76.40 ms (1.00x) | 105.4 ms (1.00x) |
| `std_3bfs` | OK | 50.11 ms (1.73x) | 84.51 ms (1.11x) | 134.6 ms (1.28x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
