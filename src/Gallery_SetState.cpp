#include "game/screen_state.h"
#include "game/gallery_funcs.h"

extern "C" void Gallery_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Gallery_SetStateRef(state, &copy, force);
}
