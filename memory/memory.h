/*
4kb RAM   -   4096B
|_  Interpreter -   512B
|_  Program     -   3584B
*/

#include "../using.h"

class memory {
public:
    memory() = default;

    // getters later on
private:
    array<u8, 4096> ram;
};