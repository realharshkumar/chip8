#include "io.h"
#include "../using.h"
#include <cctype>

using namespace io;

keyboard::keyboard () 
{
    key_map[SDL_SCANCODE_1] = '1';
    key_map[SDL_SCANCODE_2] = '2';
    key_map[SDL_SCANCODE_3] = '3';
    key_map[SDL_SCANCODE_4] = 'C';

    key_map[SDL_SCANCODE_Q] = '4';
    key_map[SDL_SCANCODE_W] = '5';
    key_map[SDL_SCANCODE_E] = '6';
    key_map[SDL_SCANCODE_R] = 'D';

    key_map[SDL_SCANCODE_A] = '7';
    key_map[SDL_SCANCODE_S] = '8';
    key_map[SDL_SCANCODE_D] = '9';
    key_map[SDL_SCANCODE_F] = 'E';

    key_map[SDL_SCANCODE_Z] = 'A';
    key_map[SDL_SCANCODE_X] = '0';
    key_map[SDL_SCANCODE_C] = 'B';
    key_map[SDL_SCANCODE_V] = 'F';
}

int idx_of (char c)
{
    if (std::isalpha(c)) {
        return c-'A'+10;
    } else {
        return c-'0';
    }
}

void keyboard::set_key_state (const SDL_Event& event)
{
    if (event.type == SDL_EVENT_KEY_DOWN && key_map.find(event.key.scancode)!=key_map.end()) {
        
        char input_char = key_map[event.key.scancode];
        key_state[idx_of(input_char)] = true;
        key_press = {true, idx_of(input_char)};

    } else if (event.type == SDL_EVENT_KEY_UP && key_map.find(event.key.scancode)!=key_map.end()) {
        
        char release_char = key_map[event.key.scancode];
        key_state[idx_of(release_char)] = false;
        key_press.first = false;

    }
}

key_info keyboard::get_key_press ()
{
    return key_press;
}

bool keyboard::get_key_state (u8 key)
{
    return key_state[key & 15];// leat significant hex digit(0xF) to cap the array acces
}

speaker::speaker ()
{
    SDL_AudioSpec spec{SDL_AUDIO_F32, 1, 44100};
    stream = SDL_OpenAudioDeviceStream (SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
    if (!stream) throw std::runtime_error(SDL_GetError());
    SDL_ResumeAudioStreamDevice(stream);
}

speaker::~speaker()
{
    SDL_DestroyAudioStream(stream);
}


void speaker::make_sound_if (bool on)
{
    if (!on)
    {
        SDL_ClearAudioStream(stream);
        return;
    }

    float samples[1024];
    if (SDL_GetAudioStreamQueued(stream) < static_cast<int>(2 * sizeof(samples))) {
        for (float& s: samples) {
            s = (phase<50) ? 0.1f : -0.1f;
            phase = (phase+1) % 100;
        }
        SDL_PutAudioStreamData(stream, samples, sizeof(samples));
    }
}