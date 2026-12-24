#include "game/screen_state.h"
#include "game/dead_end.h"
#include "game/dead_end_funcs.h"

extern "C" const ScreenStateFunc DeadEnd_Finish_method;

void DeadEnd_ReleasePack(DeadEnd *end)
{
    DeadEnd_SetState(&end->state, DeadEnd_Finish_method, 0);
}
