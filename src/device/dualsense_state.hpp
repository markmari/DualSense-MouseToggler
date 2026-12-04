#pragma once

#include <cstdint>

namespace ds::device {

enum class DPadDirection : uint8_t {
    North = 0,
    NorthEast = 1,
    East = 2,
    SouthEast = 3,
    South = 4,
    SouthWest = 5,
    West = 6,
    NorthWest = 7,
    Neutral = 8
};

struct DualSenseState {
    // Stick analogici (0 = min, 128 = centro, 255 = max)
    uint8_t left_stick_x = 128;
    uint8_t left_stick_y = 128;
    uint8_t right_stick_x = 128;
    uint8_t right_stick_y = 128;

    // Grilletti analogici (0 - 255)
    uint8_t l2_trigger = 0;
    uint8_t r2_trigger = 0;

    // D-Pad
    DPadDirection dpad = DPadDirection::Neutral;

    // Pulsanti frontali e dorsali
    bool square = false;
    bool cross = false;
    bool circle = false;
    bool triangle = false;
    bool l1 = false;
    bool r1 = false;
    bool l2_button = false;
    bool r2_button = false;
    bool create = false;
    bool options = false;
    bool l3 = false;
    bool r3 = false;
    bool ps = false;
    bool touchpad_click = false;
    bool mute = false;
};

} // namespace ds::device