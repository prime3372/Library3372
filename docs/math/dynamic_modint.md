# Dynamic Modint

剰余環 $\mathbb{Z}/m\mathbb{Z}$ の元を表すクラスです。環演算や比較を $O(1)$ で、指数 $n$ のべき乗を $O(\log n)$ で、値 $v$ の逆元の計算を $O(\log v)$ で行えます。法 $m$ は実行時に設定可能です。

## テンプレート引数

```cpp
template <int id>
class DynamicModint;
```

法を識別するための整数 `id` を指定します。同じ `id` を指定した `DynamicModint` 型同士は同じ法を共有します。

## set_mod

```cpp
static void DynamicModint::set_mod(int m);
```

法を $m$ に設定します。

### 制約

- $m \geq 1$
- 法が未設定である

### 計算量

- $O(1)$

## mod

```cpp
static int DynamicModint::mod();
```

法 $m$ を返します。

### 制約

- 法が設定済みである

### 計算量

- $O(1)$

## raw

```cpp
template <typename T>
static DynamicModint DynamicModint::raw(T v);
```

剰余を取らずに値 $v$ で初期化した `DynamicModint` を返します。

### 制約

- 法が設定済みである
- `T` は整数型
- $0 \leq v < m$

### 計算量

- $O(1)$

## コンストラクタ

```cpp
DynamicModint::DynamicModint();  // (1)

template <typename T>
DynamicModint::DynamicModint(T v);  // (2)
```

- (1): 値 $0$ で初期化します。
- (2): 整数 $v$ を法 $m$ で割った余りで初期化します。

### 制約

- 法が設定済みである
- (2): `T` は整数型

### 計算量

- $O(1)$

## val

```cpp
int DynamicModint::val() const;
```

保持している値を $0$ 以上 $m$ 未満の整数として返します。

### 計算量

- $O(1)$

## pow

```cpp
DynamicModint DynamicModint::pow(long long n) const;
```

自身の $n$ 乗を返します。

### 制約

- $n \geq 0$

### 計算量

- $O(\log n)$

## inv

```cpp
DynamicModint DynamicModint::inv() const;
```

法 $m$ における乗法逆元を返します。

### 制約

- $\gcd(\mathrm{val}, m) = 1$

### 計算量

- $O(\log \mathrm{val})$

## operator++

```cpp
DynamicModint& DynamicModint::operator++();    // (1)
DynamicModint DynamicModint::operator++(int);  // (2)
```

値に $1$ を加算します。

- (1): 前置インクリメントです。インクリメント後のオブジェクトの参照が返ります。
- (2): 後置インクリメントです。インクリメント前のオブジェクトのコピーが返ります。

### 計算量

- $O(1)$

## operator--

```cpp
DynamicModint& DynamicModint::operator--();    // (1)
DynamicModint DynamicModint::operator--(int);  // (2)
```

値から $1$ を減算します。

- (1): 前置デクリメントです。デクリメント後のオブジェクトの参照が返ります。
- (2): 後置デクリメントです。デクリメント前のオブジェクトのコピーが返ります。

### 計算量

- $O(1)$

## operator+=

```cpp
DynamicModint& DynamicModint::operator+=(DynamicModint rhs);
```

`rhs` を加算します。

### 計算量

- $O(1)$

## operator-=

```cpp
DynamicModint& DynamicModint::operator-=(DynamicModint rhs);
```

`rhs` を減算します。

### 計算量

- $O(1)$

## operator\*=

```cpp
DynamicModint& DynamicModint::operator*=(DynamicModint rhs);
```

`rhs` を乗算します。

### 計算量

- $O(1)$

## operator/=

```cpp
DynamicModint& DynamicModint::operator/=(DynamicModint rhs);
```

`rhs` で除算します。

### 制約

- `rhs.val()` を $v$ として $\gcd(v, m) = 1$

### 計算量

- `rhs.val()` を $v$ として $O(\log v)$

## operator+

```cpp
DynamicModint DynamicModint::operator+() const;  // (1)

DynamicModint operator+(DynamicModint lhs, DynamicModint rhs);  // (2)
```

- (1): 自身の値をそのまま返します。
- (2): `lhs` と `rhs` の和を返します。

### 計算量

- $O(1)$

## operator-

```cpp
DynamicModint DynamicModint::operator-() const;  // (1)

DynamicModint operator-(DynamicModint lhs, DynamicModint rhs);  // (2)
```

- (1): 加法逆元を返します。
- (2): `lhs` と `rhs` の差を返します。

### 計算量

- $O(1)$

## operator\*

```cpp
DynamicModint operator*(DynamicModint lhs, DynamicModint rhs);
```

`lhs` と `rhs` の積を返します。

### 計算量

- $O(1)$

## operator/

```cpp
DynamicModint operator/(DynamicModint lhs, DynamicModint rhs);
```

`lhs` を `rhs` で割った商を返します。

### 制約

- `rhs.val()` を $v$ として $\gcd(v, m) = 1$

### 計算量

- `rhs.val()` を $v$ として $O(\log v)$

## operator==

```cpp
bool operator==(DynamicModint lhs, DynamicModint rhs);
```

`lhs` と `rhs` が法 $m$ の下で合同であれば `true` を、そうでなければ `false` を返します。

### 計算量

- $O(1)$

## operator!=

```cpp
bool operator!=(DynamicModint lhs, DynamicModint rhs);
```

`lhs` と `rhs` が法 $m$ の下で合同でなければ `true` を、そうでなければ `false` を返します。

### 計算量

- $O(1)$

## operator<<

```cpp
std::ostream& operator<<(std::ostream& os, DynamicModint x);
```

`x.val()` を出力ストリーム `os` へ書き込みます。

### 計算量

- $O(1)$

## operator>>

```cpp
std::istream& operator>>(std::istream& is, DynamicModint& x);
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

#include "library3372/math/dynamic_modint.hpp"

int main() {
  using Mint = library3372::DynamicModint<0>;
  Mint::set_mod(1000000007);

  Mint a = 10;
  Mint b = Mint::raw(3);

  std::cout << a + b << "\n";      // 13
  std::cout << a - 20 << "\n";     // 999999997
  std::cout << 2 * a / b << "\n";  // 666666678
  std::cout << a.pow(5) << "\n";   // 100000

  std::istringstream iss("-1");
  Mint c;
  iss >> c;
  std::cout << c << "\n";  // 1000000006
  return 0;
}
```

## ベンチマーク

- `DynamicModint::raw` は剰余計算を省略するため、コンストラクタより高速です。L1 キャッシュに収まる小規模配列では約 3.2 倍、中・大規模を経てメモリ帯域が律速となる超大規模配列では約 1.6 倍の差になります。
- `DynamicModint::inv` と `StaticModint::inv` は同程度の速度で動作します。

## 関連項目

- [Static Modint](https://github.com/prime3372/Library3372/blob/main/docs/math/static_modint.md)
