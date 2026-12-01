# Life Game (Win32 + Direct2D)

Windows ネイティブ API（Win32 API）と Direct2D を使用して実装した、シンプルなコンウェイのライフゲーム（Conway's Game of Life）アプリケーションです。

<!-- スクリーンショットを貼る場合 -->
<!-- ![ScreenShot](docs/screenshot.png) -->

---

## 主な機能

- **ライフゲーム基本シミュレーション**
  - 開始 / 停止の切り替え
  - 盤面クリア
  - 世代交代間隔（ms）の設定（30ms ～ 1000ms）
  - 境界条件の切り替え（「上下左右を繋ぐ」トーラス構造 / 非トーラス）
- **プリセットパターンの読み込み**
  - 実行フォルダ内の `patterns/*.pattern` を起動時に自動読み込み
  - サイドバーのリストビューからパターンを選択して盤面中央へ配置
- **停止中の自由配置（セル編集）**
  - **左クリック / ドラッグ**：セルを生かす（追加）
  - **右クリック / ドラッグ**：セルを消す（削除）

---

## 動作環境・ビルド環境

- **OS**：Windows 10 / Windows 11
- **開発環境**：Visual Studio 2022（C++20 / Windows SDK）
- **使用技術**：Win32 API / Common Controls / Direct2D

---

## 使い方

1. 実行ファイル（`LifeGame.exe`）と同じディレクトリに `patterns` フォルダが配置されていることを確認して起動します。
2. 起動直後は初期配置（「LIFE GAME」ロゴ）が表示された停止状態です。
3. **「開始」** ボタンを押すと世代更新が始まります（実行中は間隔設定・境界条件・パターン選択・盤面編集がロックされます）。
4. **「停止」** 中は、盤面上のクリック＆ドラッグによるセル編集や、右上の **「＞」** ボタンからパターン一覧を開いて配置できます。

---

## ディレクトリ構成

```
.
├─ docs/
├─ src/
│   │─ ctl/
│   │   ├─ UpDownControl.h/.cpp
│   │   └─ ListViewControl.h/.cpp
│   ├─ App.h/.cpp
│   ├─ LifeGame.h/.cpp
│   ├─ D2DRenderer.h/.cpp
│   ├─ Pattern.h
│   ├─ PatternLoader.h/.cpp
│   └─ main.cpp
├─ patterns/
└─ README.md
```

| ファイル/ディレクトリ | 概要 |
|---|---|
| docs | ドキュメント格納ディレクトリ |
| ctl | コモンコントロールのラッパークラス格納ディレクトリ |
| UpDownControl.h/.cpp | アップダウンコントロールラッパークラス |
| ListViewControl.h/.cpp | リストビューコントロールラッパークラス |
| App.h/.cpp | アプリとウィンドウの管理・Win32 メッセージ処理 |
| LifeGame.h/.cpp | ライフゲームロジック |
| D2DRenderer.h/.cpp | Direct2D 描画処理 |
| Pattern.h | パターンの型定義 |
| PatternLoader.h/.cpp | パターンファイル読取処理 |
| main.cpp | エントリーポイント |
| patterns | パターン定義ファイル（.pattern）格納ディレクトリ |
| README.md | 本ファイル |

---

## ライセンス

MIT License

---

## ドキュメント

| ドキュメント | 内容 |
|---|---|
| [`README.md`](README.md) | 本ドキュメント |
| [`docs/specification.md`](docs/specification.md) | アプリ仕様 |
| [`docs/architecture.md`](docs/architecture.md) | アーキテクチャ |
| [`docs/development-notes.md`](docs/development-notes.md) | 開発ポイント |
| [`docs/pattern-format.md`](docs/pattern-format.md) | パターンファイルのルール |