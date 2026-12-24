#include "game/screen_state.h"
#include "game/shop_funcs.h"

bool Shop_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Shop_StateRefEquals(state, &copy);
}
