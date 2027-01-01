# reNera 編集用フォルダー

alektor-diyさんの vial-qmk(`vial` ブランチ)をもとに、キーボード reNera を編集するためのフォルダー。
個人利用のみ。回答は日本語で。

## ルール

- 頼まれない限り、push もプルリクエストの作成もしない。
- 編集対象は reNera。同じ作者のキーボード(falcon39qaz、sylvaone、tenora など)を編集するときもここを使う。
- `qmk_firmware`(`master`)や `vial-qmk-futaba`(`futaba`)とは別系統。互いにマージしない。
- このフォルダーは `qmk_firmware` の git worktree。ブランチは `renera` のまま使う。

## 編集する場所(`keyboards/renera/` 以下)

- `keymaps/vial/keymap.c`: キー配列と独自機能(US/JIS切り替え、Excelレイヤーなど)
- `keymaps/vial/vial.json`: Vialアプリ用の定義。`customKeycodes` の順序は keymap.c の enum と一致させる
- `keyboard.json`: ピン、レイアウト

keymap.c は futaba(`../vial-qmk-futaba`)から移植した。futaba との違い:

- トラックパッドとエンコーダーがないので、その設定はない。
- 最下段の左端が Excel、右端がスクリーンショット。US/JIS はレイヤー4の Y の位置。
- Vialの版が新しく、長押し判定(Permissive hold)の設定IDは 22(futaba は 8)。
- マクロ記録のため `DYNAMIC_MACRO_ENABLE` を有効にしている。

## ビルド(QMK MSYS、`C:\QMK_MSYS`)

初回と、サブモジュールの更新があったとき:

    git submodule update --init --recursive --jobs 8

ビルド(QMK MSYS のターミナルで実行):

    cd /c/Users/dev/projects/keyboards/vial-qmk-renera
    qmk compile -kb renera -km vial -j 6

- 必ずこのフォルダーに移動してから実行する。
- 成功すると、このフォルダーに `renera_vial.uf2` ができる。
- マイコンは RP2040。左右分割なので、左右両方に同じファイルを書き込む。

Claude の Bash ツールから実行する場合(バックグラウンドで):

    MSYSTEM=MINGW64 /c/QMK_MSYS/usr/bin/bash.exe -lc 'export USERPROFILE="C:\\Users\\dev"; cd /c/Users/dev/projects/keyboards/vial-qmk-renera && qmk compile -kb renera -km vial -j 6'

## 相手の更新を取り込む

    git fetch alektor-diy
    git merge alektor-diy/vial
