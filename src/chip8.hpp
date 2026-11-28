#pragma once
#include <cstdint>
#include <array>

constexpr uint16_t START_ADDRESS = 0x200;
constexpr uint16_t MEMORY_SIZE = 4096;
constexpr int DISPLAY_WIDTH = 64;
constexpr int DISPLAY_HEIGHT = 32;

struct Chip8 {
    std::array<uint8_t, MEMORY_SIZE> memory{};
    std::array<uint8_t, 16> V{};
    uint16_t I{};
    uint16_t pc{START_ADDRESS};
    std::array<uint16_t, 16> stack{};
    uint8_t sp{};
    uint8_t delay_timer{};
    uint8_t sound_timer{};
    std::array<bool, DISPLAY_WIDTH*DISPLAY_HEIGHT> display{};
    std::array<bool, 16> keypad{};
};