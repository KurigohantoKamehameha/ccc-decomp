#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
Save;
GameState;
extern "C" int Master_ClearEquip(int, int, int);

extern "C" void Equip_ClearSlot0(void)
{
    g_Save.equip0Category = -1;
    g_Save.equip0Id = -1;
    int result = (int)Actor_FindByKind(0);
    if (result == 0) {
        return;
    }
    Master_ClearEquip(result, 0, ((((*(int *)&g_GameState.flags) & GAME_DUNGEON) != 0) & 0xFF));
}
