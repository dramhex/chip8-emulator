#include <string>
#include <iostream>
#include <fstream>
#include <SDL2/SDL.h>
#include "chip8.hpp"

bool load_rom(Chip8& machine, const std::string& path) {
    // Binary mode: prevents Windows from translating line-ending bytes
    std::ifstream file(path, std::ios::binary);

    // Use is_open() rather than !file: with this MinGW build,
    // a failed open does not set the stream's fail state
    if(!file.is_open()) {
        std::cerr << "Could not open : " << path << std::endl;
        return false;
    }      

    std::cout << "ROM opened" << std::endl;

    uint16_t address{START_ADDRESS};

    char c;
    while(file.get(c)) {
        // Bounds check: writing past the array would silently corrupt memory
        if (address >= MEMORY_SIZE) {
            std::cerr << "ROM too large: " << path << std::endl;
            return false;
        }
        machine.memory[address] = static_cast<uint8_t>(c);
        address++;
    }
    std::cout << "Loaded " << address - START_ADDRESS << " bytes" << std::endl;

    return true;
}

int main(int, char*[]) {
    Chip8 machine;
    
    const std::string rom_path = "roms/2-ibm-logo.ch8";

    if (!load_rom(machine, rom_path)) {
        return 1;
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