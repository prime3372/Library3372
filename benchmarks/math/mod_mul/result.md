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

クエリ数 $Q = 1$、反復回数 $K = 50000000$、最大 32 bit の奇数法に対するケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | OK | 268.1 ms (1.00x) |
| `montgomery32_2m` | SKIP | - |
| `barrett32` | OK | 256.0 ms (0.955x) |
| `montgomery64` | OK | 290.0 ms (1.08x) |
| `montgomery64_2m` | OK | 280.3 ms (1.05x) |
| `barrett64` | OK | 372.7 ms (1.39x) |
| `division` | OK | 463.2 ms (1.73x) |

## many_30bit

クエリ数 $Q = 500000$、反復回数 $K = 30$、最大 30 bit の奇数法に対するケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | OK | 82.62 ms (1.00x) |
| `montgomery32_2m` | OK | 63.37 ms (0.767x) |
| `barrett32` | OK | 68.48 ms (0.829x) |
| `montgomery64` | OK | 97.12 ms (1.18x) |
| `montgomery64_2m` | OK | 90.61 ms (1.10x) |
| `barrett64` | OK | 114.1 ms (1.38x) |
| `division` | OK | 108.3 ms (1.31x) |

## many_32bit

クエリ数 $Q = 500000$、反復回数 $K = 30$、最大 32 bit の奇数法に対するケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | OK | 78.84 ms (1.00x) |
| `montgomery32_2m` | SKIP | - |
| `barrett32` | OK | 77.93 ms (0.988x) |
| `montgomery64` | OK | 95.21 ms (1.21x) |
| `montgomery64_2m` | OK | 95.76 ms (1.21x) |
| `barrett64` | OK | 117.6 ms (1.49x) |
| `division` | OK | 108.5 ms (1.38x) |

## init_heavy_32bit

クエリ数 $Q = 1000000$、反復回数 $K = 1$、最大 32 bit の奇数法で初期化比重が高いケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | OK | 14.06 ms (1.00x) |
| `montgomery32_2m` | SKIP | - |
| `barrett32` | OK | 10.99 ms (0.782x) |
| `montgomery64` | OK | 27.02 ms (1.92x) |
| `montgomery64_2m` | OK | 26.52 ms (1.89x) |
| `barrett64` | OK | 14.53 ms (1.03x) |
| `division` | OK | 11.12 ms (0.791x) |

## single_64bit

クエリ数 $Q = 1$、反復回数 $K = 50000000$、最大 63 bit の奇数法に対するケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | SKIP | - |
| `montgomery32_2m` | SKIP | - |
| `barrett32` | SKIP | - |
| `montgomery64` | OK | 290.6 ms (1.00x) |
| `montgomery64_2m` | SKIP | - |
| `barrett64` | OK | 559.7 ms (1.93x) |
| `division` | OK | 518.6 ms (1.78x) |

## many_62bit

クエリ数 $Q = 300000$、反復回数 $K = 60$、最大 62 bit の奇数法に対するケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | SKIP | - |
| `montgomery32_2m` | SKIP | - |
| `barrett32` | SKIP | - |
| `montgomery64` | OK | 106.9 ms (1.00x) |
| `montgomery64_2m` | OK | 102.1 ms (0.955x) |
| `barrett64` | OK | 203.6 ms (1.90x) |
| `division` | OK | 165.0 ms (1.54x) |

## many_64bit

クエリ数 $Q = 300000$、反復回数 $K = 60$、最大 63 bit の奇数法に対するケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | SKIP | - |
| `montgomery32_2m` | SKIP | - |
| `barrett32` | SKIP | - |
| `montgomery64` | OK | 111.9 ms (1.00x) |
| `montgomery64_2m` | SKIP | - |
| `barrett64` | OK | 213.3 ms (1.91x) |
| `division` | OK | 170.1 ms (1.52x) |

## init_heavy_64bit

クエリ数 $Q = 1000000$、反復回数 $K = 1$、最大 63 bit の奇数法で初期化比重が高いケースです。

| solution | status | total |
| --- | --- | ---: |
| `montgomery32` | SKIP | - |
| `montgomery32_2m` | SKIP | - |
| `barrett32` | SKIP | - |
| `montgomery64` | OK | 27.61 ms (1.00x) |
| `montgomery64_2m` | SKIP | - |
| `barrett64` | OK | 25.24 ms (0.914x) |
| `division` | OK | 11.64 ms (0.422x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
