# heavy_light_decomposition

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::HeavyLightDecomposition` と `library3372::SegmentTree` による実装です。 |
| `standard_hld` | 一般的な HL 分解とセグメント木を組み合わせた実装です。 |
| `naive` | パス上の頂点や辺を毎回愚直に辿る実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `build` | HL 分解とセグメント木の構築時間です。 |
| `init` | グラフやデータ構造の初期化時間です。 |
| `queries` | 全クエリの処理時間です。 |
| `total` | 全体の実行時間です。 |

## random_small

頂点数 $N = 1000$、クエリ数 $Q = 2000$ のランダムな根付き木のケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 37.42 us (1.00x) | 40.78 us (1.00x) | 158.3 us (1.00x) | 237.0 us (1.00x) |
| `standard_hld` | OK | 92.45 us (2.47x) | 42.11 us (1.03x) | 173.0 us (1.09x) | 309.6 us (1.31x) |
| `naive` | OK | 63.90 us (1.71x) | - | 167.6 us (1.06x) | 232.0 us (0.979x) |

## random_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ のランダムな根付き木のケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 37.27 ms (1.00x) | 29.40 ms (1.00x) | 272.0 ms (1.00x) | 340.5 ms (1.00x) |
| `standard_hld` | OK | 144.5 ms (3.88x) | 29.88 ms (1.02x) | 260.5 ms (0.958x) | 434.2 ms (1.28x) |
| `naive` | SKIP | - | - | - | - |

## binary_small

頂点数 $N = 1000$、クエリ数 $Q = 2000$ の二分木のケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 32.91 us (1.00x) | 42.47 us (1.00x) | 229.6 us (1.00x) | 308.9 us (1.00x) |
| `standard_hld` | OK | 74.35 us (2.26x) | 42.44 us (0.999x) | 255.4 us (1.11x) | 371.7 us (1.20x) |
| `naive` | OK | 63.25 us (1.92x) | - | 280.3 us (1.22x) | 343.4 us (1.11x) |

## binary_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ の二分木のケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 34.45 ms (1.00x) | 31.74 ms (1.00x) | 467.6 ms (1.00x) | 533.0 ms (1.00x) |
| `standard_hld` | OK | 135.0 ms (3.92x) | 29.90 ms (0.942x) | 414.1 ms (0.886x) | 578.8 ms (1.09x) |
| `naive` | SKIP | - | - | - | - |

## line_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ の端点を根とするパスグラフのケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 36.46 ms (1.00x) | 31.25 ms (1.00x) | 232.7 ms (1.00x) | 305.4 ms (1.00x) |
| `standard_hld` | OK | 253.3 ms (6.95x) | 29.91 ms (0.957x) | 207.2 ms (0.890x) | 487.8 ms (1.60x) |
| `naive` | SKIP | - | - | - | - |

## line_mid_root_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ の中央を根とするパスグラフのケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 34.81 ms (1.00x) | 31.87 ms (1.00x) | 239.4 ms (1.00x) | 306.3 ms (1.00x) |
| `standard_hld` | OK | 176.0 ms (5.06x) | 29.55 ms (0.927x) | 217.7 ms (0.909x) | 425.3 ms (1.39x) |
| `naive` | SKIP | - | - | - | - |

## caterpillar_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ の毛虫グラフのケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 30.38 ms (1.00x) | 30.45 ms (1.00x) | 231.5 ms (1.00x) | 295.1 ms (1.00x) |
| `standard_hld` | OK | 134.4 ms (4.42x) | 31.15 ms (1.02x) | 232.7 ms (1.01x) | 397.6 ms (1.35x) |
| `naive` | SKIP | - | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
