#pragma once
#include <cstdint>
#include <array>

struct Chip8 {
    std::array<uint8_t, 4096> memory{};
    std::array<uint8_t, 16> V{};
    uint16_t I{};
    uint16_t pc{0x200};
    std::array<uint16_t, 16> stack{};
    uint8_t sp{};
    uint8_t delay_timer{};
    uint8_t sound_timer{};
    std::array<bool, 64*32> display{};
    std::array<bool, 16> keypad{};
};