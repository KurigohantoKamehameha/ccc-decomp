#include "game/screen_state.h"
#include "game/shop_funcs.h"

extern "C" void Shop_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Shop_SetStateRef(state, &copy, force);
}
