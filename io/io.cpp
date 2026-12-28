#include "io.h"
#include "../using.h"

using namespace io;

display::display ()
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

    render_default();
}

void display::render_default ()
{
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);

    SDL_Delay(5000);
}

display::~display ()
{
    clear_render();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
}

void display::clear_render ()
{
    SDL_RenderClear(renderer);
}