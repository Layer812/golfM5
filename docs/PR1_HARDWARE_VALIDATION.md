# PR #1 — swipe / HUD hardware validation

**Status: physical StopWatch test accepted by the owner on 2026-12-30; source integration approved. Published firmware image not updated.** Credit: [@nongxl](https://github.com/nongxl),
[original PR #1](https://github.com/Layer812/golfM5/pull/1).
Contributor commit: `0f042a87048ace85a3a8790da3cdb634d53fd31d`.
Current baseline before integration: `b942eae` (R13 FIX3 source plus handoff).
Original PR commit is kept in the integrated source ancestry. No application binary,
bootloader, partition table, preview asset, or distribution image is replaced.

## Windows, fresh build and single APP-only flash

The original test used `work/pr1-hud-hardware-validation-20261230` in a separate clean checkout. For future builds use the current main after the source integration. Install PlatformIO CLI through the usual local
environment if needed. Confirm `git rev-parse HEAD` and save the actual SHA.
The current golfM5 R13 FIX3 configuration pins PlatformIO espressif32 6.12.0,
M5Unified 0.2.21 and M5GFX 0.2.28; keep these together for the regression comparison.
Both are fetched from their verified official Git tag commits (GFX first), as
PlatformIO Registry no longer resolves M5GFX 0.2.28 in the reported environment.
For an existing failed checkout, remove only the local .pio build directory
before re-running the build; no device flash or installed toolchain is erased.
A 0.3.x common-library migration is a separate device-compatibility gate;
do not claim this validation branch satisfies that migration.

```bat
git clone --branch main https://github.com/Layer812/golfM5.git golfM5-pr1
cd golfM5-pr1
git rev-parse HEAD
pio run -e golf_native -t clean
RUN_NATIVE_BUILD_ONLY.cmd
```

Stop if build fails. Confirm the physical StopWatch COM port, close the serial
monitor and place it in ROM download mode. Set the actual COM port explicitly:
```bat
python flash_app_only.py COMxx .pio\build\golf_native\firmware.bin
```

Replace COMxx; do not use a fixed offset or a generic upload/erase command.
This uses the existing preflight to select the active APP slot and preserves
all other flash regions. Record device identity, build SHA, application SHA256
and the flash result. Reboot manually and check the display. No GitHub Actions.

## Acceptance checklist (real device, one normal flash)

- [ ] Boot: physical StopWatch splash, 466x466 screen, normal display/PSRAM,
  no reset or hang; serial log reports actual board and memory.
- [ ] READY screen: central view unobstructed; left map and right 156px power
  gauge, wind/shot info and bezel hints legible and not clipped.
- [ ] Horizontal swipe direction: right drag turns aim left, left turns right;
  stationary tap does not alter aim, small movement filtered; LOW/MID/HIGH
  sensitivities differ, aim limited to ±75 degrees.
- [ ] Drag bottom IMPACT pad: centered, +/- extrema and live central magnified
  preview; release removes preview; dragging across regions never switches
  gestures. Other touches never shoot.
- [ ] Keep finger held across menu close, physical shot, cup/next hole and
  long-drive result; no unexpected aim, next-hole skip or impact edit.
- [ ] Physical left menu / right shot; power and actual launch heading match
  readouts. AUTO CUP ON and OFF; water penalty restores expected heading.
- [ ] In-flight/rolling readouts, wind, map, hazards and shot feedback intact.
- [ ] 9-hole tournament scorecard and next-hole transitions, DRACON three-shot
  round, replay, sound, vibration, water/ravine/bunker interactions.
- [ ] Compare responsiveness and legibility to preserved R13 FIX3; adjust
  HUD only if an issue is observed. No FPS/quality claim without measurement.

## Actual owner report — 2026-12-30

The owner confirmed flashing and testing a physical StopWatch: 「実機で確認しました！スワイプ操作も快適で、画面も見やすくなりました。特に問題ありませんので、正式にmainに取り込み」. Swipe operation and display legibility passed the reported physical play test. The full checklist above is retained for future exhaustive regression; individual unchecked items, firmware hash on Windows, FPS and battery measurements were not independently documented. Owner approved main integration; distribution image update is a separate action.
