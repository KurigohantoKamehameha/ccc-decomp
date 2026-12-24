#include "game/save.h"
Save;
GameState;
extern "C" int Actor_FindByKind(int, Save*);
extern "C" int Master_ClearEquip(int, int, int);
extern "C" void Equip_ClearSlot0(void)
{
    g_Save.equip0Category = -1;
    g_Save.equip0Id = -1;
    int result = Actor_FindByKind(0, (&g_Save));
    if (result == 0) {
        return;
    }
    Master_ClearEquip(result, 0, ((((*(int *)&g_GameState.flags) & 0x40) != 0) & 0xFF));
}
