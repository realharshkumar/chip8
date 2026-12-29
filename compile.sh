printf '\e[3J'
clear

mkdir -p build
g++ -std=c++17 main.cpp driver.cpp io/o.cpp io/i.cpp interpreter/interpreter.cpp memory/memory.cpp registers/register.cpp $(pkg-config --cflags --libs sdl3) -o build/chip8