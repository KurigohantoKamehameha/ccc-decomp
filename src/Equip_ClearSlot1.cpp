#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
#include "game/equip_funcs.h"
#include "game/master_funcs.h"
Save;
GameState;

void Equip_ClearSlot1(void)
{
    g_Save.equip1Category = -1;
    g_Save.equip1Id = -1;
    int result = (int)Actor_FindByKind(0);
    if (result == 0) {
        return;
    }
    Master_ClearEquip(result, 1, ((((*(int *)&g_GameState.flags) & GAME_DUNGEON) != 0) & 0xFF));
}
