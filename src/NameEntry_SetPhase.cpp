#include "game/screen_state.h"
#include "game/name_entry_funcs.h"

void NameEntry_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}
