# mod_inv

| 解答プログラム | 説明 |
| --- | --- |
| `library3372_static_modint` | コンパイル時定数の素数法でべき乗を用いる `StaticModInt::inv` の実装です。 |
| `library3372_dynamic_modint` | 拡張ユークリッドの互除法を用いる `DynamicModInt::inv` の実装です。 |
| `extgcd` | 一般的な拡張ユークリッドの互除法による逆元計算の実装です。 |

| 計測区間 | 説明 |
| --- | --- |
| `total` | 全体の実行時間です。 |

## latency_998244353

法 $M = 998244353$、配列長 $N = 1$、反復回数 $K = 2000000$ で直列依存のレイテンシを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 192.4 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 136.5 ms (0.710x) |
| `extgcd` | OK | 134.8 ms (0.700x) |

## latency_1000000007

法 $M = 1000000007$、配列長 $N = 1$、反復回数 $K = 2000000$ で直列依存のレイテンシを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 182.6 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 138.8 ms (0.760x) |
| `extgcd` | OK | 137.0 ms (0.750x) |

## latency_2147483647

法 $M = 2147483647$、配列長 $N = 1$、反復回数 $K = 2000000$ で直列依存のレイテンシを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 221.5 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 138.6 ms (0.626x) |
| `extgcd` | OK | 136.6 ms (0.617x) |

## worst_latency_998244353

法 $M = 998244353$、配列長 $N = 1$、反復回数 $K = 2000000$ で直列依存のレイテンシを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 183.0 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 229.5 ms (1.25x) |
| `extgcd` | OK | 228.7 ms (1.25x) |

## worst_latency_1000000007

法 $M = 1000000007$、配列長 $N = 1$、反復回数 $K = 2000000$ で直列依存のレイテンシを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 175.2 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 237.7 ms (1.36x) |
| `extgcd` | OK | 238.3 ms (1.36x) |

## worst_latency_2147483647

法 $M = 2147483647$、配列長 $N = 1$、反復回数 $K = 2000000$ で直列依存のレイテンシを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 221.9 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 249.1 ms (1.12x) |
| `extgcd` | OK | 252.5 ms (1.14x) |

## throughput_998244353

法 $M = 998244353$、配列長 $N = 100000$、反復回数 $K = 20$ でスループットを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 143.6 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 129.7 ms (0.903x) |
| `extgcd` | OK | 127.4 ms (0.887x) |

## throughput_1000000007

法 $M = 1000000007$、配列長 $N = 100000$、反復回数 $K = 20$ でスループットを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 136.0 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 131.5 ms (0.967x) |
| `extgcd` | OK | 130.5 ms (0.959x) |

## throughput_2147483647

法 $M = 2147483647$、配列長 $N = 100000$、反復回数 $K = 20$ でスループットを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 197.2 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 134.0 ms (0.679x) |
| `extgcd` | OK | 136.5 ms (0.692x) |

## worst_throughput_998244353

法 $M = 998244353$、配列長 $N = 100000$、反復回数 $K = 20$ でスループットを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 143.1 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 178.3 ms (1.25x) |
| `extgcd` | OK | 183.5 ms (1.28x) |

## worst_throughput_1000000007

法 $M = 1000000007$、配列長 $N = 100000$、反復回数 $K = 20$ でスループットを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 134.9 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 187.9 ms (1.39x) |
| `extgcd` | OK | 187.6 ms (1.39x) |

## worst_throughput_2147483647

法 $M = 2147483647$、配列長 $N = 100000$、反復回数 $K = 20$ でスループットを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 200.5 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 202.6 ms (1.01x) |
| `extgcd` | OK | 203.2 ms (1.01x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
