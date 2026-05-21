#pragma once
#include <cstdint>
#include <vector>
#include "structs.h"

namespace InputBits
{
    const uint8_t INPUT_UP    = 1 << 0; // W
    const uint8_t INPUT_DOWN  = 1 << 1; // S
    const uint8_t INPUT_LEFT  = 1 << 2; // A
    const uint8_t INPUT_RIGHT = 1 << 3; // D
    const uint8_t INPUT_PUNCH = 1 << 4; // J
    const uint8_t INPUT_KICK  = 1 << 5; // K
    const uint8_t INPUT_BLOCK = 1 << 6; // I <-- ADD THIS NEW BITMASK FLAG
}

// Represents a distinct, cleanly parsed input event in time
struct InputEvent 
{
    uint8_t direction;    // Standard NumPad layout: 5=Neutral, 6=Forward, 2=Down, 3=Down+Forward, etc.
    bool punch_just_pressed;
    bool kick_just_pressed;
    uint32_t age_frames;  // How many frames old this clean command state is
};

