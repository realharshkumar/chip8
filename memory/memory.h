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
    
    u8 get_value_at(u16);
    u16 get_digit_addr_of(u8);

    void set_value_at(u16, u8);
private:
    ram RAM{};
};