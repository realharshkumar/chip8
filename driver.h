#include "using.h"
#include "registers/register.h"
#include "memory/memory.h"
#include "interpreter/interpreter.h"
#include "io/io.h"

class driver {
public:
    driver(char* file_);
    driver();
private:
    registers REGISTERS;
    memory MEMORY;

    void start_game();
};