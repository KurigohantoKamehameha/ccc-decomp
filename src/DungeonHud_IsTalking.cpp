#include "game/dungeon_hud.h"
#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_hud_globals.h"

int DungeonHud_IsTalking(void)
{
    if (!(g_DungeonHud == 0)) {
        if (!(g_DungeonHud->lineVisible == 0)) {
            return 0x1;
        }
        return g_DungeonHud->logCount;
    }
    return 0;
}
