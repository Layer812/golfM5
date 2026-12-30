#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Layer812
set -euo pipefail
cd "$(dirname "$0")/.."
tmpdir="$(mktemp -d)"
trap 'rm -rf "$tmpdir"' EXIT
cxx="${CXX:-g++}"
"$cxx" -std=c++11 -Isrc tests/TEST_AUTO_CUP_AIM.cpp -o "$tmpdir/test_auto_cup"
"$cxx" -std=c++11 -Isrc tests/TEST_SWIPE_HUD.cpp -o "$tmpdir/test_swipe_hud"
"$tmpdir/test_swipe_hud"
"$tmpdir/test_auto_cup"
"$cxx" -std=c++11 -Itests/host_mock src/main.cpp tests/host_mock/MockStopWatch.cpp tests/TEST_NATIVE_BOOT.cpp -o "$tmpdir/test_native_boot"
"$tmpdir/test_native_boot"
python3 TEST_FACTORY_APP_BOOT.py >/dev/null
python3 TEST_FACTORY_ONLY_FIX3.py >/dev/null
echo 'PASS: AUTO CUP, swipe HUD, native startup, flash selection tests (host-only).'
