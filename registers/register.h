/*
16 general purpose regisers         -   8bit
I register to store memory address  -   16bit
DT (delay timer) register           -   8bit
ST (sound timer) register           -   8bit
PC (program counter)                -   16bit
SP (stack pointer)                  -   8bit
*/

#include <array>
#include "../using.h"

class registers {
public:
    registers() = default;

    u8 get_V(int i);
    u8 get_timer(std::string timer);
    inline u16 get_I();
    inline u16 get_PC();
    inline u8 get_SP();

private:
    std::array<u8, 16> general_purpose_registers{}; // {V0-f}
    std::array<u8, 2> special_purpose_registers{};  // {DT, ST}
    u16 I{};
    u16 PC{0x200};
    u8 SP{};
};