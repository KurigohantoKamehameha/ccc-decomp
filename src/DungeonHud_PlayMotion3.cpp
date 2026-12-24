#include "game/funcs.h"
#include "game/dungeon_hud.h"
extern "C" DungeonHud *g_DungeonHud;

extern "C" void DungeonHud_PlayMotion3(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    Mob_Play(((int)g_DungeonHud->statusMob), -1, 0x3, 0);
    return;
}
