#ifndef KEY_H
#define KEY_H 1

#include <SDL_keycode.h>

/* Names for some hard-coded keys. */

enum key
{
    KEY_EXIT       = SDLK_ESCAPE,

    KEY_LOOKAROUND = SDLK_F5,
    KEY_WIREFRAME  = SDLK_F6,
    KEY_RESOURCES  = SDLK_F7,
    KEY_LEVELSHOTS = SDLK_F8,

    KEY_FPS        = SDLK_F9,
    KEY_POSE       = SDLK_F10,
    KEY_FULLSCREEN = SDLK_F11,
    KEY_SCREENSHOT = SDLK_F12
};

#if defined(__EMSCRIPTEN__)
#define KEY_IS_PAUSE(c) ((c) == KEY_EXIT || (c) == SDLK_SPACE)
#else
#define KEY_IS_PAUSE(c) ((c) == KEY_EXIT)
#endif

#endif
