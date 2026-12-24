#include "game/dungeon_hud.h"
#include "game/dungeon_hud_funcs.h"

extern "C" DungeonHud *g_DungeonHud;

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
