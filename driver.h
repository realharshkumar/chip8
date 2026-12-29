#include "using.h"
#include "registers/register.h"
#include "memory/memory.h"
#include "interpreter/interpreter.h"
#include "io/io.h"
#include <chrono>
#include <thread>
#include <SDL3/SDL.h>

class driver {
public:
    driver(char* file_);
    driver();
    
    void handle_event(const SDL_Event& event);
private:
    registers REGISTERS;
    memory MEMORY;

    void start_game();
};