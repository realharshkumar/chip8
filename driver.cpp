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
    // start_game();
}

void driver::start_game ()
{
    interpreter INTERPRETER;
    io::display DISPLAY;
    io::keyboard KEYBOARD;

    bool running = true;
    SDL_Event event;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            } else {
                KEYBOARD.set_key_state(event);
            }
        }

        // Fetch for interpreter
        {
            u16 pc = REGISTERS.get_PC();
            INTERPRETER.run(MEMORY, REGISTERS, DISPLAY);
        }

        DISPLAY.present();

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}