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
| `library3372` | OK | 56.09 us (1.00x) | 25.60 us (1.00x) | 81.85 us (1.00x) |
| `library3372_lca_is_ancestor` | OK | 56.44 us (1.01x) | 27.53 us (1.08x) | 83.77 us (1.02x) |
| `library3372_dist_on_path` | OK | 56.17 us (1.00x) | 22.65 us (0.885x) | 79.21 us (0.968x) |
| `standard_sv` | OK | 109.0 us (1.94x) | 27.40 us (1.07x) | 136.4 us (1.67x) |
| `euler_sparse_table` | OK | 110.7 us (1.97x) | 19.71 us (0.770x) | 130.5 us (1.59x) |
| `library3372_heavy_light_decomposition` | OK | 42.44 us (0.757x) | 87.90 us (3.43x) | 130.1 us (1.59x) |
| `binary_lifting` | OK | 42.16 us (0.752x) | 45.53 us (1.78x) | 87.21 us (1.07x) |
| `naive` | OK | 17.66 us (0.315x) | 93.05 us (3.64x) | 111.1 us (1.36x) |

## random_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ のランダムな根付き木で全クエリを混ぜたケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 61.43 ms (1.00x) | 13.49 ms (1.00x) | 75.15 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 58.75 ms (0.956x) | 12.27 ms (0.910x) | 70.86 ms (0.943x) |
| `library3372_dist_on_path` | OK | 58.72 ms (0.956x) | 11.43 ms (0.847x) | 71.35 ms (0.949x) |
| `standard_sv` | OK | 188.6 ms (3.07x) | 16.52 ms (1.22x) | 210.7 ms (2.80x) |
| `euler_sparse_table` | OK | 153.0 ms (2.49x) | 23.30 ms (1.73x) | 173.9 ms (2.31x) |
| `library3372_heavy_light_decomposition` | OK | 43.07 ms (0.701x) | 56.71 ms (4.20x) | 99.75 ms (1.33x) |
| `binary_lifting` | OK | 56.94 ms (0.927x) | 42.62 ms (3.16x) | 95.32 ms (1.27x) |
| `naive` | SKIP | - | - | - |

## lca_only_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ のランダムな木で `lca(u, v)` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 61.20 ms (1.00x) | 17.38 ms (1.00x) | 78.94 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 62.63 ms (1.02x) | 16.79 ms (0.965x) | 79.79 ms (1.01x) |
| `library3372_dist_on_path` | OK | 59.48 ms (0.972x) | 18.46 ms (1.06x) | 79.51 ms (1.01x) |
| `standard_sv` | OK | 174.7 ms (2.85x) | 22.20 ms (1.28x) | 197.3 ms (2.50x) |
| `euler_sparse_table` | OK | 144.8 ms (2.37x) | 45.19 ms (2.60x) | 192.8 ms (2.44x) |
| `library3372_heavy_light_decomposition` | OK | 39.79 ms (0.650x) | 149.4 ms (8.59x) | 189.4 ms (2.40x) |
| `binary_lifting` | OK | 55.85 ms (0.913x) | 98.26 ms (5.65x) | 154.6 ms (1.96x) |
| `naive` | SKIP | - | - | - |

## lca_rooted_only_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ のランダムな木で任意根 `lca(u, v, r)` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 57.66 ms (1.00x) | 43.48 ms (1.00x) | 99.79 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 56.70 ms (0.983x) | 41.24 ms (0.948x) | 97.84 ms (0.981x) |
| `library3372_dist_on_path` | OK | 59.96 ms (1.04x) | 39.12 ms (0.900x) | 99.17 ms (0.994x) |
| `standard_sv` | OK | 162.8 ms (2.82x) | 48.57 ms (1.12x) | 211.4 ms (2.12x) |
| `euler_sparse_table` | OK | 137.1 ms (2.38x) | 109.4 ms (2.52x) | 246.5 ms (2.47x) |
| `library3372_heavy_light_decomposition` | OK | 38.98 ms (0.676x) | 316.6 ms (7.28x) | 355.6 ms (3.56x) |
| `binary_lifting` | OK | 48.82 ms (0.847x) | 205.9 ms (4.73x) | 254.7 ms (2.55x) |
| `naive` | SKIP | - | - | - |

