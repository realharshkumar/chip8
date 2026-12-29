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

bool interpreter::run (memory& MEMORY, registers& REGISTERS, io::display& DISPLAY, io::keyboard& KEYBOARD)
{
    // DECODE
    u16 PC = REGISTERS.get_PC();
    u8 byte1 = MEMORY.get_value_at(PC), byte2 = MEMORY.get_value_at(PC+1);

    nibble_4 nibbles = extract(byte1, byte2);
    u8 nibble1 = nibbles.at(0);
    u8 nibble2 = nibbles.at(1);
    u8 nibble3 = nibbles.at(2);
    u8 nibble4 = nibbles.at(3);
    
    // update program counter now as PC can change in the SWITCH statement, and updating afterwards will give unexpected results
    REGISTERS.set_PC(REGISTERS.get_PC()+2);

    // EXECUTE
    switch (to_hex[nibble1]) {
        case '0':
        {
            if (to_hex[nibble2]=='0' && to_hex[nibble3]=='E') {

                if (to_hex[nibble4]=='0') {// CLS
                    DISPLAY.clear();
                } else if (to_hex[nibble4]=='E') {// RET
                    REGISTERS.set_PC(REGISTERS.get_SP());
                    REGISTERS.popSTACK();
                }

            }
            break;
        }
        case '1':// JP addr
        {
            REGISTERS.set_PC(combine(nibble2, nibble3, nibble4));
            break;
        }
        case '2':// CALL addr
        {
            REGISTERS.pushSTACK(REGISTERS.get_PC());
            REGISTERS.set_PC(combine(nibble2, nibble3, nibble4));
            break;
        }
        case '3':// SE Vx, byte
        {
            u8 value = combine(nibble3, nibble4);

            if (REGISTERS.get_V(nibble2) == value) {
                REGISTERS.set_PC(REGISTERS.get_PC()+2);
            }
            break;
        }
        case '4':// SNE Vx, byte
        {
            u8 value = combine(nibble3, nibble4);

            if (REGISTERS.get_V(nibble2) != value) {
                REGISTERS.set_PC(REGISTERS.get_PC()+2);
            }
            break;
        }
        case '5':// SE Vx, Vy
        {
            if (nibble4 == 0) {
                if (REGISTERS.get_V(nibble2) == REGISTERS.get_V(nibble3)) {
                    REGISTERS.set_PC(REGISTERS.get_PC()+2);
                }
            }
            break;
        }
        case '6':// LD Vx, byte
        {
            REGISTERS.set_V(nibble2, combine(nibble3, nibble4));
            break;
        }
        case '7':// ADD Vx, byte
        {
            REGISTERS.set_V(nibble2, REGISTERS.get_V(nibble2)+combine(nibble3, nibble4));
            break;
        }
        case '8':
        {
            switch (to_hex[nibble4]) {
                case '0':// LD Vx, Vy
                {
                    REGISTERS.set_V(nibble2, REGISTERS.get_V(nibble3));
                    break;
                }
                case '1':// OR Vx, Vy
                {
                    REGISTERS.set_V(nibble2, (REGISTERS.get_V(nibble2) | REGISTERS.get_V(nibble3)));
                    REGISTERS.set_V(15, 0);
                    break;
                }
                case '2':// AND Vx, Vy
                {
                    REGISTERS.set_V(nibble2, (REGISTERS.get_V(nibble2) & REGISTERS.get_V(nibble3)));
                    REGISTERS.set_V(15, 0);
                    break;
                }
                case '3':// XOR Vx, Vy
                {
                    REGISTERS.set_V(nibble2, (REGISTERS.get_V(nibble2) ^ REGISTERS.get_V(nibble3)));
                    REGISTERS.set_V(15, 0);
                    break;
                }
                case '4':// ADD Vx, Vy
                {
                    u16 value = (u16)REGISTERS.get_V(nibble2) + REGISTERS.get_V(nibble3);
                    REGISTERS.set_V(nibble2, (u8)value);
                    REGISTERS.set_V(15, 0);
                    
                    if (value > 255) {
                        REGISTERS.set_V(15, 1);
                    }
                    break;
                }
                case '5':// SUB Vx, Vy
                {
                    u8 Vx = REGISTERS.get_V(nibble2), Vy = REGISTERS.get_V(nibble3);
                    REGISTERS.set_V(nibble2, Vx-Vy);
                    REGISTERS.set_V(15, 0);
                    
                    if (Vx >= Vy) {
                        REGISTERS.set_V(15, 1);
                    }

                    break;
                }
                case '6':// SHR Vx, {, Vy}
                {
                    u8 Vx = REGISTERS.get_V(nibble3);
                    REGISTERS.set_V(nibble2, Vx>>1);
                    REGISTERS.set_V(15, Vx & 1);
                    break;
                }
                case '7':// SUBN Vx, Vy
                {
                    u8 Vx = REGISTERS.get_V(nibble2), Vy = REGISTERS.get_V(nibble3);
                    REGISTERS.set_V(nibble2, Vy-Vx);
                    REGISTERS.set_V(15, 0);
                    
                    if (Vy >= Vx) {
                        REGISTERS.set_V(15, 1);
                    }
                    break;
                }
                case 'E':// SHL Vx {, Vy}
                {
                    u8 Vx = REGISTERS.get_V(nibble3);
                    REGISTERS.set_V(nibble2, Vx<<1);
                    REGISTERS.set_V(15, Vx>>7);
                    break;
                }
            }
            break;
        }
        case '9':
        {
            if (to_hex[nibble4] == '0') {
                u8 Vx = REGISTERS.get_V(nibble2), Vy = REGISTERS.get_V(nibble3);

                if (Vx!=Vy) {
                    REGISTERS.set_PC(REGISTERS.get_PC()+2);
                }
            }

            break;
        }
        case 'A':// LD I, addr
        {
            REGISTERS.set_I(combine(nibble2, nibble3, nibble4));
            break;
        }
        case 'B':// JP V0, addr
        {
            REGISTERS.set_PC(combine(nibble2, nibble3, nibble4)+REGISTERS.get_V(0));
            break;
        }
        case 'C':// RND VX, byte
        {
            static std::mt19937 gen{std::random_device{}()};
            static std::uniform_int_distribution<int> dist(0, 255);

            REGISTERS.set_V(nibble2, dist(gen) & combine(nibble3, nibble4));

            break;
        }
        case 'D':// DRW Vx, Vy, nibble
        {
            u8 x0 = REGISTERS.get_V(nibble2)%64;
            u8 y0 = REGISTERS.get_V(nibble3)%32;
            REGISTERS.set_V(15, 0);

            for (u8 row{0};row<nibble4 && y0+row<32;row++) {
                u8 sprite_row = MEMORY.get_value_at(REGISTERS.get_I() + row);
                if (DISPLAY.draw_row(x0, y0+row, sprite_row)) {
                    REGISTERS.set_V(15, 1);
                }
            }
            return true;
        }
        case 'E':
        {
            if (to_hex[nibble3] == '9' && to_hex[nibble4] == 'E') {// SKP VX
                if (KEYBOARD.get_key_state(REGISTERS.get_V(nibble2))) {
                    REGISTERS.set_PC(REGISTERS.get_PC()+2);
                }
            } else if (to_hex[nibble3] == 'A' && to_hex[nibble4] == '1') {// SKNP Vx
                if (!(KEYBOARD.get_key_state(REGISTERS.get_V(nibble2)))) {
                    REGISTERS.set_PC(REGISTERS.get_PC()+2);
                }
            }
            break;
        }
        case 'F':
        {
            switch (to_hex[nibble3]) {
                case '0':
                {
                    if (to_hex[nibble4] == '7') {// LD Vx, DT
                        REGISTERS.set_V(nibble2, REGISTERS.get_timer("delay"));
                    } else if (to_hex[nibble4] == 'A') {// LD Vx, K
                        key_info key_press = KEYBOARD.get_key_press();

                        if (key_press.first == false) {
                            REGISTERS.set_PC(REGISTERS.get_PC()-2);
                        } else {
                            REGISTERS.set_V(nibble2, key_press.second);
                        }
                    }
                    break;
                }
                case '1':
                {
                    switch (to_hex[nibble4]) {
                        case '5':// LD DT, Vx
                        {
                            REGISTERS.set_timer("delay", REGISTERS.get_V(nibble2));
                            break;
                        }
                        case '8':// LD ST, Vx
                        {
                            REGISTERS.set_timer("sound", REGISTERS.get_V(nibble2));
                            break;
                        }
                        case 'E':// ADD I, Vx
                        {
                            REGISTERS.set_I(REGISTERS.get_I()+REGISTERS.get_V(nibble2));
                            break;
                        }
                    }
                    break;
                }
                case '2':
                {
                    if (to_hex[nibble4] == '9') {// LD F, Vx
                        REGISTERS.set_I(MEMORY.get_digit_addr_of(REGISTERS.get_V(nibble2)));
                    }
                    break;
                }
                case '3':
                {
                    if (to_hex[nibble4] == '3') {// LD B, Vx
                        u16 I = REGISTERS.get_I();
                        u8 value = REGISTERS.get_V(nibble2);

                        MEMORY.set_value_at(I, (value/100)%10);
                        MEMORY.set_value_at(I+1, (value/10)%10);
                        MEMORY.set_value_at(I+2, (value)%10);
                    }
                    break;
                }
                case '5':
                {
                    if (to_hex[nibble4] == '5') {// LD [I], Vx
                        u16 I = REGISTERS.get_I();
                        for (u8 i{0};i<=nibble2;i++) {
                            MEMORY.set_value_at(I+i, REGISTERS.get_V(i));
                        }
                        REGISTERS.set_I(I + nibble2 + 1);
                    }
                    break;
                }
                case '6':
                {
                    if (to_hex[nibble4] == '5') {// LD Vx, [I]
                        u16 I = REGISTERS.get_I();
                        for (u8 i{0};i<=nibble2;i++) {
                            REGISTERS.set_V(i, MEMORY.get_value_at(I+i));
                        }
                        REGISTERS.set_I(I + nibble2 + 1);
                    }
                    break;
                }
            }
        }
    }
    return false;
}