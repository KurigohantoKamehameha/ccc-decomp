#include "game/vec.h"
#include "game/game_camera.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"

void BattleHud_ProjectBone(int unused, BattleUnit *battleUnit, int kind, int x, int y, Vec3W *out)
{
    Vec3W scratch, pos, center;
    BattleUnit_GetBonePos(battleUnit, (Vec3 *)&pos, kind, &scratch);
    Camera_Project(&g_Camera->camera, (Vec3 *)&pos, (Vec3 *)&pos);
    pos.x += (float)x;
    pos.y += (float)y;
    center.x = 240.0f;
    center.y = 136.0f;
    center.z = 0.0f;
    pos.x -= center.x;
    pos.y -= center.y;
    *out = pos;
}
