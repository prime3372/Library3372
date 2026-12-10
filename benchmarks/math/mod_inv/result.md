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

法 $M = 998244353$、配列長 $N = 1$、反復回数 $K = 2000000$ で直列依存のレイテンシを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 317.1 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 330.6 ms (1.04x) |
| `library3372_static_modint_pow` | OK | 468.2 ms (1.48x) |

## latency_1000000007

法 $M = 1000000007$、配列長 $N = 1$、反復回数 $K = 2000000$ で直列依存のレイテンシを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 277.5 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 283.6 ms (1.02x) |
| `library3372_static_modint_pow` | OK | 376.4 ms (1.36x) |

## latency_2147483647

法 $M = 2147483647$、配列長 $N = 1$、反復回数 $K = 2000000$ で直列依存のレイテンシを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 246.4 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 317.7 ms (1.29x) |
| `library3372_static_modint_pow` | OK | 439.8 ms (1.78x) |

## worst_latency_998244353

法 $M = 998244353$、配列長 $N = 1$、反復回数 $K = 2000000$ で直列依存のレイテンシを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 511.6 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 468.1 ms (0.915x) |
| `library3372_static_modint_pow` | OK | 349.5 ms (0.683x) |

## worst_latency_1000000007

法 $M = 1000000007$、配列長 $N = 1$、反復回数 $K = 2000000$ で直列依存のレイテンシを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 475.6 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 523.1 ms (1.10x) |
| `library3372_static_modint_pow` | OK | 367.8 ms (0.773x) |

## worst_latency_2147483647

法 $M = 2147483647$、配列長 $N = 1$、反復回数 $K = 2000000$ で直列依存のレイテンシを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 674.6 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 647.1 ms (0.959x) |
| `library3372_static_modint_pow` | OK | 572.0 ms (0.848x) |

## throughput_998244353

法 $M = 998244353$、配列長 $N = 100000$、反復回数 $K = 20$ でスループットを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 316.9 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 319.8 ms (1.01x) |
| `library3372_static_modint_pow` | OK | 343.8 ms (1.08x) |

## throughput_1000000007

法 $M = 1000000007$、配列長 $N = 100000$、反復回数 $K = 20$ でスループットを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 274.1 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 240.6 ms (0.878x) |
| `library3372_static_modint_pow` | OK | 254.0 ms (0.927x) |

## throughput_2147483647

法 $M = 2147483647$、配列長 $N = 100000$、反復回数 $K = 20$ でスループットを計測するランダムな入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 242.6 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 264.2 ms (1.09x) |
| `library3372_static_modint_pow` | OK | 389.3 ms (1.60x) |

## worst_throughput_998244353

法 $M = 998244353$、配列長 $N = 100000$、反復回数 $K = 20$ でスループットを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 347.8 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 355.8 ms (1.02x) |
| `library3372_static_modint_pow` | OK | 253.4 ms (0.729x) |

## worst_throughput_1000000007

法 $M = 1000000007$、配列長 $N = 100000$、反復回数 $K = 20$ でスループットを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 466.4 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 441.2 ms (0.946x) |
| `library3372_static_modint_pow` | OK | 305.6 ms (0.655x) |

## worst_throughput_2147483647

法 $M = 2147483647$、配列長 $N = 100000$、反復回数 $K = 20$ でスループットを計測する拡張ユークリッドの互除法でステップ数が最大になりやすい入力のケースです。

| solution | status | total |
| --- | --- | ---: |
| `library3372_static_modint` | OK | 475.8 ms (1.00x) |
| `library3372_dynamic_modint` | OK | 487.4 ms (1.02x) |
| `library3372_static_modint_pow` | OK | 482.9 ms (1.02x) |

## 計測環境

- CPU: Intel(R) Core(TM) Ultra 7 255H
- OS: Ubuntu 26.04 LTS
