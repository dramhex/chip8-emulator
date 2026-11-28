#include <string>
#include <iostream>
#include <fstream>
#include "chip8.hpp"

int main() {
    Chip8 machine;
    const std::string rom_path = "roms/2-ibm-logo.ch8";

    std::cout << "PC : 0x" << std::hex << machine.pc << std::dec << std::endl;
    std::cout << "Size : " << sizeof(Chip8) << std::endl;

    std::ifstream file(rom_path, std::ios::binary);

    if(!file.is_open()) {
        std::cerr << "Could not open : " << rom_path << std::endl;
        return 1;
    }      

    std::cout << "ROM opened" << std::endl;
    return 0;
}