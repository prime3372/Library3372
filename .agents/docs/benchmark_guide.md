# ベンチマーク作成の手引き

## ディレクトリ構成

- `benchmarks/<category>/<task>/`
  - `problem.md`: 問題定義
  - `task.json`: タスク設定
  - `generators/`: 入力生成プログラムの `.cpp` ファイル
  - `solutions/`: 解答プログラムの `.cpp` ファイル

## 問題定義

- 最初にタイトルとして `# <task>` を書いてください。
- 以下のセクションに分けて問題を作成してください。
  - `## 問題文`
  - `## 制約`
  - `## 入力`
  - `## 出力`
- `## 入力` セクションには入力形式を plaintext コードブロックとして記載してください。以下はその例です。
  ```plaintext
  N
  A_0 A_1 ... A_{N-1}
  ```
  - 入力の規模次第で解答プログラムがスキップを選択する場合があります。不要な入力処理を避けるため、規模を表す変数は最初に出力するようにしてください。
- `## 出力` セクションには計算結果をハッシュする手順を書いてください。
  - 最終的なハッシュ値は 1 つの 64 bit 符号なし整数でなければいけません。
  - ハッシュには `library3372/internal/hash/hash_combine.hpp` を使うことを推奨します。
  - 問題の性質上一意なハッシュ値を定義できない場合は、常に `0` を出力するものとします。
- 入出力サンプルを用意する必要はありません。
- 原則としてインデックスは 0-indexed とし、区間は半開区間を使います。ただし、必要に応じて 1-indexed や閉区間を使ってもかまいません。

## 入力生成プログラムの実装

- 生成した入力を標準出力に書き出してください。
- 数列の長さ $N$ やクエリ数 $Q$ などの規模を表すパラメータはコマンドライン引数から受け取る仕様にしてください。
  - コマンドライン引数の受け取りは main 関数の最初に書いてください。
- 入出力高速化として以下を実行してください。
  ```cpp
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  ```
- 乱数生成器は `std::mt19937_64` を使ってください。
  - シード値は固定の乱数値とコマンドライン引数をハッシュした値を設定してください。
  - ハッシュには `library3372/internal/hash/hash_combine.hpp` を使ってください。

### 実装例

```cpp
#include <cstdlib>
#include <iostream>
#include <random>

#include "library3372/internal/hash/hash_combine.hpp"

int main(int, char* argv[]) {
  int n = std::atoi(argv[1]);
  int m = std::atoi(argv[2]);

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = 0x3a7f8c2e19b04d51ULL;
  seed = library3372::internal::hash_combine(seed, (unsigned long long)n);
  seed = library3372::internal::hash_combine(seed, (unsigned long long)m);
  std::mt19937_64 rng(seed);

  // 生成した入力を標準出力に書き込む

  return 0;
}
```

## タスク設定

### 設定例

```json
{
  "runs": 5,
  "timeout_sec": 10.0,
  "cases": [
    {
      "name": "random_small",
      "generator": "random.cpp",
      "args": ["1000"]
    },
    {
      "name": "random_large",
      "generator": "random.cpp",
      "args": ["500000"]
    },
    {
      "name": "worst_small",
      "generator": "worst.cpp",
      "args": ["1000"]
    },
    {
      "name": "worst_large",
      "generator": "worst.cpp",
      "args": ["500000"]
    }
  ]
}
```

### 全体で設定する項目

- `runs` には 1 つの組み合わせに対する反復実行回数を指定します。省略時の値は `5` です。
- `timeout_sec` には 1 回の実行における秒単位の制限時間を指定します。省略時の値は `10.0` です。
- `cases` には生成する入力データの定義を配列で並べます。

### ケースごとに設定する項目

- `name` には出力結果へ含めるケース名を指定します。省略時は入力生成プログラム名と引数から自動決定します。
- `generator` には `generators/` からの相対パスで `.cpp` ファイルを指定します。
- `args` には入力生成プログラムを起動する際に渡すコマンドライン引数の配列を指定します。省略時は空の配列になります。

## 解答プログラムの実装