## on_path_only_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ のランダムな木で `on_path` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 62.85 ms (1.00x) | 60.32 ms (1.00x) | 123.3 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 61.81 ms (0.983x) | 59.72 ms (0.990x) | 123.4 ms (1.00x) |
| `library3372_dist_on_path` | OK | 69.02 ms (1.10x) | 52.79 ms (0.875x) | 121.3 ms (0.983x) |
| `standard_sv` | OK | 189.4 ms (3.01x) | 59.79 ms (0.991x) | 248.2 ms (2.01x) |
| `euler_sparse_table` | OK | 155.8 ms (2.48x) | 100.2 ms (1.66x) | 256.1 ms (2.08x) |
| `library3372_heavy_light_decomposition` | OK | 44.76 ms (0.712x) | 221.5 ms (3.67x) | 266.3 ms (2.16x) |
| `binary_lifting` | OK | 60.65 ms (0.965x) | 250.7 ms (4.16x) | 311.3 ms (2.52x) |
| `naive` | SKIP | - | - | - |

## is_ancestor_only_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ のランダムな木で `is_ancestor` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 62.89 ms (1.00x) | 10.43 ms (1.00x) | 74.41 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 65.27 ms (1.04x) | 31.28 ms (3.00x) | 96.55 ms (1.30x) |
| `library3372_dist_on_path` | OK | 62.45 ms (0.993x) | 11.78 ms (1.13x) | 78.24 ms (1.05x) |
| `standard_sv` | OK | 194.5 ms (3.09x) | 66.70 ms (6.40x) | 262.0 ms (3.52x) |
| `euler_sparse_table` | OK | 176.2 ms (2.80x) | 93.34 ms (8.95x) | 271.3 ms (3.65x) |
| `library3372_heavy_light_decomposition` | OK | 41.96 ms (0.667x) | 142.6 ms (13.7x) | 186.8 ms (2.51x) |
| `binary_lifting` | OK | 73.97 ms (1.18x) | 103.5 ms (9.93x) | 177.5 ms (2.39x) |
| `naive` | SKIP | - | - | - |

## binary_small

頂点数 $N = 1000$、クエリ数 $Q = 2000$ の二分木で混合クエリを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 50.06 us (1.00x) | 24.66 us (1.00x) | 74.64 us (1.00x) |
| `library3372_lca_is_ancestor` | OK | 50.77 us (1.01x) | 25.96 us (1.05x) | 77.37 us (1.04x) |
| `library3372_dist_on_path` | OK | 50.39 us (1.01x) | 23.33 us (0.946x) | 74.05 us (0.992x) |
| `standard_sv` | OK | 84.24 us (1.68x) | 24.65 us (0.999x) | 109.1 us (1.46x) |
| `euler_sparse_table` | OK | 100.2 us (2.00x) | 18.66 us (0.757x) | 119.7 us (1.60x) |
| `library3372_heavy_light_decomposition` | OK | 35.69 us (0.713x) | 117.9 us (4.78x) | 154.8 us (2.07x) |
| `binary_lifting` | OK | 37.44 us (0.748x) | 27.16 us (1.10x) | 64.33 us (0.862x) |
| `naive` | OK | 10.57 us (0.211x) | 62.92 us (2.55x) | 73.65 us (0.987x) |

## binary_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ の二分木で混合クエリを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 54.65 ms (1.00x) | 11.14 ms (1.00x) | 65.80 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 54.96 ms (1.01x) | 10.95 ms (0.983x) | 65.91 ms (1.00x) |
| `library3372_dist_on_path` | OK | 56.06 ms (1.03x) | 10.78 ms (0.967x) | 66.84 ms (1.02x) |
| `standard_sv` | OK | 172.4 ms (3.16x) | 12.92 ms (1.16x) | 185.4 ms (2.82x) |
| `euler_sparse_table` | OK | 188.2 ms (3.44x) | 20.86 ms (1.87x) | 208.2 ms (3.16x) |
| `library3372_heavy_light_decomposition` | OK | 39.37 ms (0.720x) | 125.3 ms (11.2x) | 163.8 ms (2.49x) |
| `binary_lifting` | OK | 74.76 ms (1.37x) | 33.07 ms (2.97x) | 107.8 ms (1.64x) |
| `naive` | SKIP | - | - | - |

## binary_lca_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ の二分木で `lca(u, v)` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 56.46 ms (1.00x) | 15.51 ms (1.00x) | 71.97 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 57.44 ms (1.02x) | 15.66 ms (1.01x) | 73.28 ms (1.02x) |
| `library3372_dist_on_path` | OK | 53.75 ms (0.952x) | 15.96 ms (1.03x) | 69.71 ms (0.969x) |
| `standard_sv` | OK | 149.9 ms (2.66x) | 20.74 ms (1.34x) | 170.7 ms (2.37x) |
| `euler_sparse_table` | OK | 147.6 ms (2.61x) | 43.87 ms (2.83x) | 191.5 ms (2.66x) |
| `library3372_heavy_light_decomposition` | OK | 36.13 ms (0.640x) | 301.4 ms (19.4x) | 342.0 ms (4.75x) |
| `binary_lifting` | OK | 56.48 ms (1.00x) | 44.93 ms (2.90x) | 98.69 ms (1.37x) |
| `naive` | SKIP | - | - | - |

