/*
Input:
    Keyboard
    1   2   3   C
    4   5   6   D
    7   8   9   E
    A   0   B   F

Output:
    SDL window
*/
#pragma once

#include <SDL3/SDL.h>
#include <map>
#include "../using.h"

namespace io {
    class keyboard {
        public:
        keyboard();
        void set_key_state (const SDL_Event& event);
        bool get_key_state (u8);
        key_info get_key_press ();

        private:
        std::array<bool ,16> key_state;
        std::map<SDL_Scancode, char> key_map;
        key_info key_press;
    };

    class display {
        public:
        display();
        ~display();
        
        void present();
        void clear();
        bool draw_row(u8, u8, u8);
        void file_not_found();

        private:
        SDL_Window* window;
        SDL_Renderer* renderer;
        pixels PIXELS{};
    };

    class speaker {
        public:
        speaker();
        ~speaker();

        void make_sound_if(bool);
        private:
        SDL_AudioStream* stream{};
        int phase{};
    };
}