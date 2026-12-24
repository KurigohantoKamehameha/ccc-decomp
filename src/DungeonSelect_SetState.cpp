#include "game/screen_state.h"
#include "game/dungeon_select_funcs.h"

extern "C" void DungeonSelect_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    DungeonSelect_SetStateRef(state, &copy, force);
}
