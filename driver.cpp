#include "driver.h"
#include <iostream> // remove later on

driver::driver (char* file_)
    :   MEMORY(file_)
{
    start_game();
}
driver::driver ()
{
    io::display DISPLAY;

    DISPLAY.file_not_found();
}

void driver::start_game ()
{
    interpreter INTERPRETER;
    io::display DISPLAY;
    io::keyboard KEYBOARD;
    io::speaker SPEAKER;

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

        for (int i=0;i<10;i++){
            if (INTERPRETER.run(MEMORY, REGISTERS, DISPLAY, KEYBOARD)) break;
        }
        
        u8 dt = REGISTERS.get_timer("delay");
        if (dt>0) REGISTERS.set_timer("delay", dt-1);
        u8 st = REGISTERS.get_timer("sound");
        SPEAKER.make_sound_if(REGISTERS.get_timer("sound")>0);
        if (st>0) {
            REGISTERS.set_timer("sound", st-1);
        }

        DISPLAY.present();

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}