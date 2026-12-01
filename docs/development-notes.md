# 開発ノート

この資料は、現在のソースコードが「何をしているか」だけでなく、「なぜこの形で記述しているか」を説明するためのものです。Win32、Direct2D、C++ の用語や仕組みで初心者がつまずきやすい部分を、実装の流れに沿って整理します。

## 1. アプリケーションの起動

### `wWinMain` は起動処理だけを担当する

`src/main.cpp` の `wWinMain` は、`App` を生成し、初期化し、メッセージループを開始します。

```text
wWinMain
  ├─ App app(hInstance)
  ├─ app.Initialize(nShowCmd)
  └─ app.RunMessageLoop()
```

Windows アプリは、コンソールアプリのように `main` から処理を最後まで順番に実行するのではありません。ウィンドウを表示した後は、クリックや再描画要求を Windows がメッセージとして通知します。そのため、起動処理とウィンドウ状態を `App` にまとめています。

`wWinMain` の `w` は Unicode 版のエントリーポイントを表します。パターン名など日本語を扱うため、`wstring` と Unicode 版 Win32 API を使用しています。

## 2. Win32 ウィンドウとメッセージ

### `WndProc` と `GWLP_USERDATA`

`App::WndProc` は、Windows がメッセージを渡して呼び出すコールバックです。Win32 が要求する関数形式の都合で `static` 関数になっています。

static 関数からは `App` のメンバーへ直接アクセスできません。そこで `CreateWindowW` の最後の引数で `this` を渡し、`WM_CREATE` で `GWLP_USERDATA` に保存します。以後のメッセージでは `GetWindowLongPtr` から `App*` を取り出して、`OnRender` や `OnToggleRun` などのメンバー関数へ処理を渡します。

```text
CreateWindowW(..., this)
		↓ WM_CREATE
GWLP_USERDATA に App* を保存
		↓ 次のメッセージ
WndProc から App のメンバー関数を呼び出す
```

`HWND` はウィンドウそのものではなく、Windows が管理するウィンドウを識別するハンドルです。ボタンや ListView もそれぞれ `HWND` を持つため、`App` が必要なハンドルをメンバーとして保持しています。

### `WndProc` がメッセージを振り分ける理由

`WndProc` の `switch` は、Win32 の通知をアプリケーションの処理へ変換する場所です。

| メッセージ | このアプリでの役割 |
|---|---|
| `WM_TIMER` | `LifeGame::Update` で世代を更新する |
| `WM_PAINT` | `D2DRenderer` で盤面を描画する |
| `WM_SIZE` | Direct2D の描画領域を更新する |
| `WM_COMMAND` | ボタンやチェックボックスを処理する |
| `WM_NOTIFY` | ListView や UpDown の通知を処理する |
| `WM_LBUTTONDOWN` / `WM_RBUTTONDOWN` | クリックでセルを編集する |
| `WM_MOUSEMOVE` | ドラッグでセルを編集する |
| `WM_DESTROY` | タイマーを解除して終了する |

この境界を `App` に集めることで、`LifeGame` は Win32 のメッセージを知らず、`D2DRenderer` はゲームの操作を知らずに済みます。

### コントロール ID と `HMENU`

子ウィンドウを `CreateWindow` で作成すると、第 9 引数の `HMENU` はメニューではなくコントロール ID として使われます。`ControlId` 名前空間に ID をまとめるのは、ID の重複を避け、`WM_COMMAND` で判定しやすくするためです。

また、コントロール ID は `CreateWindow` の第 9 引数（`HMENU`）に渡すため、64bit（8バイト）に揃えて `__int64` を採用。

`WM_COMMAND` では `LOWORD(wParam)` が ID、`HIWORD(wParam)` が通知コードです。ListView や UpDown のように詳細な情報を持つコントロールは、`WM_NOTIFY` と `NMHDR` を使用します。通知の種類を確認してから、対応する通知構造体へ変換する必要があります。

## 3. 開始・停止とタイマー

`App::OnToggleRun` は、ゲームの実行状態と UI の状態を同時に変更します。開始時に `SetTimer`、停止時に `KillTimer` を呼び出すのは、一定間隔の更新とユーザー操作の可否を一致させるためです。

このタイマーはゲーム専用のスレッドを作りません。指定間隔になると Windows が `WM_TIMER` をメッセージキューへ追加し、通常のメッセージループから `LifeGame::Update` が呼び出されます。ゲーム更新と UI 操作が同じスレッドで処理されるため、盤面を同時に変更する競合を避けやすくなります。

実行中に世代交代間隔、境界条件、パターン一覧を無効にするのは、更新途中の盤面や設定値を変更しないためです。停止中だけセル編集とパターン配置を許可しています。

## 4. `LifeGame` の盤面と世代更新

### 固定サイズの盤面に `std::array` を使う理由

`LifeGame::grid` は `std::array<std::array<Cell, GRID_SIZE>, GRID_SIZE>` です。盤面が常に 70×70 と決まっているため、動的な `vector` ではなく、サイズが型に含まれる `std::array` を使っています。

固定サイズにすると、盤面の所有者と要素数が明確になり、追加のメモリ確保も発生しません。`GRID_SIZE` を変更すると、シミュレーション側の盤面サイズも変わります。

`Cell` を `bool` だけでなく構造体にしているのは、将来、セルにタイムスタンプなどの情報を追加できるようにするためです。現在は `isAlive` だけを持ちます。

### 次世代を一時配列に計算する理由

`LifeGame::Update` は、現在の `grid` を読み取り、ローカルの `next` 配列へ次の状態を書き込みます。最後に `next` を `grid` へ反映します。

