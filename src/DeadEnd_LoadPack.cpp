#include "game/screen_state.h"
#include "game/dead_end.h"
#include "game/dead_end_funcs.h"

extern "C" const ScreenStateFunc DeadEnd_LoadAssets_method;

void DeadEnd_LoadPack(DeadEnd *end)
{
    DeadEnd_SetState(&end->state, DeadEnd_LoadAssets_method, 0);
}
