# futaba 編集用フォルダー

geek-rabb1tさんの vial-qmk(`gr_master`)をもとに、キーボード futaba を編集するためのフォルダー。
個人利用のみ。回答は日本語で。

## ルール

- 頼まれない限り、push もプルリクエストの作成もしない。
- 編集対象は futaba のみ。それ以外のキーボードは `C:\Users\dev\projects\keyboards\qmk_firmware`(元のQMK、`master` ブランチ)で編集する。
- `master` を `futaba` にマージしない(別系統で差分が大きい)。
- このフォルダーは `qmk_firmware` の git worktree。ブランチは `futaba` のまま使う。

## 編集する場所(`keyboards/geek_rabb1t/` 以下)

- `futaba/keymaps/vial/keymap.c`: キー配列(Vial対応、主に使う)
- `futaba/keymaps/vial/vial.json`: Vialアプリ用の定義
- `futaba/keymaps/default/keymap.c`: キー配列(Vialなし)
- `futaba/keyboard.json`: ピン、エンコーダー、レイアウト
- `futaba/config.h`: トラックパッドのサイズ・解像度、I2Cピン
- `trackpad/`: トラックパッドの動作。`grt65_exp_kit` と共用なので、変更は両方に影響する

keymap.c の LAYOUT には、通常のキーに加えて、物理キーではないトラックパッドの設定用の項目(`GRTL_*`、`GRT_*` など)も並んでいる。数と順序を崩さない。

## ビルド(QMK MSYS 1.12.0、`C:\QMK_MSYS`)

初回と、サブモジュールの更新があったとき:

    git submodule update --init --recursive --jobs 8

ビルド(QMK MSYS のターミナルで実行):

    cd /c/Users/dev/projects/keyboards/vial-qmk-futaba
    qmk compile -kb geek_rabb1t/futaba -km vial -j 6

- 必ずこのフォルダーに移動してから実行する(`qmk` は別フォルダーの QMK を対象にすることがある)。
- 成功すると、このフォルダーに `geek_rabb1t_futaba_vial.uf2` ができる。
- 初回は約9分かかった。
- futaba の readme にある `make futaba:default` は、フォルダー構成と合わない。
- マイコンは RP2040。

Claude の Bash ツールから実行する場合は、ログインシェル内で `USERPROFILE` が消えるため、中で設定し直す。
時間がかかるのでバックグラウンドで実行する。起動時に出る `Could not determine home directory` は、設定前の表示なので無視してよい:

    MSYSTEM=MINGW64 /c/QMK_MSYS/usr/bin/bash.exe -lc 'export USERPROFILE="C:\\Users\\dev"; cd /c/Users/dev/projects/keyboards/vial-qmk-futaba && qmk compile -kb geek_rabb1t/futaba -km vial -j 6'

## 相手の更新を取り込む

    git fetch geek-rabb1t
    git merge geek-rabb1t/gr_master
