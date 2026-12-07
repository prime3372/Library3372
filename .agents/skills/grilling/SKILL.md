---
name: grilling
description: ユーザーの計画、決定、あるいはアイデアについて、徹底的に問い詰めます。ユーザーが自身の思考を厳しく検証したい場合や、「問い詰めてほしい（grill）」といった合図となるフレーズを使った際に使用します。
---

共通認識に達するまで、ユーザーを徹底的に問い詰めてください。このプロセスを「**設計ツリー**」として構成します。つまり、一つの決定がなされると、そこから派生するさらなる決定へと枝分かれしていく構造です。

ツリーの探索は「**ラウンド**」単位で行います。「**フロンティア**」とは、前提条件がすでに確定している決定群を指します。つまり、まだ聞いていない情報を推測することなく、現時点で質問できる項目すべてがこれにあたります。1ラウンドにつき、フロンティアに含まれるすべての質問を提示してください。各質問には番号を振り、推奨される回答を添えます。その後、ユーザーからの回答を待ってから、次のラウンドへ進みます。

ラウンドの形式は以下の通りです：

```
❓ **Q1** - **<質問のタイトル>**: <質問の本文（複数段落になっても可。選択肢を含んでもよい）>

➡️ <推奨される回答>

---

❓ **Q2** - **<質問のタイトル>**: <質問の本文（複数段落になっても可。選択肢を含んでもよい）>

➡️ <推奨される回答>
```

各質問は、「はい」と答えることで、推奨される回答に同意したことになるように構成してください。

ユーザーが回答するたびに、設計ツリーは更新されます。決定が確定するとフロンティアが外側へと広がり、それまで保留されていた（前提条件が未確定だった）質問が新たに提示可能になります。フロンティアを再計算し、次のラウンドの質問を提示してください。ある質問の回答が、同じラウンド内でまだ未回答の別の質問に依存している場合は、その質問は「次のラウンド」以降に回します。

「事実」を調査するのはあなたの役割であり、ユーザーの役割ではありません。フロンティア上の質問において外部環境（ファイルシステムやツールなど）の事実が必要な場合は、サブエージェントを派遣して調査させてください。自分で調べられることをユーザーに尋ねてはいけません。調査中であっても、プロセス全体を止める必要はありません。調査中の項目は「前提条件が未確定」の状態とみなされるため、その調査結果に依存する質問だけを待機させ、それ以外のフロンティア上の質問はすぐに提示してください。一方、「決定」を下すのはユーザーの役割です。各決定事項をユーザーに提示し、回答を待ってください。

フロンティアが空になったらセッション終了です。設計ツリーのすべての枝が検討され、暗黙の前提が何一つ残されていない状態となります。ユーザーが共通認識に至ったことを確認するまでは、それに基づいて行動しないでください。

### 注意事項

- 質問の番号はラウンドを越えて連番に振り、すべてのラウンドを通して一意になるようにしてください。
- 各質問では、あり得る選択肢を複数提示し、それらのメリット・デメリットを具体例とともに説明してください。
- すべてのラウンドが終わったら、それまでの決定事項をまとめて提示し、その内容で実装を進めてよいか最終確認をとってください。この質問に対してはメリット・デメリットを示す必要はありません。

<!--
MIT License

Copyright (c) 2026 Matt Pocock

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
-->
