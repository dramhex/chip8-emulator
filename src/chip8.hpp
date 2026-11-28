#pragma once
#include <cstdint>
#include <array>

struct Chip8 {
    std::array<uint8_t, 4096> memory{};
    std::array<uint8_t, 16> V{};
    uint16_t I = 0;
};