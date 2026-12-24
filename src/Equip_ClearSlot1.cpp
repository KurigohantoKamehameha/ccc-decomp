#include "game/save.h"
Save;
GameState;
extern "C" int Actor_FindByKind(int, Save*);
extern "C" int Master_ClearEquip(int, int, int);
extern "C" void Equip_ClearSlot1(void)
{
    g_Save.equip1Category = -1;
    g_Save.equip1Id = -1;
    int result = Actor_FindByKind(0, (&g_Save));
    if (result == 0) {
        return;
    }
    Master_ClearEquip(result, 1, ((((*(int *)&g_GameState.flags) & 0x40) != 0) & 0xFF));
}
