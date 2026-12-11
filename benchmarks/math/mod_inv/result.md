# mod_inv

| 解答プログラム | 説明 |
| --- | --- |
| `library3372_static_modint` | 拡張ユークリッドの互除法を用いる `StaticModint::inv` の実装です。 |
| `library3372_dynamic_modint` | 拡張ユークリッドの互除法を用いる `DynamicModint::inv` の実装です。 |
| `library3372_static_modint_pow` | コンパイル時定数の素数法で `StaticModint::pow(m - 2)` を用いる実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## latency_998244353

法 $M = 998244353$、配列長 $N = 1$、反復回数 $K = 2 \times 10^6$ で直列依存のレイテンシを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 137.5 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 139.4 ms (1.01x) |
| `library3372_static_modint_pow` | OK | 192.9 ms (1.40x) |

## latency_1000000007

法 $M = 1000000007$、配列長 $N = 1$、反復回数 $K = 2 \times 10^6$ で直列依存のレイテンシを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 137.8 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 135.5 ms (0.983x) |
| `library3372_static_modint_pow` | OK | 186.8 ms (1.36x) |

## latency_2147483647

法 $M = 2147483647$、配列長 $N = 1$、反復回数 $K = 2 \times 10^6$ で直列依存のレイテンシを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 141.6 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 141.6 ms (1.000x) |
| `library3372_static_modint_pow` | OK | 234.1 ms (1.65x) |

## worst_latency_998244353

法 $M = 998244353$、配列長 $N = 1$、反復回数 $K = 2 \times 10^6$ で直列依存のレイテンシを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 233.1 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 240.6 ms (1.03x) |
| `library3372_static_modint_pow` | OK | 192.6 ms (0.826x) |

## worst_latency_1000000007

法 $M = 1000000007$、配列長 $N = 1$、反復回数 $K = 2 \times 10^6$ で直列依存のレイテンシを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 245.0 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 242.6 ms (0.990x) |
| `library3372_static_modint_pow` | OK | 183.5 ms (0.749x) |

## worst_latency_2147483647

法 $M = 2147483647$、配列長 $N = 1$、反復回数 $K = 2 \times 10^6$ で直列依存のレイテンシを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 260.4 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 261.6 ms (1.00x) |
| `library3372_static_modint_pow` | OK | 227.4 ms (0.873x) |

## throughput_998244353

法 $M = 998244353$、配列長 $N = 10^5$、反復回数 $K = 20$ でスループットを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 130.9 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 138.2 ms (1.06x) |
| `library3372_static_modint_pow` | OK | 150.6 ms (1.15x) |

## throughput_1000000007

法 $M = 1000000007$、配列長 $N = 10^5$、反復回数 $K = 20$ でスループットを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 129.8 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 135.2 ms (1.04x) |
| `library3372_static_modint_pow` | OK | 142.3 ms (1.10x) |

## throughput_2147483647

法 $M = 2147483647$、配列長 $N = 10^5$、反復回数 $K = 20$ でスループットを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 136.4 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 139.2 ms (1.02x) |
| `library3372_static_modint_pow` | OK | 200.8 ms (1.47x) |

## worst_throughput_998244353

法 $M = 998244353$、配列長 $N = 10^5$、反復回数 $K = 20$ でスループットを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 184.0 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 191.5 ms (1.04x) |
| `library3372_static_modint_pow` | OK | 148.1 ms (0.805x) |

## worst_throughput_1000000007

法 $M = 1000000007$、配列長 $N = 10^5$、反復回数 $K = 20$ でスループットを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 198.2 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 194.8 ms (0.983x) |
| `library3372_static_modint_pow` | OK | 137.8 ms (0.695x) |

## worst_throughput_2147483647

法 $M = 2147483647$、配列長 $N = 10^5$、反復回数 $K = 20$ でスループットを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 208.2 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 210.8 ms (1.01x) |
| `library3372_static_modint_pow` | OK | 206.5 ms (0.992x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
