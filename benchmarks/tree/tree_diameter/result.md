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
| `library3372` | OK | 48.22 us (1.00x) | 22.82 us (1.00x) | 70.95 us (1.00x) |
| `std_3bfs` | OK | 84.97 us (1.76x) | 22.36 us (0.980x) | 107.5 us (1.52x) |
| `naive` | OK | 4.403 ms (91.3x) | 3.13 us (0.137x) | 4.406 ms (62.1x) |

## random_large

頂点数 $N = 500000$ のランダムな木のケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 51.34 ms (1.00x) | 18.83 ms (1.00x) | 69.85 ms (1.00x) |
| `std_3bfs` | OK | 121.4 ms (2.36x) | 26.25 ms (1.39x) | 147.3 ms (2.11x) |
| `naive` | SKIP | - | - | - |

## line_small

頂点数 $N = 1000$ のパスグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 38.05 us (1.00x) | 15.46 us (1.00x) | 53.78 us (1.00x) |
| `std_3bfs` | OK | 67.72 us (1.78x) | 15.52 us (1.00x) | 83.67 us (1.56x) |
| `naive` | OK | 7.362 ms (193x) | 6.42 us (0.416x) | 7.372 ms (137x) |

## line_large

頂点数 $N = 500000$ のパスグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 73.01 ms (1.00x) | 26.70 ms (1.00x) | 98.70 ms (1.00x) |
| `std_3bfs` | OK | 370.3 ms (5.07x) | 108.9 ms (4.08x) | 479.2 ms (4.85x) |
| `naive` | SKIP | - | - | - |

## binary_small

頂点数 $N = 1000$ の二分木のケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 35.41 us (1.00x) | 21.10 us (1.00x) | 57.11 us (1.00x) |
| `std_3bfs` | OK | 67.50 us (1.91x) | 22.64 us (1.07x) | 90.53 us (1.59x) |
| `naive` | OK | 3.659 ms (103x) | 19.92 us (0.944x) | 3.685 ms (64.5x) |

## binary_large

頂点数 $N = 500000$ の二分木のケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 43.78 ms (1.00x) | 19.36 ms (1.00x) | 62.68 ms (1.00x) |
| `std_3bfs` | OK | 107.0 ms (2.44x) | 21.34 ms (1.10x) | 128.2 ms (2.05x) |
| `naive` | SKIP | - | - | - |

## caterpillar_large

頂点数 $N = 500000$ の毛虫グラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 54.19 ms (1.00x) | 18.37 ms (1.00x) | 72.56 ms (1.00x) |
| `std_3bfs` | OK | 147.0 ms (2.71x) | 36.36 ms (1.98x) | 183.4 ms (2.53x) |
| `naive` | SKIP | - | - | - |

## star_small

頂点数 $N = 1000$ のスターグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.07 us (1.00x) | 62.00 us (1.00x) | 88.07 us (1.00x) |
| `std_3bfs` | OK | 44.83 us (1.79x) | 62.61 us (1.01x) | 108.1 us (1.23x) |
| `naive` | OK | 3.142 ms (125x) | 259.0 us (4.18x) | 3.408 ms (38.7x) |

## star_large

頂点数 $N = 500000$ のスターグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 23.06 ms (1.00x) | 72.54 ms (1.00x) | 97.03 ms (1.00x) |
| `std_3bfs` | OK | 43.73 ms (1.90x) | 69.03 ms (0.952x) | 112.6 ms (1.16x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
