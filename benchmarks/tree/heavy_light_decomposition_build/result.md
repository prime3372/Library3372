# heavy_light_decomposition_build

| 解答プログラム | 説明 |
| --- | --- |
| `library3372_heavy_light_decomposition_build` | `build()` を 1 回だけ呼び出して全連結成分を一括で構築する実装です。 |
| `library3372_heavy_light_decomposition_build_root` | 連結成分ごとに `build(root)` を個別に呼び出して構築する実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | HL 分解の構築時間です。 |

## many_small_trees

総頂点数 $N = 5 \times 10^5$、辺数 $M = 450061$、連結成分数 $C = 49939$、クエリ数 $Q = 10$、1 連結成分あたりの最大サイズ $10$ の森で構築時間を計測するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_heavy_light_decomposition_build` | OK | 21.24 ms (1.00x) |
| `library3372_heavy_light_decomposition_build_root` | OK | 40.64 ms (1.91x) |

## medium_forest

総頂点数 $N = 5 \times 10^5$、辺数 $M = 498992$、連結成分数 $C = 1008$、クエリ数 $Q = 10$、1 連結成分あたりの最大サイズ $500$ の森で構築時間を計測するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_heavy_light_decomposition_build` | OK | 22.85 ms (1.00x) |
| `library3372_heavy_light_decomposition_build_root` | OK | 34.48 ms (1.51x) |

## few_large_trees

総頂点数 $N = 5 \times 10^5$、辺数 $M = 499994$、連結成分数 $C = 6$、クエリ数 $Q = 10$、1 連結成分あたりの最大サイズ $10^5$ の森で構築時間を計測するケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_heavy_light_decomposition_build` | OK | 23.13 ms (1.00x) |
| `library3372_heavy_light_decomposition_build_root` | OK | 39.51 ms (1.71x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
