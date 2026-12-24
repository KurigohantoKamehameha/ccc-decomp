#include "game/screen_state.h"
#include "game/dungeon_select_funcs.h"

bool DungeonSelect_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return DungeonSelect_StateRefEquals(state, &copy);
}
