# heavy_light_decomposition

| 解答プログラム | 説明 |
| --- | --- |
| `library3372` | `library3372::HeavyLightDecomposition` と `library3372::SegmentTree` による実装です。 |
| `standard_hld` | 一般的な HL 分解とセグメント木を組み合わせた実装です。 |
| `naive` | パス上の頂点や辺を毎回愚直に辿る実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `build` | HL 分解の構築時間です。 |
| `init` | セグメント木の構築時間です。 |
| `queries` | 全クエリの処理時間です。 |
| `total` | 全体の実行時間です。 |

## random_small

頂点数 $N = 1000$、クエリ数 $Q = 2000$ のランダムな根付き木のケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 33.60 us (1.00x) | 36.44 us (1.00x) | 143.4 us (1.00x) | 214.4 us (1.00x) |
| `standard_hld` | OK | 82.07 us (2.44x) | 36.10 us (0.991x) | 157.5 us (1.10x) | 277.3 us (1.29x) |
| `naive` | OK | 56.66 us (1.69x) | - | 153.4 us (1.07x) | 210.9 us (0.984x) |

## random_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ のランダムな根付き木のケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 36.48 ms (1.00x) | 30.03 ms (1.00x) | 283.9 ms (1.00x) | 350.0 ms (1.00x) |
| `standard_hld` | OK | 155.2 ms (4.25x) | 30.13 ms (1.00x) | 272.2 ms (0.959x) | 461.6 ms (1.32x) |
| `naive` | SKIP | - | - | - | - |

## binary_small

頂点数 $N = 1000$、クエリ数 $Q = 2000$ の二分木のケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 28.01 us (1.00x) | 36.34 us (1.00x) | 196.2 us (1.00x) | 261.3 us (1.00x) |
| `standard_hld` | OK | 62.16 us (2.22x) | 36.34 us (1.00x) | 218.5 us (1.11x) | 318.0 us (1.22x) |
| `naive` | OK | 53.53 us (1.91x) | - | 240.6 us (1.23x) | 296.7 us (1.14x) |

## binary_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ の二分木のケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 32.67 ms (1.00x) | 33.94 ms (1.00x) | 453.3 ms (1.00x) | 519.9 ms (1.00x) |
| `standard_hld` | OK | 136.8 ms (4.19x) | 31.28 ms (0.921x) | 409.8 ms (0.904x) | 594.1 ms (1.14x) |
| `naive` | SKIP | - | - | - | - |

## line_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ の端点を根とするパスグラフのケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 32.24 ms (1.00x) | 30.07 ms (1.00x) | 234.6 ms (1.00x) | 300.3 ms (1.00x) |
| `standard_hld` | OK | 251.1 ms (7.79x) | 31.62 ms (1.05x) | 194.0 ms (0.827x) | 476.7 ms (1.59x) |
| `naive` | SKIP | - | - | - | - |

## line_mid_root_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ の中央を根とするパスグラフのケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 35.42 ms (1.00x) | 30.09 ms (1.00x) | 246.1 ms (1.00x) | 312.2 ms (1.00x) |
| `standard_hld` | OK | 167.9 ms (4.74x) | 28.58 ms (0.950x) | 213.3 ms (0.867x) | 417.6 ms (1.34x) |
| `naive` | SKIP | - | - | - | - |

## caterpillar_large

頂点数 $N = 5 \times 10^5$、クエリ数 $Q = 5 \times 10^5$ の毛虫グラフのケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 32.02 ms (1.00x) | 30.55 ms (1.00x) | 238.9 ms (1.00x) | 301.4 ms (1.00x) |
| `standard_hld` | OK | 131.3 ms (4.10x) | 31.36 ms (1.03x) | 230.1 ms (0.963x) | 403.3 ms (1.34x) |
| `naive` | SKIP | - | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