- `library3372/internal/chrono/timer.hpp` を使って実行時間を計測してください。複数の計測区間を作ることも可能です。
- 計測した実行時間は以下の形式で出力してください。
  ```plaintext
  time <section> <sec>
  ```
  - 1 つ以上の区間を出力し、区間名が重複しないようにしてください。区間名はスペースを含んではいけません。
  - 出力する時間の単位は秒とし、非負の実数で表現してください。
- 計算結果のハッシュ値を `problem.md` に従って計算し、以下の形式で出力してください。
  ```plaintext
  hash <value>
  ```
  - 値が `0` の場合を除き、先頭に `0` を付けないでください。
- 実装上の制約により入力データを処理できない場合は、計測を行わずに処理をスキップできます。その場合は以下のように出力してください。
  ```plaintext
  skip <reason>
  ```
  - `reason` は省略可能です。
  - `reason` はスペースを含んでいてもかまいません。
  - `hash` 行や `time` 行は出力せず、終了コード `0` で終了してください。
- 標準出力には上記の行以外を出さないでください。空行は無視されます。
- デバッグ用のログを出したい場合は標準エラー出力を使ってください。
- 入力生成プログラムと同様に入出力高速化を施してください。
- `#pragma GCC target` により CPU 拡張命令を無効化する場合は、`#undef` で対応するマクロも明示的に未定義にしてください。
  - GCC 13 では `#pragma GCC target("no-avx2")` のみでは `__AVX2__` マクロが未定義にならないため、AVX2 経路のコードが選択されてコンパイルエラーになります。

### 実装例

```cpp
#include <iostream>
#include <vector>

#include "library3372/internal/chrono/timer.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;
  std::vector<long long> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }

  // 入力仕様の上限を超える場合は計測対象から外す
  if (n > 100000) {
    std::cout << "skip N > 100000\n";
    return 0;
  }

  library3372::internal::Timer timer;

  // 構築処理の実装

  double build_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;

  // クエリ処理の実装とハッシュ値の計算

  double query_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time query " << query_sec << "\n";
  return 0;
}
```

## ベンチマーク作成時の注意点

- 実装の先読みを可能としたときの最悪ケースを入れてください。
- 実装の先読みが不可能なとき現実的に作れる最悪ケースも入れてください。
- 実用上よく現れる特殊ケースがある場合は入れてください。
- 特殊なジェネレータによりバグを撃墜できる場合は入れてください。
- 最悪ケースにおける実行時間が小さくなりすぎないようにパラメータを調整してください。
- Library3372 が特別な高速化を行っている場合、高速化を取り除いた普通の実装を入れて Library3372 の改善を確認してください。
- 想定解以外の Library3372 解法が可能な場合は入れてください。
  - 例えば fenwick_tree ベンチマークを SegmentTree で解くなどです。
- 特性の異なるケースを同じ計測値に押し潰さないようにしてください。
- 解答プログラムどうしが公平に比較されるようにしてください。比較対象の解法を不当に遅くしないようにしてください。
- 必要に応じて外部ジャッジ（特に Library Checker）の問題を参考にしてください。

## 計測の実行

- 計測には `scripts/run_benchmarks.py` を使います。

```sh
python3 scripts/run_benchmarks.py
```

- 引数を省略すると `benchmarks/` 以下の全タスクを検索して実行します。特定のタスクディレクトリやカテゴリディレクトリを引数に渡すと対象を絞り込めます。

### オプション

- `--runs` は `task.json` に書かれた反復回数を上書きします。
- `--timeout` は `task.json` に書かれた制限時間を上書きします。
- `-c` または `--case` にケース名や glob パターンを指定すると一致するケースだけを実行します。複数回指定すると、いずれかに一致するケースが対象になります。
- `--exclude-case` にケース名や glob パターンを指定すると一致するケースを除外します。複数回指定すると、いずれかに一致するケースが除外されます。
- `-s` または `--solution` に解答プログラム名や glob パターンを指定すると一致する実装だけを実行します。`solutions/` からの拡張子なし相対パス、拡張子付き相対パス、およびファイル名に対して一致判定を行います。複数回指定すると、いずれかに一致する実装が対象になります。
- `--exclude-solution` に解答プログラム名や glob パターンを指定すると一致する実装を除外します。一致判定の対象は `--solution` と同じです。複数回指定すると、いずれかに一致する実装が除外されます。
- `--compile-only` を指定すると、`task.json` の検証および入力生成プログラムと解答プログラムのコンパイルのみを行い、実行や計測はスキップします。この場合は JSON ではなくコンパイル結果の概要とエラー内容を出力します。
- 全体を通して実行対象が 0 件だった場合はエラーとなり、終了コード `1` を返します。

