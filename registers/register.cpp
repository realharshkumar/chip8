#include "register.h"

u8 registers::get_V (u8 i)
{
    if (i<0 || i>15) {
        throw std::runtime_error("Not a legal general purpose register number!");
    }
    return general_purpose_registers.at(i);
}

void registers::set_V (u8 i, u8 value)
{
    if (i<0 || i>15) {
        throw std::runtime_error("Not a legal general purpose register number!");
    }
    general_purpose_registers[i] = value;
}

u8 registers::get_timer (std::string timer)
{
    if (timer=="delay") {
        return special_purpose_registers.at(0);
    } else if (timer=="sound") {
        return special_purpose_registers.at(1);
    } else {
        throw std::invalid_argument("invalid timer name");
    }
}

void registers::set_timer (std::string timer, u8 value)
{
    if (timer=="delay") {
        special_purpose_registers[0] = value;
    } else if (timer=="sound") {
        special_purpose_registers[1] = value;
    } else {
        throw std::invalid_argument("invalid timer name");
    }
}

u16 registers::get_I ()
{
    return I;
}

void registers::set_I (u16 value)
{
    I = value;
}

u16 registers::get_PC ()
{
    return PC;
}
void registers::set_PC (u16 updated_PC_value)
{
    PC = updated_PC_value;
}

u16 registers::get_SP ()
{
    return STACK.top();
}

void registers::popSTACK ()
{
    STACK.pop();
}

void registers::pushSTACK (u16 addr)
{
    STACK.push(addr);
}