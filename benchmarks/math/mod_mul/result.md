# mod_mul

| 解答プログラム | 説明 |
| --- | --- |
| `montgomery32` | 32 bit Montgomery 乗算による実装です。 |
| `montgomery32_2m` | $[0, 2M)$ 表現を用いる 32 bit Montgomery 乗算による実装です。 |
| `barrett32` | 32 bit Barrett 簡約による実装です。 |
| `montgomery64` | 64 bit Montgomery 乗算による実装です。 |
| `montgomery64_2m` | $[0, 2M)$ 表現を用いる 64 bit Montgomery 乗算による実装です。 |
| `barrett64` | 64 bit Barrett 簡約による実装です。 |
| `division` | 通常の剰余演算子 `%` を用いる実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## single_32bit

クエリ数 $Q = 1$、反復回数 $K = 5 \times 10^7$、最大 32 bit の奇数法に対するケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | OK | 273.5 ms (1.00x) |
| `montgomery32_2m` | SKIP | - |
| `barrett32` | OK | 265.8 ms (0.972x) |
| `montgomery64` | OK | 302.0 ms (1.10x) |
| `montgomery64_2m` | OK | 294.5 ms (1.08x) |
| `barrett64` | OK | 380.9 ms (1.39x) |
| `division` | OK | 473.1 ms (1.73x) |

## many_30bit

クエリ数 $Q = 5 \times 10^5$、反復回数 $K = 30$、最大 30 bit の奇数法に対するケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | OK | 81.69 ms (1.00x) |
| `montgomery32_2m` | OK | 66.11 ms (0.809x) |
| `barrett32` | OK | 74.59 ms (0.913x) |
| `montgomery64` | OK | 95.73 ms (1.17x) |
| `montgomery64_2m` | OK | 96.88 ms (1.19x) |
| `barrett64` | OK | 117.7 ms (1.44x) |
| `division` | OK | 112.2 ms (1.37x) |

## many_32bit

クエリ数 $Q = 5 \times 10^5$、反復回数 $K = 30$、最大 32 bit の奇数法に対するケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | OK | 81.69 ms (1.00x) |
| `montgomery32_2m` | SKIP | - |
| `barrett32` | OK | 85.43 ms (1.05x) |
| `montgomery64` | OK | 99.55 ms (1.22x) |
| `montgomery64_2m` | OK | 95.68 ms (1.17x) |
| `barrett64` | OK | 120.9 ms (1.48x) |
| `division` | OK | 114.1 ms (1.40x) |

## init_heavy_32bit

クエリ数 $Q = 10^6$、反復回数 $K = 1$、最大 32 bit の奇数法で初期化比重が高いケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | OK | 14.58 ms (1.00x) |
| `montgomery32_2m` | SKIP | - |
| `barrett32` | OK | 11.28 ms (0.774x) |
| `montgomery64` | OK | 28.37 ms (1.95x) |
| `montgomery64_2m` | OK | 28.04 ms (1.92x) |
| `barrett64` | OK | 14.60 ms (1.00x) |
| `division` | OK | 12.15 ms (0.834x) |

## single_64bit

クエリ数 $Q = 1$、反復回数 $K = 5 \times 10^7$、最大 63 bit の奇数法に対するケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | SKIP | - |
| `montgomery32_2m` | SKIP | - |
| `barrett32` | SKIP | - |
| `montgomery64` | OK | 297.2 ms |
| `montgomery64_2m` | SKIP | - |
| `barrett64` | OK | 573.8 ms |
| `division` | OK | 521.2 ms |

## many_62bit

クエリ数 $Q = 3 \times 10^5$、反復回数 $K = 60$、最大 62 bit の奇数法に対するケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | SKIP | - |
| `montgomery32_2m` | SKIP | - |
| `barrett32` | SKIP | - |
| `montgomery64` | OK | 112.5 ms |
| `montgomery64_2m` | OK | 108.1 ms |
| `barrett64` | OK | 214.6 ms |
| `division` | OK | 177.2 ms |

## many_64bit

クエリ数 $Q = 3 \times 10^5$、反復回数 $K = 60$、最大 63 bit の奇数法に対するケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | SKIP | - |
| `montgomery32_2m` | SKIP | - |
| `barrett32` | SKIP | - |
| `montgomery64` | OK | 112.1 ms |
| `montgomery64_2m` | SKIP | - |
| `barrett64` | OK | 223.0 ms |
| `division` | OK | 176.3 ms |

## init_heavy_64bit

クエリ数 $Q = 10^6$、反復回数 $K = 1$、最大 63 bit の奇数法で初期化比重が高いケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | SKIP | - |
| `montgomery32_2m` | SKIP | - |
| `barrett32` | SKIP | - |
| `montgomery64` | OK | 27.54 ms |
| `montgomery64_2m` | SKIP | - |
| `barrett64` | OK | 25.56 ms |
| `division` | OK | 11.63 ms |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
