#include <string>
#include <iostream>
#include <fstream>
#include "chip8.hpp"

int main() {
    Chip8 machine;
    
    const std::string rom_path = "roms/2-ibm-logo.ch8";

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

    return 0;
}