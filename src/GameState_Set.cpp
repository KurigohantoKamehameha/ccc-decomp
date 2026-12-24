#include "game/effect_system_funcs.h"
#include "game/game_state_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_GameState;

void GameState_Set(int arg0)
{
    g_GameState = arg0;
    if (arg0 != 0) {
        EffectSystem_SetPaused(1);
        return;
    }
    EffectSystem_SetPaused(0);
}

#ifdef __cplusplus
}
#endif
