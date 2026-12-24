#include "game/dead_end.h"
#include "game/save.h"
#include "game/game_flags.h"
#include "game/dead_end_funcs.h"
#include "game/dead_end_globals.h"

void DeadEnd_Close(void)
{
    if (g_DeadEnd) {
        g_DeadEnd->done = 1;
        g_DeadEnd = 0;
        (*(unsigned *)&g_GameState.flags) &= ~GAME_SCREEN_OPEN;
    }
}
