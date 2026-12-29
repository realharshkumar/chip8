/*
16 general purpose regisers         -   8bit
I register to store memory address  -   16bit
DT (delay timer) register           -   8bit
ST (sound timer) register           -   8bit
PC (program counter)                -   16bit
SP (stack pointer)                  -   8bit
*/
#pragma once

#include "../using.h"

class registers {
public:
    registers() = default;

    u8 get_V(u8 i);
    u8 get_timer(std::string timer);
    u16 get_I();
    u16 get_PC();
    u16 get_SP();

    void set_V(u8, u8);
    void set_I(u16);
    void set_PC(u16);
    void set_timer(std::string timer, u8);
    void popSTACK();
    void pushSTACK(u16);
private:
    std::array<u8, 16> general_purpose_registers{}; // {V0-f}
    std::array<u8, 2> special_purpose_registers{};  // {DT, ST}
    u16 I{};
    u16 PC{0x200};

    stack STACK{};
};