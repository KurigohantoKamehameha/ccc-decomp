#include "game/screen_state.h"
#include "game/dead_end.h"
#include "game/dead_end_funcs.h"
#include "game/surface_funcs.h"

extern "C" const ScreenStateFunc DeadEnd_UpdateMain_method;

void DeadEnd_Draw(DeadEnd *end)
{
    int result = DeadEnd_IsState(&end->state, DeadEnd_UpdateMain_method);
    if (result == 0) {
        return;
    }
    Surface_Draw(&end->image);
}
