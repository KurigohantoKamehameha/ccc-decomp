#include "game/screen_state.h"
#include "game/dead_end.h"
#include "game/dead_end_funcs.h"
#include "game/tex_bank_funcs.h"
extern "C" const ScreenStateFunc DeadEnd_ReleasePack_method;

void DeadEnd_Unload(DeadEnd *end)
{
    TexBank_Free(0x193);
    DeadEnd_SetState(&end->state, DeadEnd_ReleasePack_method, 0);
}
