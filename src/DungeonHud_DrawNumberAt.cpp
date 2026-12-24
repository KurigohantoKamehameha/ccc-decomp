#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_hud_globals.h"

extern "C" {

void DungeonHud_DrawNumberAt(float param_1, Vec4 *param_2, unsigned int param_3, unsigned int param_4, int param_5, unsigned int param_6, void *param_7, int param_8)
{
    if (g_DungeonHud != 0) {
        DungeonHud_DrawWorldNumber((int)g_DungeonHud, (Vec3WA *)((float *)param_2), param_3, param_4, param_5, param_6, (int)param_7, param_8, param_1);
    }
    return;
}
}
