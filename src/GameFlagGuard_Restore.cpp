#include "game/save.h"
#include "game/game_flag_guard_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void GameFlagGuard_Restore(unsigned char *arg0)
{
    if (*arg0 == 0) {
        g_GameState.flags = (int)(g_GameState.flags & 0xFFEFFFFF);
    }
}

#ifdef __cplusplus
}
#endif
