#include "game/screen_state.h"
#include "game/my_room_funcs.h"

extern "C" void MyRoom_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    MyRoom_SetStateRef(state, &copy, force);
}
