#include "game/screen_state.h"
#include "game/my_room_funcs.h"

bool MyRoom_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return MyRoom_StateRefEquals(state, &copy);
}
