#include "interpreter.h"

interpreter::interpreter ()
    :   to_hex{
        {0, '0'},
        {1, '1'},
        {2, '2'},
        {3, '3'},
        {4, '4'},
        {5, '5'},
        {6, '6'},
        {7, '7'},
        {8, '8'},
        {9, '9'},
        {10, 'A'},
        {11, 'B'},
        {12, 'C'},
        {13, 'D'},
        {14, 'E'},
        {15, 'F'}
    }
{ }

nibble_2 interpreter::seperate (u8 byte)
{
    u8 nibble1 = 0, nibble2 = 0;

    u8 extracter = 1;
    extracter <<= 7;

    for (int i{0};i<4;i++) {
        nibble1 |= (byte & extracter);

        extracter >>= 1;
    }
    for (int i{0};i<4;i++) {
        nibble2 |= (byte & extracter);

        extracter >>= 1;
    }

    nibble1>>=4;

    return {nibble1, nibble2};
}

nibble_4 interpreter::extract (u8 byte1, u8 byte2)
{
    auto [nibble1, nibble2] = seperate(byte1);
    auto [nibble3, nibble4] = seperate(byte2);

    return {nibble1, nibble2, nibble3, nibble4};
}

template <typename... arg>
u16 interpreter::combine (arg... nibble)
{   
    u16 result = 0;
    ((result = (result<<4) | (nibble)), ...);
    return result;
}

void interpreter::run (memory& MEMORY, registers& REGISTERS, io::display& DISPLAY)
{
    // DECODE
    u16 PC = REGISTERS.get_PC();
    u8 byte1 = MEMORY.value_at(PC), byte2 = MEMORY.value_at(PC+1);

    nibble_4 nibbles = extract(byte1, byte2);
    u8 nibble1 = nibbles.at(0);
    u8 nibble2 = nibbles.at(1);
    u8 nibble3 = nibbles.at(2);
    u8 nibble4 = nibbles.at(3);
    
    // update program counter now as PC can change in the SWITCH statement, and updating afterwards will give unexpected results
    REGISTERS.set_PC(REGISTERS.get_PC()+2);

    // EXECUTE
    switch (to_hex[nibble1]) {
        case '0':// 0
        {
            if (to_hex[nibble2]=='0' && to_hex[nibble3]=='E' && to_hex[nibble4]=='0') {
                DISPLAY.clear();
            }
            break;
        }
        case '1':
        {
            REGISTERS.set_PC(combine(nibble2, nibble3, nibble4));
            break;
        }
        case '6':
        {
            REGISTERS.set_V(nibble2, combine(nibble3, nibble4));
            break;
        }
        case '7':
        {
            REGISTERS.set_V(nibble2, REGISTERS.get_V(nibble2)+combine(nibble3, nibble4));
            break;
        }
        case 'A':
        {
            REGISTERS.set_I(combine(nibble2, nibble3, nibble4));
            break;
        }
        case 'D':
        {
            u8 x0 = REGISTERS.get_V(nibble2)%64;
            u8 y0 = REGISTERS.get_V(nibble3)%32;
            REGISTERS.set_V(15, 0);

            for (u8 row{0};row<nibble4;row++) {
                u8 sprite_row = MEMORY.value_at(REGISTERS.get_I() + row);
                if (DISPLAY.draw_row(x0, (y0+row)%32, sprite_row)) {
                    REGISTERS.set_V(15, 1);
                }
            }
            break;
        }
    }
}