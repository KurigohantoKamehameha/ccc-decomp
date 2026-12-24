#include "game/screen_state.h"

extern "C" void ItemMenu_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
