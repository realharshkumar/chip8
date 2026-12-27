/*
4kb RAM   -   4096B
|_  Interpreter -   512B
|_  Program     -   3584B
*/

#include "../using.h"
#include <fstream>

class memory {
public:
    memory(char* rom_path);
    memory() = default; // to remove when the storage is implemented
    // getters later on
private:
    std::array<u8, 4096> ram{};
};