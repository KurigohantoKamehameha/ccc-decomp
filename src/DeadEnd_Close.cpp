#include "game/dead_end.h"
#include "game/save.h"
#include "game/game_flags.h"
#include "game/dead_end_funcs.h"

extern "C" struct DeadEnd *g_DeadEnd;

void DeadEnd_Close(void)
{
    if (g_DeadEnd) {
        g_DeadEnd->done = 1;
        g_DeadEnd = 0;
        (*(unsigned *)&g_GameState.flags) &= ~GAME_SCREEN_OPEN;
    }
}
