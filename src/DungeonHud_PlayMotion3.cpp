#include "game/dungeon_hud.h"
#include "game/dungeon_hud_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/dungeon_hud_globals.h"

void DungeonHud_PlayMotion3(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    Mob_Play((Mob *)g_DungeonHud->statusMob, -1, 0x3, 0);
    return;
}
