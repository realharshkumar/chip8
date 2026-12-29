#include "io.h"
#include <iostream> // to remove when testing is done

using namespace io;

display::display ()
    :   PIXELS{}
{
    if (!SDL_Init (SDL_INIT_VIDEO|SDL_INIT_AUDIO)) {
        throw std::runtime_error(SDL_GetError());
    }

    if (!(window = SDL_CreateWindow("CHIP8 EMULATOR", 640, 320, 0))) {
        throw std::runtime_error(SDL_GetError());
    }

    if (!(renderer = SDL_CreateRenderer(window, NULL))) {
        throw std::runtime_error(SDL_GetError());
    }
}

display::~display ()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
}

void display::clear ()
{
    PIXELS.fill(false);
}

void display::present ()
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0 , 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    for (int y{0};y<32;y++) {
        for (int x{0};x<64;x++) {
            if (PIXELS[y*64 + x]) {
                SDL_FRect rect{x*10.0f, y*10.0f, 10.0f, 10.0f};
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }

    SDL_RenderPresent(renderer);
}

bool display::draw_row (u8 startx, u8 y, u8 row)
{
    bool overlap = false;

    for (u8 col{0};col<8 && startx+col<64;col++) {
        u8 x = startx+col;

        if (!(row & (0x80>>col))) continue;

        if (PIXELS[y*64+x]) overlap=1;
        PIXELS[y*64+x] ^= 1;
    }

    return overlap;
}

void display::file_not_found ()
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0 , 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDebugText(renderer, 80.0f, 156.0f, "Put a .ch8 game file as the first argument of the executable");

    SDL_RenderPresent(renderer);
    SDL_Delay(5000);
}