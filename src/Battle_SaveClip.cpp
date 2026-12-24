#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/camera_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
float GameCamera_GetNear(int);
float GameCamera_GetFar(int);

void Battle_SaveClip(Battle *battle)
{
    battle->savedNear = GameCamera_GetNear((int)g_Camera);
    battle->savedFar = GameCamera_GetFar((int)g_Camera);
}

#ifdef __cplusplus
}
#endif
