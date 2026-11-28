#include <iostream>
#include "chip8.hpp"

int main() {
    Chip8 machine;
    std::cout << "PC : 0x" << std::hex << machine.pc << std::dec << std::endl;
    std::cout << "Taille : " << sizeof(Chip8) << std::endl;

    return 0;
}