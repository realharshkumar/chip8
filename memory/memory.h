/*
4kb RAM   -   4096B
|_  Interpreter -   512B
|_  Program     -   3584B
*/
#pragma once

#include "../using.h"
#include <fstream>

class memory {
public:
    memory(char* rom_path);
    memory() = default; // to remove when the storage is implemented
    
    u8 value_at(u16);
private:
    ram RAM{};
};