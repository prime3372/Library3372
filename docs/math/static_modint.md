# Static Modint

剰余環 $\mathbb{Z}/m\mathbb{Z}$ の元を表すクラスです。環演算や比較を $O(1)$ で、指数 $n$ のべき乗を $O(\log n)$ で、値 $v$ の逆元の計算を $O(\log v)$ で行えます。法 $m$ はコンパイル時定数でなければいけません。

## テンプレート引数

```cpp
template <int m>
class StaticModint;
```

法 $m$ を指定します。

### 制約

- $m \geq 1$

## mod

```cpp
static constexpr int StaticModint::mod();
```

法 $m$ を返します。

### 計算量

- $O(1)$

## raw

```cpp
template <typename T>
static constexpr StaticModint StaticModint::raw(T v);
```

剰余を取らずに値 $v$ で初期化した `StaticModint` を返します。

### 制約

- `T` は整数型
- $0 \leq v < m$

### 計算量

- $O(1)$

## コンストラクタ

```cpp
constexpr StaticModint::StaticModint();  // (1)

template <typename T>
constexpr StaticModint::StaticModint(T v);  // (2)
```

- (1): 値 $0$ で初期化します。
- (2): 整数 $v$ を $m$ で割った余りで初期化します。

### 制約

- (2): `T` は整数型

### 計算量

- $O(1)$

## val

```cpp
constexpr int StaticModint::val() const;
```

保持している値を $0$ 以上 $m$ 未満の整数として返します。

### 計算量

- $O(1)$

## pow

```cpp
constexpr StaticModint StaticModint::pow(long long n) const;
```

自身の $n$ 乗を返します。

### 制約

- $n \geq 0$

### 計算量

- $O(\log n)$

## inv

```cpp
constexpr StaticModint StaticModint::inv() const;
```

$m$ を法とする乗法逆元を返します。

### 制約

- $\gcd(\mathrm{val}, m) = 1$

### 計算量

- $O(\log \mathrm{val})$

## operator++

```cpp
constexpr StaticModint& StaticModint::operator++();    // (1)
constexpr StaticModint StaticModint::operator++(int);  // (2)
```

値に $1$ を加算します。

- (1): 前置インクリメントです。インクリメント後のオブジェクトの参照が返ります。
- (2): 後置インクリメントです。インクリメント前のオブジェクトのコピーが返ります。

### 計算量

- $O(1)$

## operator--

```cpp
constexpr StaticModint& StaticModint::operator--();    // (1)
constexpr StaticModint StaticModint::operator--(int);  // (2)
```

値から $1$ を減算します。

- (1): 前置デクリメントです。デクリメント後のオブジェクトの参照が返ります。
- (2): 後置デクリメントです。デクリメント前のオブジェクトのコピーが返ります。

### 計算量

- $O(1)$

## operator+=

```cpp
constexpr StaticModint& StaticModint::operator+=(StaticModint rhs);
```

`rhs` を加算します。

### 計算量

- $O(1)$

## operator-=

```cpp
constexpr StaticModint& StaticModint::operator-=(StaticModint rhs);
```

`rhs` を減算します。

### 計算量

- $O(1)$

## operator\*=

```cpp
constexpr StaticModint& StaticModint::operator*=(StaticModint rhs);
```

`rhs` を乗算します。

### 計算量

- $O(1)$

## operator/=

```cpp
constexpr StaticModint& StaticModint::operator/=(StaticModint rhs);
```

`rhs` で除算します。

### 制約

- `rhs.val()` を $v$ として $\gcd(v, m) = 1$

### 計算量

- `rhs.val()` を $v$ として $O(\log v)$

## operator+

```cpp
constexpr StaticModint StaticModint::operator+() const;  // (1)

constexpr StaticModint operator+(StaticModint lhs, StaticModint rhs);  // (2)
```

- (1): 自身の値をそのまま返します。
- (2): `lhs` と `rhs` の和を返します。

### 計算量

- $O(1)$

## operator-

```cpp
constexpr StaticModint StaticModint::operator-() const;  // (1)

constexpr StaticModint operator-(StaticModint lhs, StaticModint rhs);  // (2)
```

- (1): 加法逆元を返します。
- (2): `lhs` と `rhs` の差を返します。

### 計算量

- $O(1)$

## operator\*

```cpp
constexpr StaticModint operator*(StaticModint lhs, StaticModint rhs);
```

`lhs` と `rhs` の積を返します。

### 計算量

- $O(1)$

## operator/

```cpp
constexpr StaticModint operator/(StaticModint lhs, StaticModint rhs);
```

`lhs` を `rhs` で割った商を返します。

### 制約

- `rhs.val()` を $v$ として $\gcd(v, m) = 1$

### 計算量

- `rhs.val()` を $v$ として $O(\log v)$

## operator==

```cpp
constexpr bool operator==(StaticModint lhs, StaticModint rhs);
```

`lhs` と `rhs` が法 $m$ の下で合同であれば `true` を、そうでなければ `false` を返します。

### 計算量

- $O(1)$

## operator!=

```cpp
constexpr bool operator!=(StaticModint lhs, StaticModint rhs);
```

`lhs` と `rhs` が法 $m$ の下で合同でなければ `true` を、そうでなければ `false` を返します。

### 計算量

- $O(1)$

## operator<<

```cpp
std::ostream& operator<<(std::ostream& os, StaticModint x);
```

`x.val()` を出力ストリーム `os` へ書き込みます。

### 計算量

- $O(1)$

## operator>>

```cpp
std::istream& operator>>(std::istream& is, StaticModint& x);
```

入力ストリーム `is` から空白区切りで整数を 1 つ読み込み、法 $m$ で割った余りを `x` に代入します。EOF を読み取った場合は `x` を更新せずに `is` をそのまま返します。

### 制約

- 読み込む文字列は EOF または 10 進法表記の整数
  - 整数は先頭に `+` または `-` を付けてもよく、先頭に `0` が並んでいてもよい
- 整数を読み取った場合、その値を $i$ として $-2^{64} < i < 2^{64}$

### 計算量

- 読み飛ばす先頭空白と読み込む文字列の合計文字数を $L$ として $O(L)$

## 使用例

```cpp
#include <iostream>
#include <sstream>

#include "library3372/math/static_modint.hpp"

int main() {
  using Mint = library3372::StaticModint<998244353>;

  Mint a = 10;
  Mint b = Mint::raw(3);

  std::cout << a + b << "\n";      // 13
  std::cout << a - 20 << "\n";     // 998244343
  std::cout << 2 * a / b << "\n";  // 665496242
  std::cout << a.pow(5) << "\n";     // 100000

  std::istringstream iss("-1");
  Mint c;
  iss >> c;
  std::cout << c << "\n";  // 998244352
  return 0;
}
```

## ベンチマーク

- `StaticModint::raw` は剰余計算を省略するため、コンストラクタより小規模・中規模配列で約 2.0 倍、メモリ帯域律速の超大規模配列で約 1.04 倍高速です。
- `StaticModint::inv` と `DynamicModint::inv` は同程度の速度で動作します。また、法が素数のときに `StaticModint::pow(m - 2)` で逆元を求める方法と比べると、ランダム入力の直列依存では `inv` が約 1.36 ～ 1.78 倍高速ですが、最悪ケースでは `pow(m - 2)` の方が最大で約 1.5 倍高速になります。

## 関連項目

- [Dynamic Modint](https://github.com/prime3372/Library3372/blob/main/docs/math/dynamic_modint.md)
