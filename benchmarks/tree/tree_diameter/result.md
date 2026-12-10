# tree_diameter

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::TreeDiameter` による実装です。 |
| `std_3bfs` | BFS を 3 回行う一般的な実装です。 |
| `naive` | 全頂点から探索を行う素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `build` | 木への辺の追加と前計算時間です。 |
| `query` | 離心数・中心・端点グループの取得時間です。ハッシュ値を揃えるための整列とハッシュ計算は計測外です。 |
| `total` | 全体の実行時間です。 |

## random_small

頂点数 $N = 1000$ のランダムな木のケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 46.41 us (1.00x) | 20.57 us (1.00x) | 67.04 us (1.00x) |
| `std_3bfs` | OK | 79.96 us (1.72x) | 20.50 us (0.996x) | 100.3 us (1.50x) |
| `naive` | OK | 4.375 ms (94.3x) | 2.05 us (0.0996x) | 4.377 ms (65.3x) |

## random_large

頂点数 $N = 500000$ のランダムな木のケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 56.86 ms (1.00x) | 19.87 ms (1.00x) | 78.50 ms (1.00x) |
| `std_3bfs` | OK | 125.3 ms (2.20x) | 27.72 ms (1.39x) | 153.5 ms (1.96x) |
| `naive` | SKIP | - | - | - |

## line_small

頂点数 $N = 1000$ のパスグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 38.80 us (1.00x) | 14.19 us (1.00x) | 53.01 us (1.00x) |
| `std_3bfs` | OK | 66.93 us (1.73x) | 14.83 us (1.04x) | 81.59 us (1.54x) |
| `naive` | OK | 7.420 ms (191x) | 6.09 us (0.429x) | 7.426 ms (140x) |

## line_large

頂点数 $N = 500000$ のパスグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 84.53 ms (1.00x) | 34.77 ms (1.00x) | 117.6 ms (1.00x) |
| `std_3bfs` | OK | 394.4 ms (4.67x) | 132.4 ms (3.81x) | 534.0 ms (4.54x) |
| `naive` | SKIP | - | - | - |

## binary_small

頂点数 $N = 1000$ の二分木のケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 34.38 us (1.00x) | 8.45 us (1.00x) | 42.72 us (1.00x) |
| `std_3bfs` | OK | 64.45 us (1.87x) | 10.48 us (1.24x) | 74.90 us (1.75x) |
| `naive` | OK | 3.726 ms (108x) | 18.26 us (2.16x) | 3.744 ms (87.6x) |

## binary_large

頂点数 $N = 500000$ の二分木のケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 48.40 ms (1.00x) | 9.323 ms (1.00x) | 57.50 ms (1.00x) |
| `std_3bfs` | OK | 112.0 ms (2.31x) | 13.62 ms (1.46x) | 125.6 ms (2.18x) |
| `naive` | SKIP | - | - | - |

## caterpillar_large

頂点数 $N = 500000$ の毛虫グラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 61.53 ms (1.00x) | 22.45 ms (1.00x) | 83.98 ms (1.00x) |
| `std_3bfs` | OK | 162.9 ms (2.65x) | 39.14 ms (1.74x) | 201.1 ms (2.40x) |
| `naive` | SKIP | - | - | - |

## star_small

頂点数 $N = 1000$ のスターグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.43 us (1.00x) | 23.26 us (1.00x) | 50.05 us (1.00x) |
| `std_3bfs` | OK | 43.16 us (1.63x) | 23.72 us (1.02x) | 67.06 us (1.34x) |
| `naive` | OK | 3.192 ms (121x) | 259.5 us (11.2x) | 3.458 ms (69.1x) |

## star_large

頂点数 $N = 500000$ のスターグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 27.96 ms (1.00x) | 16.24 ms (1.00x) | 44.95 ms (1.00x) |
| `std_3bfs` | OK | 48.62 ms (1.74x) | 16.37 ms (1.01x) | 65.97 ms (1.47x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
