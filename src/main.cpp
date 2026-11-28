#include <string>
#include <iostream>
#include <fstream>
#include <SDL2/SDL.h>
#include "chip8.hpp"

constexpr int SCALE = 10;

void step(Chip8 &machine) {
    //FETCH
    uint8_t high{machine.memory[machine.pc]};
    uint8_t low{machine.memory[machine.pc + 1]};
    uint16_t opcode{static_cast<uint16_t>((high << 8) | low)};
    machine.pc += 2;

    //DECODE
    uint8_t  family = (opcode & 0xF000) >> 12;   // 1st box: which instruction
    uint8_t  x      = (opcode & 0x0F00) >> 8;    // 2nd box: a register number
    uint8_t  y      = (opcode & 0x00F0) >> 4;    // 3rd box: another register number
    uint8_t  n      =  opcode & 0x000F;          // 4th box: a small number
    uint8_t  nn     =  opcode & 0x00FF;          // last 2 boxes: a value
    uint16_t nnn    =  opcode & 0x0FFF;          // last 3 boxes: an address

    //EXECUTE
    switch (family) {
    case 0x0:
        if (opcode == 0x00E0) {
            machine.display.fill(false);
        } else {
            std::cerr << std::uppercase << "Unknown opcode: " << std::hex << opcode << std::dec << std::endl;
        }
        break;
    case 0xD: {
        for (int row = 0; row < n; row++){
            uint8_t sprite_byte = machine.memory[machine.I + row];

            for (int col = 0; col < 8; col++) {
                if (sprite_byte & (0x80 >> col)) {
                    machine.display[(machine.V[y] + row) * DISPLAY_WIDTH + (machine.V[x] + col)] = true;
                }
            }
        }
        break;
    }   
    case 0x1:                // 1NNN: put NNN in PC
        machine.pc = nnn;    // =  : REPLACES the value
        break;
    case 0x6:                // 6XNN: put NN in VX
        machine.V[x] = nn;   // =  : REPLACES the value
        break;
    case 0x7:                // 7XNN: add NN to VX
        machine.V[x] += nn;  // += : ADDS to the value
        break;
    case 0xA:                // 6ANN: put NNN in IX
        machine.I = nnn;     // =  : REPLACES the value
        break;
    default:
        std::cerr << std::uppercase << "Unknown opcode: " << std::hex << opcode << std::dec << std::endl;
        break;
    }
}

void draw_display(SDL_Renderer* renderer, const Chip8& machine) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);  

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    for (int y = 0; y < DISPLAY_HEIGHT; y++) {
        for (int x = 0; x < DISPLAY_WIDTH; x++) {
            if (machine.display[y * DISPLAY_WIDTH + x]){
                SDL_Rect rect{x*SCALE, y*SCALE, SCALE, SCALE};
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }

    SDL_RenderPresent(renderer);
}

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

    SDL_Window* window = SDL_CreateWindow("CHIP-8", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, DISPLAY_WIDTH*SCALE, DISPLAY_HEIGHT*SCALE, 0);     
    if (window == nullptr) {
        std::cerr << "Could not create window: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr) {
        std::cerr << "Could not create renderer: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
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
        step(machine);
        draw_display(renderer, machine);
        SDL_Delay(16);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}