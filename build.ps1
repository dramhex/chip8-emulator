# Build script for the CHIP-8 emulator (Windows, MinGW g++)
$SDL = "C:/libs/SDL2-2.32.10/x86_64-w64-mingw32"

g++ -std=c++17 -Wall -Wextra src/main.cpp -o build/chip8.exe `
    -I "$SDL/include" -L "$SDL/lib" -lmingw32 -lSDL2main -lSDL2

if ($?) { ./build/chip8.exe }