#include "game/screen_state.h"
#include "game/shop_funcs.h"

bool Shop_IsPrevState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Shop_PrevStateRefEquals(state, &copy);
}
