# lowest_common_ancestor

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::LowestCommonAncestor` の各専用 API を使う実装です。 |
| `library3372_lca_is_ancestor` | 祖先判定を `is_ancestor` の代わりに `lca(u, v) == u` で行う実装です。 |
| `library3372_dist_on_path` | パス上判定を `on_path` の代わりに距離の和の等号判定で行う実装です。 |
| `standard_sv` | 標準的な Schieber-Vishkin 系アルゴリズムによる実装です。 |
| `euler_sparse_table` | Euler Tour と Sparse Table を用いる一般的な実装です。 |
| `library3372_heavy_light_decomposition` | `library3372::HeavyLightDecomposition` を用いて LCA 等を処理する実装です。 |
| `binary_lifting` | ダブリングテーブルを用いた一般的な実装です。 |
| `naive` | 親ポインタを 1 辺ずつ辿る素朴な実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `build` | 木の前計算時間です。 |
| `queries` | 全クエリの処理時間です。 |
| `total` | 前計算とクエリ処理を含めた全体の実行時間です。 |

## random_small

頂点数 $N = 1000$、クエリ数 $Q = 2000$ のランダムな根付き木で全クエリを混ぜたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 48.01 us (1.00x) | 23.23 us (1.00x) | 71.33 us (1.00x) |
| `library3372_lca_is_ancestor` | OK | 47.97 us (0.999x) | 24.47 us (1.05x) | 72.42 us (1.02x) |
| `library3372_dist_on_path` | OK | 48.06 us (1.00x) | 20.34 us (0.876x) | 68.38 us (0.959x) |
| `standard_sv` | OK | 94.45 us (1.97x) | 24.02 us (1.03x) | 118.5 us (1.66x) |
| `euler_sparse_table` | OK | 95.07 us (1.98x) | 17.50 us (0.753x) | 112.7 us (1.58x) |
| `library3372_heavy_light_decomposition` | OK | 36.57 us (0.762x) | 77.69 us (3.34x) | 114.3 us (1.60x) |
| `binary_lifting` | OK | 36.25 us (0.755x) | 40.39 us (1.74x) | 76.73 us (1.08x) |
| `naive` | OK | 15.51 us (0.323x) | 83.52 us (3.60x) | 99.18 us (1.39x) |

## random_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ のランダムな根付き木で全クエリを混ぜたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 58.48 ms (1.00x) | 11.02 ms (1.00x) | 70.23 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 56.73 ms (0.970x) | 12.20 ms (1.11x) | 68.93 ms (0.981x) |
| `library3372_dist_on_path` | OK | 57.31 ms (0.980x) | 10.69 ms (0.970x) | 68.00 ms (0.968x) |
| `standard_sv` | OK | 167.2 ms (2.86x) | 13.83 ms (1.25x) | 183.3 ms (2.61x) |
| `euler_sparse_table` | OK | 138.7 ms (2.37x) | 25.55 ms (2.32x) | 164.2 ms (2.34x) |
| `library3372_heavy_light_decomposition` | OK | 38.97 ms (0.666x) | 53.64 ms (4.87x) | 92.61 ms (1.32x) |
| `binary_lifting` | OK | 52.27 ms (0.894x) | 38.54 ms (3.50x) | 94.45 ms (1.34x) |
| `naive` | SKIP | - | - | - |

## lca_only_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ のランダムな木で `lca(u, v)` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 57.13 ms (1.00x) | 15.18 ms (1.00x) | 72.32 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 56.29 ms (0.985x) | 15.18 ms (1.00x) | 71.27 ms (0.986x) |
| `library3372_dist_on_path` | OK | 57.27 ms (1.00x) | 16.30 ms (1.07x) | 74.49 ms (1.03x) |
| `standard_sv` | OK | 160.6 ms (2.81x) | 20.02 ms (1.32x) | 180.5 ms (2.50x) |
| `euler_sparse_table` | OK | 138.5 ms (2.42x) | 47.44 ms (3.12x) | 185.0 ms (2.56x) |
| `library3372_heavy_light_decomposition` | OK | 38.13 ms (0.667x) | 137.4 ms (9.05x) | 174.7 ms (2.42x) |
| `binary_lifting` | OK | 44.97 ms (0.787x) | 86.65 ms (5.71x) | 134.2 ms (1.86x) |
| `naive` | SKIP | - | - | - |

## lca_rooted_only_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ のランダムな木で任意根 `lca(u, v, r)` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 54.10 ms (1.00x) | 38.03 ms (1.00x) | 93.68 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 56.05 ms (1.04x) | 38.43 ms (1.01x) | 94.48 ms (1.01x) |
| `library3372_dist_on_path` | OK | 58.14 ms (1.07x) | 41.37 ms (1.09x) | 99.52 ms (1.06x) |
| `standard_sv` | OK | 156.3 ms (2.89x) | 48.99 ms (1.29x) | 205.3 ms (2.19x) |
| `euler_sparse_table` | OK | 136.2 ms (2.52x) | 100.4 ms (2.64x) | 237.3 ms (2.53x) |
| `library3372_heavy_light_decomposition` | OK | 37.45 ms (0.692x) | 303.1 ms (7.97x) | 340.2 ms (3.63x) |
| `binary_lifting` | OK | 45.78 ms (0.846x) | 199.1 ms (5.24x) | 243.7 ms (2.60x) |
| `naive` | SKIP | - | - | - |

## on_path_only_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ のランダムな木で `on_path` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 53.99 ms (1.00x) | 49.55 ms (1.00x) | 103.4 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 54.97 ms (1.02x) | 50.36 ms (1.02x) | 105.3 ms (1.02x) |
| `library3372_dist_on_path` | OK | 55.78 ms (1.03x) | 43.03 ms (0.869x) | 99.05 ms (0.958x) |
| `standard_sv` | OK | 155.8 ms (2.89x) | 51.26 ms (1.03x) | 209.3 ms (2.02x) |
| `euler_sparse_table` | OK | 132.4 ms (2.45x) | 82.06 ms (1.66x) | 215.4 ms (2.08x) |
| `library3372_heavy_light_decomposition` | OK | 37.51 ms (0.695x) | 160.0 ms (3.23x) | 199.1 ms (1.92x) |
| `binary_lifting` | OK | 43.48 ms (0.805x) | 141.4 ms (2.85x) | 184.8 ms (1.79x) |
| `naive` | SKIP | - | - | - |

## is_ancestor_only_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ のランダムな木で `is_ancestor` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 54.27 ms (1.00x) | 10.28 ms (1.00x) | 64.99 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 58.17 ms (1.07x) | 27.86 ms (2.71x) | 86.03 ms (1.32x) |
| `library3372_dist_on_path` | OK | 52.80 ms (0.973x) | 10.07 ms (0.979x) | 63.41 ms (0.976x) |
| `standard_sv` | OK | 168.1 ms (3.10x) | 40.95 ms (3.98x) | 209.0 ms (3.22x) |
| `euler_sparse_table` | OK | 135.2 ms (2.49x) | 65.71 ms (6.39x) | 199.0 ms (3.06x) |
| `library3372_heavy_light_decomposition` | OK | 37.87 ms (0.698x) | 126.1 ms (12.3x) | 168.0 ms (2.59x) |
| `binary_lifting` | OK | 53.23 ms (0.981x) | 72.00 ms (7.00x) | 122.8 ms (1.89x) |
| `naive` | SKIP | - | - | - |

## binary_small

頂点数 $N = 1000$、クエリ数 $Q = 2000$ の二分木で混合クエリを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 42.14 us (1.00x) | 22.73 us (1.00x) | 64.99 us (1.00x) |
| `library3372_lca_is_ancestor` | OK | 42.45 us (1.01x) | 23.63 us (1.04x) | 66.21 us (1.02x) |
| `library3372_dist_on_path` | OK | 42.65 us (1.01x) | 21.36 us (0.940x) | 64.02 us (0.985x) |
| `standard_sv` | OK | 73.03 us (1.73x) | 22.63 us (0.996x) | 95.77 us (1.47x) |
| `euler_sparse_table` | OK | 84.19 us (2.00x) | 17.07 us (0.751x) | 101.4 us (1.56x) |
| `library3372_heavy_light_decomposition` | OK | 29.84 us (0.708x) | 105.8 us (4.65x) | 135.6 us (2.09x) |
| `binary_lifting` | OK | 31.97 us (0.759x) | 24.77 us (1.09x) | 56.84 us (0.875x) |
| `naive` | OK | 9.08 us (0.216x) | 56.98 us (2.51x) | 66.11 us (1.02x) |

## binary_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ の二分木で混合クエリを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 53.15 ms (1.00x) | 11.15 ms (1.00x) | 63.38 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 53.69 ms (1.01x) | 10.04 ms (0.901x) | 63.33 ms (0.999x) |
| `library3372_dist_on_path` | OK | 54.57 ms (1.03x) | 9.394 ms (0.843x) | 64.74 ms (1.02x) |
| `standard_sv` | OK | 148.0 ms (2.79x) | 13.73 ms (1.23x) | 159.8 ms (2.52x) |
| `euler_sparse_table` | OK | 132.9 ms (2.50x) | 18.60 ms (1.67x) | 154.3 ms (2.43x) |
| `library3372_heavy_light_decomposition` | OK | 34.80 ms (0.655x) | 107.7 ms (9.66x) | 142.5 ms (2.25x) |
| `binary_lifting` | OK | 48.11 ms (0.905x) | 22.06 ms (1.98x) | 70.21 ms (1.11x) |
| `naive` | SKIP | - | - | - |

## binary_lca_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ の二分木で `lca(u, v)` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 52.63 ms (1.00x) | 15.40 ms (1.00x) | 68.04 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 51.33 ms (0.975x) | 17.22 ms (1.12x) | 68.81 ms (1.01x) |
| `library3372_dist_on_path` | OK | 51.72 ms (0.983x) | 16.49 ms (1.07x) | 69.15 ms (1.02x) |
| `standard_sv` | OK | 152.7 ms (2.90x) | 23.97 ms (1.56x) | 174.9 ms (2.57x) |
| `euler_sparse_table` | OK | 128.9 ms (2.45x) | 46.10 ms (2.99x) | 175.2 ms (2.57x) |
| `library3372_heavy_light_decomposition` | OK | 34.74 ms (0.660x) | 287.6 ms (18.7x) | 324.2 ms (4.77x) |
| `binary_lifting` | OK | 51.94 ms (0.987x) | 37.93 ms (2.46x) | 89.88 ms (1.32x) |
| `naive` | SKIP | - | - | - |

## line_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ のパスグラフで混合クエリを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 48.95 ms (1.00x) | 16.49 ms (1.00x) | 65.32 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 50.42 ms (1.03x) | 13.80 ms (0.837x) | 63.66 ms (0.975x) |
| `library3372_dist_on_path` | OK | 53.43 ms (1.09x) | 13.92 ms (0.844x) | 67.35 ms (1.03x) |
| `standard_sv` | OK | 247.2 ms (5.05x) | 12.38 ms (0.750x) | 260.0 ms (3.98x) |
| `euler_sparse_table` | OK | 146.5 ms (2.99x) | 17.34 ms (1.05x) | 164.9 ms (2.52x) |
| `library3372_heavy_light_decomposition` | OK | 37.59 ms (0.768x) | 6.648 ms (0.403x) | 43.76 ms (0.670x) |
| `binary_lifting` | OK | 95.30 ms (1.95x) | 193.7 ms (11.7x) | 289.0 ms (4.42x) |
| `naive` | SKIP | - | - | - |

## line_lca_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 2 \times 10^6$ のパスグラフで `lca(u, v)` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 50.62 ms (1.00x) | 25.26 ms (1.00x) | 75.17 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 51.45 ms (1.02x) | 27.16 ms (1.08x) | 77.16 ms (1.03x) |
| `library3372_dist_on_path` | OK | 53.12 ms (1.05x) | 26.10 ms (1.03x) | 79.22 ms (1.05x) |
| `standard_sv` | OK | 247.9 ms (4.90x) | 26.27 ms (1.04x) | 274.1 ms (3.65x) |
| `euler_sparse_table` | OK | 153.9 ms (3.04x) | 39.61 ms (1.57x) | 193.5 ms (2.57x) |
| `library3372_heavy_light_decomposition` | OK | 35.43 ms (0.700x) | 8.898 ms (0.352x) | 44.77 ms (0.596x) |
| `binary_lifting` | OK | 83.90 ms (1.66x) | 477.4 ms (18.9x) | 569.0 ms (7.57x) |
| `naive` | SKIP | - | - | - |

## caterpillar_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ の毛虫グラフのケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 46.41 ms (1.00x) | 18.10 ms (1.00x) | 64.51 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 44.90 ms (0.967x) | 17.36 ms (0.959x) | 62.19 ms (0.964x) |
| `library3372_dist_on_path` | OK | 46.60 ms (1.00x) | 15.47 ms (0.855x) | 62.67 ms (0.971x) |
| `standard_sv` | OK | 138.4 ms (2.98x) | 23.18 ms (1.28x) | 159.6 ms (2.47x) |
| `euler_sparse_table` | OK | 147.1 ms (3.17x) | 21.21 ms (1.17x) | 168.3 ms (2.61x) |
| `library3372_heavy_light_decomposition` | OK | 32.43 ms (0.699x) | 17.87 ms (0.987x) | 52.38 ms (0.812x) |
| `binary_lifting` | OK | 64.97 ms (1.40x) | 969.5 ms (53.6x) | 1041 ms (16.1x) |
| `naive` | SKIP | - | - | - |

## star_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ のスターグラフのケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 29.21 ms (1.00x) | 13.15 ms (1.00x) | 40.97 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 31.90 ms (1.09x) | 12.69 ms (0.965x) | 45.55 ms (1.11x) |
| `library3372_dist_on_path` | OK | 28.86 ms (0.988x) | 12.81 ms (0.974x) | 41.38 ms (1.01x) |
| `standard_sv` | OK | 69.48 ms (2.38x) | 18.18 ms (1.38x) | 86.08 ms (2.10x) |
| `euler_sparse_table` | OK | 93.25 ms (3.19x) | 18.84 ms (1.43x) | 113.6 ms (2.77x) |
| `library3372_heavy_light_decomposition` | OK | 22.50 ms (0.770x) | 13.39 ms (1.02x) | 36.04 ms (0.880x) |
| `binary_lifting` | OK | 19.53 ms (0.669x) | 6.697 ms (0.509x) | 25.81 ms (0.630x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
