// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Layer812
#pragma once
#include "Arduino.h"

namespace m5 {
enum class board_t : int { board_M5StopWatch = 30 };
}
namespace fonts { static const int Font4 = 4; }
static const int middle_center = 4;
static const unsigned TFT_BLACK = 0x0000u;
static const unsigned TFT_WHITE = 0xFFFFu;

struct MockDisplay {
    int brightness = -1;
    int rotation = -1;
    int drawStringCount = 0;
    int fillCount = 0;
    int width() const { return 466; }
    int height() const { return 466; }
    void setBrightness(int b) { brightness = b; }
    void setRotation(int r) { rotation = r; }
    void fillScreen(unsigned) { ++fillCount; }
    void fillRect(int,int,int,int,unsigned) {}
    void setTextDatum(int) {}
    void setFont(const int*) {}
    void setTextSize(float) {}
    void setTextColor(unsigned,unsigned) {}
    void drawString(const char*,int,int) { ++drawStringCount; }
};
struct MockConfig {
    int serial_baudrate = 0;
    bool clear_display = false;
    bool internal_imu = false;
    bool internal_rtc = false;
    bool internal_spk = false;
    bool internal_mic = false;
};
struct MockLog {
    template<typename... Args> void printf(const char*, Args...) {}
};
struct MockM5 {
    MockConfig configPassed;
    int startCount = 0;
    MockDisplay Display;
    MockLog Log;
    MockConfig config() const { return {}; }
    void begin(const MockConfig& c) { configPassed = c; ++startCount; }
    m5::board_t getBoard() const { return m5::board_t::board_M5StopWatch; }
};
extern MockM5 M5;
