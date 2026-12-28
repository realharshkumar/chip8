#include "io.h"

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
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 100);
    clear_render();
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDebugText(renderer, 216, 156, "Welcome to chip8 emulator!");
    SDL_RenderPresent(renderer);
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