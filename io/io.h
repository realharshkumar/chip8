/*
Input:
    Keyboard
    1   2   3   C
    4   5   6   D
    7   8   9   E
    A   0   B   F

Output:
    SDL window
    // to be updated
*/

#include <SDL3/SDL.h>

namespace io {
    class keyboard {
        public:

        private:

    };

    class display {
        public:
        display();
        ~display();
        
        void render_default();
        void clear_render();

        private:
        SDL_Window* window;
        SDL_Renderer* renderer;

    };
}