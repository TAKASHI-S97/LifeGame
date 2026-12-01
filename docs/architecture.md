# アーキテクチャ

## 全体構成

Win32 のウィンドウとメッセージループを入り口として、UI、シミュレーション、描画、パターン読み込みを分離しています。

```text
main.cpp
  └─ App
      ├─ LifeGame
      ├─ D2DRenderer
      ├─ PatternLoader
      └─ ctl::UpDownControl / ctl::ListViewControl
``` 

## コンポーネントの責務

### App

ウィンドウ、子コントロール、Win32 メッセージを管理し、開始／停止、クリア、サイドバー、セル編集を処理します。

### LifeGame

70×70 のセル配列を保持し、初期化、クリア、世代更新、パターン配置、トーラス境界を管理します。

### D2DRenderer

Direct2D のリソースを管理し、LifeGame のセル配列を読み取って描画します。

### PatternLoader / Pattern

patterns/*.pattern を読み込み、UTF-8 のメタデータと 0/1 のセルグリッドをパターンデータへ変換します。

### ctl

UpDownControl と ListViewControl は Win32 コモンコントロールのラッパーです。

## データとイベントの流れ

1. App 生成時に PatternLoader が patterns を読み込みます。
2. 初期化時にウィンドウ、コントロール、描画部、シミュレーション部を作成します。
3. 開始操作でタイマーを設定し、タイマーイベントごとに LifeGame::Update を呼び出します。
4. 再描画で D2DRenderer::Render が現在の盤面を描画します。
5. 停止中の操作は LifeGame::UpdateCells を通して盤面へ反映されます。

## プロジェクト構成

- `src/App.*`: アプリケーションと UI
- `src/LifeGame.*`: シミュレーションロジック
- `src/D2DRenderer.*`: Direct2D 描画
- `src/Pattern.*`: パターンデータ型
- `src/PatternLoader.*`: パターン読み込み
- `src/ctl/*`: コモンコントロール
- `patterns/*`: 同梱パターン
