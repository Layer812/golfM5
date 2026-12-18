# BALL'S EYE GOLF R13 FIX3 — factory-only / unused otadata 対応（COM13）

## 今回の実機ログから確定したこと

- 独立起動版のWindows PlatformIOビルド: **SUCCESS（614,608バイト）**。
- ESP32-S3 / 16MB Flash / ROM DOWNLOAD: PASS。
- 実機パーティション: nvs 0x9000/0x5000、otadata 0xE000/0x2000、**app0（factory）0x10000/0x300000**、spiffs 0x310000/0xCF0000。**OTA APPは0個**。
- FIX2は `SAFE STOP: Invalid ota_seq in sector 1`。パーティション読取りは成功し、APPへの書込みは未実施。

## 原因と修正

ESP-IDFのブートローダーは、OTA APPが0個ならfactory APPを選びます。otadataのセクター内容はこの選択に使いません。FIX2は未使用otadataを読み、未初期化・不完全な情報を見て誤って停止していました。

- **APP領域がfactoryだけ**のときはotadataの内容を読みません。実機のpartition type/subtype=0/0でfactoryを識別し、名前 `app0` をそのまま認めます。
- OTA APPが存在する場合、従来どおりotadataを読み、CRC・状態・起動先を確認します。これが曖昧な場合は書込み禁止。
- 選択APPの先頭のESPイメージヘッダー（0xE9）とBINの領域内収容を確認し、**書込み先はapp0（0x10000）のみ**。
- Bootloader / partition table / otadata / NVS / SPIFFS には書込みません。Flash全消去なし。
- 既存のファームウェアソースとビルドCMD、共通設定、ゲーム素材は**FIX2と同一**。変更する実装ファイルは `flash_app_only.py` のみ。

ESP-IDF参考: https://github.com/espressif/esp-idf/blob/master/components/bootloader_support/src/bootloader_utility.c

## 実行（COM13）

`F:\build\tmp` にZIPを展開してから、ROM DOWNLOADモードのStopWatchで以下1行を実行します。

```bat
F:\build\tmp\BALLSEYE_R13_FIX3_FACTORY_ONLY_BOOT_COM13\RUN_NATIVE_BUILD_FLASH_APP_ONLY.cmd COM13
```

**テスト範囲**: Pythonのホスト回帰テスト・保護ファイル照合・ZIP検査。R13のPlatformIO実ビルド成功はユーザーが提示したログによるものです。FIX3の実機書込み・画面表示は未確認です。
