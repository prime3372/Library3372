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
| `library3372` | OK | 45.91 us (1.00x) | 20.54 us (1.00x) | 66.63 us (1.00x) |
| `std_3bfs` | OK | 78.66 us (1.71x) | 20.21 us (0.984x) | 98.94 us (1.48x) |
| `naive` | OK | 4.293 ms (93.5x) | 2.04 us (0.0994x) | 4.294 ms (64.5x) |

## random_large

頂点数 $N = 5 \times 10^5$ のランダムな木のケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 55.48 ms (1.00x) | 20.14 ms (1.00x) | 78.36 ms (1.00x) |
| `std_3bfs` | OK | 128.6 ms (2.32x) | 28.04 ms (1.39x) | 155.1 ms (1.98x) |
| `naive` | SKIP | - | - | - |

## line_small

頂点数 $N = 1000$ のパスグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 36.91 us (1.00x) | 13.75 us (1.00x) | 50.65 us (1.00x) |
| `std_3bfs` | OK | 63.45 us (1.72x) | 14.26 us (1.04x) | 77.75 us (1.54x) |
| `naive` | OK | 7.346 ms (199x) | 5.06 us (0.368x) | 7.351 ms (145x) |

## line_large

頂点数 $N = 5 \times 10^5$ のパスグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 77.31 ms (1.00x) | 30.48 ms (1.00x) | 115.0 ms (1.00x) |
| `std_3bfs` | OK | 364.6 ms (4.72x) | 113.3 ms (3.72x) | 479.4 ms (4.17x) |
| `naive` | SKIP | - | - | - |

## binary_small

頂点数 $N = 1000$ の二分木のケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 34.20 us (1.00x) | 8.49 us (1.00x) | 42.84 us (1.00x) |
| `std_3bfs` | OK | 63.86 us (1.87x) | 10.35 us (1.22x) | 74.35 us (1.74x) |
| `naive` | OK | 3.634 ms (106x) | 18.25 us (2.15x) | 3.652 ms (85.2x) |

## binary_large

頂点数 $N = 5 \times 10^5$ の二分木のケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 43.43 ms (1.00x) | 9.515 ms (1.00x) | 53.36 ms (1.00x) |
| `std_3bfs` | OK | 110.1 ms (2.54x) | 15.97 ms (1.68x) | 126.0 ms (2.36x) |
| `naive` | SKIP | - | - | - |

## caterpillar_large

頂点数 $N = 5 \times 10^5$ の毛虫グラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 65.14 ms (1.00x) | 20.70 ms (1.00x) | 85.40 ms (1.00x) |
| `std_3bfs` | OK | 163.5 ms (2.51x) | 42.14 ms (2.04x) | 205.7 ms (2.41x) |
| `naive` | SKIP | - | - | - |

## star_small

頂点数 $N = 1000$ のスターグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 25.79 us (1.00x) | 22.41 us (1.00x) | 48.29 us (1.00x) |
| `std_3bfs` | OK | 42.15 us (1.63x) | 22.87 us (1.02x) | 65.23 us (1.35x) |
| `naive` | OK | 3.143 ms (122x) | 254.5 us (11.4x) | 3.422 ms (70.9x) |

## star_large

頂点数 $N = 5 \times 10^5$ のスターグラフのケースです。

| solution | status | build | query | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 26.72 ms (1.00x) | 16.47 ms (1.00x) | 43.42 ms (1.00x) |
| `std_3bfs` | OK | 44.89 ms (1.68x) | 16.96 ms (1.03x) | 61.85 ms (1.42x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
