#include "game/battle.h"
#include "game/battle_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
float GameCamera_GetNear(int);
float GameCamera_GetFar(int);
extern int g_Camera;

void Battle_SaveClip(Battle *battle)
{
    battle->savedNear = GameCamera_GetNear(g_Camera);
    battle->savedFar = GameCamera_GetFar(g_Camera);
}

#ifdef __cplusplus
}
#endif