### 実行と集計の仕組み

- コンパイルには次のコマンドが使われます。
  ```sh
  g++ <file> -std=c++20 -march=native -O2 -Wall -Wextra -I <repository>
  ```
- 実行時の負荷干渉を避けるため、各プログラムは並列ではなく一つずつ順番に実行されます。
- 深い再帰処理に対応するため、入力生成プログラムおよび解答プログラムのスタックサイズ制限はハードリミットまで引き上げられます。
- 各組み合わせを規定回数実行し、区間ごとに実行時間の中央値を算出します。
- 同一入力に対して正常終了したすべての解答プログラムでハッシュ値が一致するか検証します。不一致や実行時エラーが発生した場合は異常終了として終了コード `1` を返します。

### 結果の報告形式

- 実行結果は整形された JSON として標準出力へ出力されます。

```json
{
  "ok": true,
  "tasks": [
    {
      "task": "benchmarks/category/task_name",
      "runs": 5,
      "timeout_sec": 10.0,
      "cases": [
        {
          "name": "random_large",
          "generator": "random.cpp",
          "args": ["100000", "1000000"],
          "hash": "123456789",
          "solutions": {
            "fast": {
              "status": "OK",
              "hash": "123456789",
              "medians_sec": {
                "build": 0.001234,
                "query": 0.012345,
                "total": 0.013579
              }
            },
            "naive": {
              "status": "SKIP",
              "reason": "N > 1000"
            }
          }
        }
      ]
    }
  ]
}
```

- ルートの `ok` には全タスクが正常に完了したかを示す真偽値が入ります。
  - 全タスクで実行前処理のエラーがなく、全ケースでハッシュ値が一致し、かつ全解答の `status` が `OK` または `SKIP` であれば `true` になります。そうでなければ `false` になります。
- `tasks` 配列には各タスクの結果を表すオブジェクトが格納されます。
  - タスク設定に不備がある場合、入力生成プログラム・解答プログラムのコンパイルに失敗した場合、または入力生成プログラムが異常終了した場合、そのタスクオブジェクトは `task` と `error` のみを持ち、ルートの `ok` は `false` になります。`error` にはエラーの内容を表す文字列が入ります。
  - フィルタ指定により実行可能なケースまたは解答プログラムが 0 件になったタスクは `tasks` 配列から除外されます。
- `cases` 配列にはケース別の結果が格納されます。
  - `hash` には解答プログラム間のハッシュ文字列が入ります。不一致または該当する解答がない場合は `null` になります。
  - `solutions` は、`solutions/` からの相対パスから拡張子を除いた名前をキーとし、各解答プログラムの結果オブジェクトを値とする連想配列です。
  - フィルタ指定により実行可能な解答プログラムが 0 件になったケースは `cases` 配列から除外されます。
- 解答プログラム別の結果オブジェクトは次の構成です。
  - `status` には以下のいずれかが入ります。
    - `OK`: 正常終了
    - `SKIP`: スキップ
    - `TLE`: 実行時間制限超過
    - `RE`: 異常終了
    - `INVALID`: 出力形式違反
    - `HASH_ERROR`: ハッシュ値の不一致
  - `status` が `OK` の場合は、その解答が出力した `hash` と区間ごとの秒単位中央値を格納した `medians_sec` が含まれます。
  - `medians_sec` に `total` が含まれていない場合は、各反復における全区間時間の和から求めた中央値が `total` として追加されます。
  - `status` が `SKIP` の場合、理由が指定されていれば `reason` に格納されます。
  - `status` が `OK` / `SKIP` 以外の場合は `error` にエラーの詳細が格納されます。

## CI による確認

- PR 作成時および追加プッシュ時は、GitHub Actions の CI により `benchmarks/` 以下の全ベンチマークに対するコンパイルチェックが自動実行されます。
