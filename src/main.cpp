#include <string>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <SDL2/SDL.h>
#include "chip8.hpp"

int main(int, char*[]) {
    Chip8 machine;
    
    const std::string rom_path = "roms/2-ibm-logo.ch8";

    std::cout << "PC: 0x" << std::hex << machine.pc << std::dec << std::endl;
    std::cout << "Size: " << sizeof(Chip8) << std::endl;

    // Binary mode: prevents Windows from translating line-ending bytes
    std::ifstream file(rom_path, std::ios::binary);

    // Use is_open() rather than !file: with this MinGW build,
    // a failed open does not set the stream's fail state
    if(!file.is_open()) {
        std::cerr << "Could not open : " << rom_path << std::endl;
        return 1;
    }      

    std::cout << "ROM opened" << std::endl;

    uint16_t address{START_ADDRESS};

    char c;
    while(file.get(c)) {
        // Bounds check: writing past the array would silently corrupt memory
        if (address >= MEMORY_SIZE) {
            std::cerr << "ROM too large" << std::endl;
            return 1;
        }
        machine.memory[address] = static_cast<uint8_t>(c);
        address++;
    }
    std::cout << "Loaded " << address - START_ADDRESS << " bytes" << std::endl;

    // Cast to int: uint8_t is an unsigned char and would print as a character
    std::cout << std::hex << static_cast<int>(machine.memory[START_ADDRESS]) << " " << static_cast<int>(machine.memory[START_ADDRESS+1]) << std::dec << std::endl;

    const uint16_t rom_end{address};
    while(machine.pc < rom_end) {
        uint16_t high{machine.memory[machine.pc]};
        uint16_t low{machine.memory[machine.pc + 1]};
        uint16_t opcode{static_cast<uint16_t>((high << 8) | low)};
        std::cout << std::hex << std::uppercase << std::setfill('0') << std::setw(4) << machine.pc << " : " << std::setw(4) << opcode << std::dec << std::endl;
        machine.pc += 2;
    }

    if(SDL_Init(SDL_INIT_VIDEO) != 0){
        std::cerr << "Could not initialize video system: " << SDL_GetError() << std::endl;
        return 1;
    }  

    constexpr int SCALE = 10;
    SDL_Window* window = SDL_CreateWindow("CHIP-8", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, DISPLAY_WIDTH*SCALE, DISPLAY_HEIGHT*SCALE, 0);     
    if (window == nullptr) {
        std::cerr << "Could not create window: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    bool running{true};

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)){
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }
        SDL_Delay(16);
    }
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}