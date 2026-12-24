#include "game/screen_state.h"
#include "game/my_room_funcs.h"

bool MyRoom_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}
