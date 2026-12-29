/*
FETCH->DECODE->EXECUTE
^____________________|
*/
#pragma once

#include <random>
#include "../using.h"
#include "../memory/memory.h"
#include "../io/io.h"
#include "../registers/register.h"

class interpreter {
    public:
    interpreter();
    ~interpreter() = default;

    bool run(memory&, registers&, io::display&, io::keyboard&);
    
    private:
    nibble_2 seperate(u8);
    nibble_4 extract(u8, u8);
    std::map<u8, char> to_hex;
    
    template <typename... arg>
    u16 combine(arg...);
};