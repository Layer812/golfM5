// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Layer812
#pragma once
#include <cstdint>

struct MockESP {
    unsigned getPsramSize() const { return 8u * 1024u * 1024u; }
    unsigned getFlashChipSize() const { return 16u * 1024u * 1024u; }
};
extern MockESP ESP;
inline void delay(unsigned) {}
