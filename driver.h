#include "using.h"
#include "registers/register.h"
#include "memory/memory.h"

class driver {
public:
    driver(char* file_);
    driver();

private:
    registers REGISTER;
    memory MEMORY;
};