#include "driver.h"
#include <iostream> // remove later on

driver::driver (char* file_)
    :   MEMORY(file_)
{
    start_game();
}

driver::driver ()
{
    std::cout<<"Pick a game to play from the storage!"<<std::endl;
    // start_loop();
}

void driver::start_game ()
{
    interpreter INTERPRETER;
    io::keyboard KEYBOARD;
    io::display DISPLAY;
}