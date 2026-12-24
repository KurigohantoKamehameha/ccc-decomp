#include "game/screen_state.h"
#include "game/gallery_funcs.h"

bool Gallery_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Gallery_StateRefEquals(state, &copy);
}
