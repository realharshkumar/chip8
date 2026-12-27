#include "memory.h"

memory::memory (char* rom_path)
{
    std::ifstream game_code(rom_path, std::ios::binary);

    if (!game_code) {
        throw std::runtime_error("Could not open ROM file");
    } else {
        int i = 0x200;
        while (i<4096 && game_code.read(reinterpret_cast<char*> (&ram[i]), 1)) {
            i++;
        }
    }
}