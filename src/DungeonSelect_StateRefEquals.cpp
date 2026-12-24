#include "game/screen_state.h"
#include "game/dungeon_select_funcs.h"

bool DungeonSelect_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
