#include "game/funcs.h"
extern "C" int g_DungeonHud;

extern "C" void DungeonHud_LoadMinimap(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    Minimap_Load((g_DungeonHud + 336));
    return;
}
