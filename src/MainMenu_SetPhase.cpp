#include "game/screen_state.h"

extern "C" void MainMenu_SetPhase(ScreenState *s, int x)
{
    s->phase = x;
}
