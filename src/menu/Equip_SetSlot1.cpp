#include "game/actor_kinds.h"
#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
#include "game/equip_funcs.h"

extern "C" {
void Master_SetEquip(void *, void *, int, int, unsigned char);

int Equip_SetSlot1(int equip1Category, int equip1Id)
{
    void *act;
    if (Equip_IsSlot1Locked())
        return 0;
    g_Save.equip1Category = equip1Category;
    g_Save.equip1Id = equip1Id;
    act = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (act)
        Master_SetEquip(act, (void *)1, equip1Category, equip1Id, (g_GameState.flags & GAME_DUNGEON) != 0);
    return 1;
}
}
