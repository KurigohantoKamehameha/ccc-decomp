#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/camera_globals.h"

extern "C" int GameCamera_SetNear(int, float);
extern "C" int GameCamera_SetFar(int, float);

void Battle_RestoreClip(Battle *battle)
{
    GameCamera_SetNear((int)g_Camera, battle->savedNear);
    GameCamera_SetFar((int)g_Camera, battle->savedFar);
}