## line_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ のパスグラフで混合クエリを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 50.69 ms (1.00x) | 12.99 ms (1.00x) | 64.32 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 51.55 ms (1.02x) | 13.95 ms (1.07x) | 65.13 ms (1.01x) |
| `library3372_dist_on_path` | OK | 51.28 ms (1.01x) | 16.52 ms (1.27x) | 65.56 ms (1.02x) |
| `standard_sv` | OK | 250.4 ms (4.94x) | 12.70 ms (0.978x) | 263.1 ms (4.09x) |
| `euler_sparse_table` | OK | 157.6 ms (3.11x) | 18.25 ms (1.41x) | 175.8 ms (2.73x) |
| `library3372_heavy_light_decomposition` | OK | 33.95 ms (0.670x) | 6.310 ms (0.486x) | 40.28 ms (0.626x) |
| `binary_lifting` | OK | 92.96 ms (1.83x) | 220.5 ms (17.0x) | 314.0 ms (4.88x) |
| `naive` | SKIP | - | - | - |

## line_lca_large

頂点数 $N = 500000$、クエリ数 $Q = 2000000$ のパスグラフで `lca(u, v)` のみを行うケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 53.64 ms (1.00x) | 28.73 ms (1.00x) | 82.86 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 51.62 ms (0.962x) | 24.10 ms (0.839x) | 75.26 ms (0.908x) |
| `library3372_dist_on_path` | OK | 50.86 ms (0.948x) | 24.83 ms (0.864x) | 74.93 ms (0.904x) |
| `standard_sv` | OK | 254.0 ms (4.73x) | 26.25 ms (0.914x) | 280.2 ms (3.38x) |
| `euler_sparse_table` | OK | 185.9 ms (3.47x) | 41.98 ms (1.46x) | 227.9 ms (2.75x) |
| `library3372_heavy_light_decomposition` | OK | 34.88 ms (0.650x) | 8.544 ms (0.297x) | 43.19 ms (0.521x) |
| `binary_lifting` | OK | 89.88 ms (1.68x) | 523.7 ms (18.2x) | 613.6 ms (7.40x) |
| `naive` | SKIP | - | - | - |

## caterpillar_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ の毛虫グラフのケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 44.78 ms (1.00x) | 16.90 ms (1.00x) | 61.68 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 41.81 ms (0.934x) | 15.93 ms (0.943x) | 59.28 ms (0.961x) |
| `library3372_dist_on_path` | OK | 44.91 ms (1.00x) | 15.98 ms (0.945x) | 59.81 ms (0.970x) |
| `standard_sv` | OK | 138.7 ms (3.10x) | 24.96 ms (1.48x) | 163.6 ms (2.65x) |
| `euler_sparse_table` | OK | 150.0 ms (3.35x) | 21.90 ms (1.30x) | 178.1 ms (2.89x) |
| `library3372_heavy_light_decomposition` | OK | 37.67 ms (0.841x) | 20.32 ms (1.20x) | 57.73 ms (0.936x) |
| `binary_lifting` | OK | 66.17 ms (1.48x) | 1018 ms (60.2x) | 1087 ms (17.6x) |
| `naive` | SKIP | - | - | - |

## star_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ のスターグラフのケースです。

| solution | status | build | queries | total |
| --- | --- | ---: | ---: | ---: |
| `library3372` | OK | 28.29 ms (1.00x) | 12.04 ms (1.00x) | 40.41 ms (1.00x) |
| `library3372_lca_is_ancestor` | OK | 28.54 ms (1.01x) | 12.07 ms (1.00x) | 40.73 ms (1.01x) |
| `library3372_dist_on_path` | OK | 28.34 ms (1.00x) | 13.10 ms (1.09x) | 41.13 ms (1.02x) |
| `standard_sv` | OK | 68.55 ms (2.42x) | 17.97 ms (1.49x) | 86.17 ms (2.13x) |
| `euler_sparse_table` | OK | 91.37 ms (3.23x) | 21.24 ms (1.76x) | 113.1 ms (2.80x) |
| `library3372_heavy_light_decomposition` | OK | 21.54 ms (0.762x) | 12.89 ms (1.07x) | 34.43 ms (0.852x) |
| `binary_lifting` | OK | 18.43 ms (0.652x) | 6.518 ms (0.542x) | 24.81 ms (0.614x) |
| `naive` | SKIP | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
