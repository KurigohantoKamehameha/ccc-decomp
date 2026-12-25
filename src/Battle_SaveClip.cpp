#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/camera_globals.h"
#include "game/game_camera_funcs.h"

void Battle_SaveClip(Battle *battle)
{
    battle->savedNear = GameCamera_GetNear(g_Camera);
    battle->savedFar = GameCamera_GetFar(g_Camera);
}
