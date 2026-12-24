#include "game/save.h"
#include "game/game_flag_guard_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int D_FFEFFFFF;

void GameFlagGuard_Restore(unsigned char *arg0)
{
    if (*arg0 == 0) {
        g_GameState.flags = (int)(g_GameState.flags & (int)&D_FFEFFFFF);
    }
}

#ifdef __cplusplus
}
#endif