ライフゲームでは、すべてのセルが同じ世代の盤面を基準に次の状態を決めます。計算しながら `grid` を直接変更すると、先に計算したセルだけ次世代になり、後のセルが現在世代と次世代の混ざった値を読むことになります。一時配列は、この世代の境界を守るために必要です。

### 近傍セルとトーラス境界

`GetNextGeneration` は上下左右と斜めの 8 近傍を数え、誕生・生存・死滅のルールを適用します。

`isWrap` が false のときは盤面外を数えません。true のときは座標を `% GRID_SIZE` で折り返します。これは左端と右端、上端と下端がつながったトーラス構造を表します。

座標計算で使う `size_t` は符号なし整数です。`x - 1` が負になる場合も大きな正数へ変換されるため、符号付きの座標計算と配列の添字を混同しないことが重要です。

## 5. Direct2D の描画

### 描画処理を `D2DRenderer` に分ける理由

`LifeGame` はセルの状態だけを管理し、画面へどう描くかを知りません。`D2DRenderer` が盤面を読み取り、セルの枠線と生存セルを描画します。

この分離により、ゲームルールの変更で描画コードを変更せず、色やセルサイズの変更でシミュレーションコードを変更せずに済みます。

### Factory、RenderTarget、Brush

`D2DRenderer::Initialize` は Direct2D の Factory を作成し、`CreateDeviceResources` は HWND 用の RenderTarget と Brush を作成します。

- Factory: Direct2D オブジェクトを作る入口
- RenderTarget: ウィンドウへ描く対象
- Brush: 枠線や塗りつぶしの色を表すリソース

これらを `ComPtr` で保持するのは、COM オブジェクトの参照カウントを自動管理するためです。`Release` を手動で呼ばず、所有者が破棄されたときに自動解放させます。

### `BeginDraw`、`EndDraw`、デバイスロスト

Direct2D は `BeginDraw` から `EndDraw` までを 1 回の描画単位として扱います。`EndDraw` が `D2DERR_RECREATE_TARGET` を返した場合、ウィンドウの描画先が無効になったため、RenderTarget と Brush を破棄します。次回の描画時に `CreateDeviceResources` が再作成します。

Factory まで破棄しないのは、Factory が描画先に依存しないリソースだからです。`WM_SIZE` で `Resize` を呼ぶのは、ウィンドウのクライアント領域と描画先のサイズを一致させるためです。

## 6. パターン読み込み

### `PatternLoader` を分ける理由

パターンファイルの読み込みは、世代更新や描画とは別の責務です。`PatternLoader` にファイル形式の知識を集めることで、`App` は読み込んだ `Pattern` を表示・配置することに集中できます。

`App` のコンストラクターで `PatternLoader::Load(L"patterns")` を呼ぶのは、ウィンドウと ListView を初期化する前に一覧を用意するためです。

### ヘッダーとグリッド

ローダーは `NAME`、`TYPE`、`CYCLE` をメタデータとして読み、`PATTERN:` の後をセルグリッドとして読みます。表示用の情報とシミュレーション用のセルデータを、`Pattern` という 1 つのデータへまとめています。

グリッドの行幅、`0`／`1` 以外の文字、外周の生存セルを検証するのは、配置後の扱いをすべてのパターンで統一するためです。

ファイルは UTF-8 で保存し、Win32 の UI へ渡す前に `MultiByteToWideChar` で `wstring` へ変換します。BOM を除去するのは、BOM がパターン名の先頭文字として表示されるのを防ぐためです。

## 7. コモンコントロール

### `UpDownControl`

世代交代間隔は Edit と UpDown を組み合わせています。UpDown を buddy として Edit に関連付けることで、入力欄を表示しながら矢印で数値を増減できます。

`UDN_DELTAPOS` は現在値ではなく増減量の通知です。`OnNotify` では刻み幅を適用し、`UDM_SETPOS32` で表示値を更新します。`ClampInput` は手入力された値も範囲内へ収める処理です。

### `ListViewControl`

パターン一覧は名前・種類・周期の複数列を持つため、ListView の report モードを使います。`LVN_ITEMACTIVATE` の行番号を `m_patterns` の添字として使い、選択されたパターンを盤面へ配置します。

現在は ListView の行順と `m_patterns` の順序が一致する設計です。並べ替えや削除機能を追加する場合は、行番号とデータの対応方法を見直す必要があります。

## 8. 所有権とクラス分割

`App` は `LifeGame` と `D2DRenderer` を `std::unique_ptr` で所有します。`unique_ptr` は所有者が 1 つであることを表し、`App` の破棄時に関連オブジェクトも自動的に破棄します。

一方、`HWND` は Win32 が管理するハンドルです。`App` はハンドルを保持しますが、`delete` はしません。C++ オブジェクトは RAII、Win32 のハンドルは Win32 API というように、所有者と解放方法を分けて考えます。

## 9. コードを読む順番

機能を追加するときは、次の順番で確認すると処理を追いやすくなります。

1. `src/main.cpp` で起動順序を確認する。
2. `src/App.cpp` で、操作がどのメッセージから始まるかを確認する。
3. シミュレーションなら `src/LifeGame.cpp`、描画なら `src/D2DRenderer.cpp` を確認する。
4. パターンなら `Pattern.h`、`PatternLoader.cpp`、`src/ctl/ListViewControl.cpp` を確認する。
5. UI コントロールなら、通知元と `WM_COMMAND`／`WM_NOTIFY` の処理を確認する。

ボタンを 1 つ追加するだけでも、コントロール生成、ID、メッセージ処理、状態変更、再描画に関係します。1 つの関数だけでなく、イベントがどの層を通って状態へ届くかを追うことが、このプロジェクトを理解する近道です。
