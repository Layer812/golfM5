# BALL'S EYE GOLF R13 FIX1 — Windows CMD path quoting fix

**ログの原因**: `RUN_NATIVE_BUILD_ONLY.cmd` の `pio run -d "%~dp0" -e golf_native` は、`%~dp0` の末尾の `\` が引用符と干渉し、PlatformIOが `-e golf_native` をディレクトリ名の一部として解釈する場合があります。

**修正**: 直前で既に `cd /d "%~dp0"` を実行しているため、PIOには作業ディレクトリを改めて渡さず、`pio run -e golf_native` だけを実行します。

**変更ファイルは `RUN_NATIVE_BUILD_ONLY.cmd` の1行だけ。** 起動コード、ゴルフ本体、ボード定義、ライブラリ設定、APP-only書込みスクリプトは変更していません。

## 実行

ZIPを `F:\build\tmp` に展開し、StopWatchをROMダウンロードモードにしてCOM13を使用する場合:

```bat
F:\build\tmp\BALLSEYE_R13_FIX1_NATIVE_CMD_QUOTE_COM13\RUN_NATIVE_BUILD_FLASH_APP_ONLY.cmd COM13
```

ビルドのみ:

```bat
F:\build\tmp\BALLSEYE_R13_FIX1_NATIVE_CMD_QUOTE_COM13\RUN_NATIVE_BUILD_ONLY.cmd
```

**注意**: 修正は引数の構文エラーのみです。実機表示とWindowsでのコンパイル結果は未検証です。事前の実行ログでは `pio` の引数検証で停止しており、書込みは行われていません。
