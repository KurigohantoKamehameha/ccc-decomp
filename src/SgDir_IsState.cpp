#include "game/screen_state.h"
#include "game/sg_dir_funcs.h"

bool SgDir_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return SgDir_StateRefEquals(state, &copy);
}
