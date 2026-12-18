# BALL'S EYE GOLF R13 FIX2 — factory APP `app0` 対応 / COM13

この版は **R13 FIX1のWindows実ビルドSUCCESSログ**を受けて、APP-ONLY安全書込みの事前確認だけを修正したものです。

## 原因

R13 FIX1はアプリのコンパイルと BIN 生成が正常終了し、読取り専用のESP32-S3・16MB Flash・セキュリティ状態・パーティション表読取りにも成功しました。しかし `flash_app_only.py` はfactory APPのラベルが `factory` の場合しか認めず、実機の **`app0`（type 0 / subtype 0）** で停止しました。

従前の同一COM13実機ログには `app0` を `0x10000` から3MiBでAPP-ONLY書き込んだ実績があります。今回のログの安全停止時点では何も書き込まれていません。

## 修正

- factory APPを**ラベル名ではなくtype=0/subtype=0**で認識。`app0`を正しく処理します。
- 実機パーティション表からfactory APPの実アドレス／実サイズを採用。パーティション表やストレージは書換えません。
- factoryのみでotadata/OTAが存在しなければfactory APPを次回起動先として選択。
- otadataが消去状態でfactory APPがある場合、factoryを次回起動先として選択。
- OTAが存在する場合も、ラベル名ではなくOTAサブタイプ(0x10–0x1F)とotadataのCRC・状態で次回起動先を決定。
- 起動先不明、複数factory、APP重複、サイズ超過、CRC不一致、OTA_PENDING_VERIFYなどは**書込み前に中止**。
- 決定したAPPの先頭に既存ESP32 image header（0xE9）があることを読み取り専用で確認。
- **書込みは選択されたAPP領域だけ。** bootloader/partition table/otadata/NVS/storage/coredumpは変更しない。実機設定を変えるための全消去は行わない。

**既存の実装で変更したファイルは `flash_app_only.py` だけ**です。`src/main.cpp`、`src/golf_game.cpp`、`src/GamePhysics.hpp`、`src/GameControls.hpp`、`boards/golf-stopwatch.json`、`platformio.ini`、CMDはR13 FIX1から変更していません。

## 実行

ZIPを `F:\build\tmp` に展開し、StopWatchをROM DOWNLOADモードにした状態で **COM13** を指定します。

```bat
F:\build\tmp\BALLSEYE_R13_FIX2_FACTORY_APP0_SAFE_COM13\RUN_NATIVE_BUILD_FLASH_APP_ONLY.cmd COM13
```

書込みなしでビルドのみ：

```bat
F:\build\tmp\BALLSEYE_R13_FIX2_FACTORY_APP0_SAFE_COM13\RUN_NATIVE_BUILD_ONLY.cmd
```

`TEST_FACTORY_APP_BOOT.py` はPC上のパーティション表・起動選択テストであり、**デバイスへの接続はしません**。

## 検証

- 既報Windows環境: R13 FIX1のPlatformIO実ビルド SUCCESS、614,608バイト。
- FIX2: Python構文検査、factory APP / OTA boot selectionなど21件のホスト検証PASS。
- R13 FIX1からの既存コード差分: `flash_app_only.py` のみ。
- FIX2のWindows PlatformIO実ビルドは未実施。ただしビルド対象のコード・設定はFIX1と同一。
- FIX2の実機APP-ONLY書込みおよび表示は未確認。
