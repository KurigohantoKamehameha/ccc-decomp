#include "game/battle.h"
#include "game/battle_funcs.h"

extern "C" int g_Camera;
extern "C" int GameCamera_SetNear(int, float);
extern "C" int GameCamera_SetFar(int, float);

int Battle_RestoreClip(Battle *battle)
{
    GameCamera_SetNear(g_Camera, battle->savedNear);
    int result = GameCamera_SetFar(g_Camera, battle->savedFar);
    return result;
}
