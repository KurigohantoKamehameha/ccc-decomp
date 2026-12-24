#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"

extern "C" {
int Equip_IsSlot0Locked(int, int);
void Master_SetEquip(void *, void *, int, int, unsigned char);

int Equip_SetSlot0(int equip0Category, int equip0Id)
{
    void *act;
    if (Equip_IsSlot0Locked(equip0Category, equip0Id))
        return 0;
    g_Save.equip0Category = equip0Category;
    g_Save.equip0Id = equip0Id;
    act = Actor_FindByKind(0);
    if (act)
        Master_SetEquip(act, 0, equip0Category, equip0Id, (g_GameState.flags & GAME_DUNGEON) != 0);
    return 1;
}
}
