/*
FETCH->DECODE->EXECUTE
^____________________|
*/
#pragma once

#include "../using.h"
#include "../memory/memory.h"
#include "../io/io.h"
#include "../registers/register.h"

class interpreter {
    public:
    interpreter();
    ~interpreter() = default;

    void run(memory&, registers&, io::display&);
    
    private:
    nibble_2 seperate(u8);
    nibble_4 extract(u8, u8);
    template <typename... arg>
    u16 combine(arg...);
    std::map<u8, char> to_hex;
};