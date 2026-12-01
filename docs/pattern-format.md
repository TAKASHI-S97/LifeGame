# パターンファイルの形式

## 概要

パターンファイルは UTF-8 のテキストファイルで、拡張子は .pattern とします。起動時に作業ディレクトリの patterns フォルダーから読み込まれます。

## 基本形式

```text
NAME: パターン名
TYPE: StillLife
CYCLE: 1
PATTERN:
010
001
111
``` 

`NAME:`, `TYPE:`, `CYCLE:` の後に必ず半角スペースを入れる。  
`PATTERN:` 行は半角スペースなし。  
`PATTERN:` 行の次の行からセルグリッドを記述します。  
`PATTERN:` は必ず最後に記述します。

## グリッドの制約

- 四辺（先頭行/列、末尾行/列に必ず生存セルが最低一つ存在する）
- 各行のセル数が同一
- セルの生死は半角数字 0, 1 で表現（1 は生存、0 は死滅）
- 条件を満たさないファイルは一覧に表示されない

## ヘッダー

| 項目 | 必須 | 内容 |
|---|---|---|
| NAME: | 必須 | 一覧に表示する名前。空文字は不可 |
| TYPE: | 任意 | StillLife、Oscillator、Spaceship、Breeder、Methuselah、その他 |
| CYCLE: | 任意 | 周期の半角数値。負の値は一覧で ∞ と表示 |
| PATTERN: | 必須 | グリッド開始マーカー |

TYPE の未対応値は Other。

## 分類値

| 値 | 表示 |
|---|---|
| StillLife | 固定物体 |
| Oscillator | 振動子 |
| Spaceship | 移動物体 |
| Breeder | 繁殖型 |
| Methuselah | 長寿型 |
| Other | その他 |

## 例

```text
NAME: ブロック
TYPE: StillLife
CYCLE: 1
PATTERN:
11
11
``` 

2×2 の固定物体を表す例です。ファイル名は `block.pattern` のように `.pattern` 拡張子にしてください。