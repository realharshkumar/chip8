#include "register.h"

u8 registers::get_V (int i)
{
    assert(i>=0 && i<=15);
    return general_purpose_registers.at(i);
}

u8 registers::get_timer (std::string timer)
{
    if (timer=="delay") {
        return special_purpose_registers.at(0);
    } else if (time=="sound") {
        return special_purpose_registers.at(1);
    } else {
        throw std::invalid_argument("invalid timer name");
    }
}

inline u16 get_I ()
{
    return I;
}

inline u16 get_PC ()
{
    return PC;
}

inline u8 get_SP ()
{
    return SP;
}