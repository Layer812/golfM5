// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Layer812
// Run from host test harness with mocked M5Unified/Arduino; NOT firmware source.
#include <cassert>
#include "Arduino.h"
#include "M5Unified.h"
extern void setup();
extern void loop();
namespace balls_eye_golf {
int starts=0;
int updates=0;
void begin() { ++starts; }
void update() { ++updates; }
}
int main() {
    setup();
    assert(M5.startCount==1);
    assert(M5.configPassed.clear_display && M5.configPassed.internal_imu);
    assert(M5.configPassed.internal_rtc && M5.configPassed.internal_spk);
    assert(M5.configPassed.internal_mic);
    assert(M5.Display.brightness == 180 && M5.Display.rotation == 0);
    assert(M5.Display.drawStringCount == 1);
    assert(balls_eye_golf::starts == 1);
    loop();
    loop();
    assert(balls_eye_golf::updates == 2);
    return 0;
}
