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
| `library3372` | OK | 35.32 us (1.00x) | 37.42 us (1.00x) | 153.5 us (1.00x) | 227.1 us (1.00x) |
| `standard_hld` | OK | 87.32 us (2.47x) | 37.26 us (0.996x) | 167.9 us (1.09x) | 294.1 us (1.29x) |
| `naive` | OK | 59.95 us (1.70x) | - | 163.8 us (1.07x) | 224.8 us (0.990x) |

## random_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ のランダムな根付き木のケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 38.73 ms (1.00x) | 29.93 ms (1.00x) | 278.0 ms (1.00x) | 347.6 ms (1.00x) |
| `standard_hld` | OK | 154.3 ms (3.98x) | 32.35 ms (1.08x) | 264.6 ms (0.952x) | 448.7 ms (1.29x) |
| `naive` | SKIP | - | - | - | - |

## binary_small

頂点数 $N = 1000$、クエリ数 $Q = 2000$ の二分木のケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 28.96 us (1.00x) | 36.63 us (1.00x) | 206.8 us (1.00x) | 273.9 us (1.00x) |
| `standard_hld` | OK | 65.07 us (2.25x) | 36.64 us (1.00x) | 233.0 us (1.13x) | 336.6 us (1.23x) |
| `naive` | OK | 56.23 us (1.94x) | - | 254.5 us (1.23x) | 313.4 us (1.14x) |

## binary_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ の二分木のケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 34.19 ms (1.00x) | 30.27 ms (1.00x) | 429.8 ms (1.00x) | 496.6 ms (1.00x) |
| `standard_hld` | OK | 128.1 ms (3.75x) | 30.83 ms (1.02x) | 374.3 ms (0.871x) | 533.0 ms (1.07x) |
| `naive` | SKIP | - | - | - | - |

## line_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ の端点を根とするパスグラフのケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 32.92 ms (1.00x) | 30.10 ms (1.00x) | 225.4 ms (1.00x) | 289.7 ms (1.00x) |
| `standard_hld` | OK | 254.4 ms (7.73x) | 32.01 ms (1.06x) | 195.8 ms (0.869x) | 482.4 ms (1.66x) |
| `naive` | SKIP | - | - | - | - |

## line_mid_root_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ の中央を根とするパスグラフのケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 31.36 ms (1.00x) | 30.13 ms (1.00x) | 236.9 ms (1.00x) | 299.5 ms (1.00x) |
| `standard_hld` | OK | 165.4 ms (5.27x) | 29.68 ms (0.985x) | 211.5 ms (0.893x) | 406.3 ms (1.36x) |
| `naive` | SKIP | - | - | - | - |

## caterpillar_large

頂点数 $N = 500000$、クエリ数 $Q = 500000$ の毛虫グラフのケースです。

| solution | status | build | init | queries | total |
| --- | --- | ---: | ---: | ---: | ---: |
| `library3372` | OK | 33.27 ms (1.00x) | 30.90 ms (1.00x) | 241.9 ms (1.00x) | 306.3 ms (1.00x) |
| `standard_hld` | OK | 133.7 ms (4.02x) | 31.26 ms (1.01x) | 213.1 ms (0.881x) | 383.2 ms (1.25x) |
| `naive` | SKIP | - | - | - | - |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
