#include "game/save.h"
int Equip_IsSlot0Locked(int, int); void *Actor_FindByKind(int); void Master_SetEquip(void *, void *, int, int, unsigned char);
int Equip_SetSlot0(int a, int b)
{
    void *act;
    if (Equip_IsSlot0Locked(a, b)) return 0;
    g_Save.equip0Category = a;
    g_Save.equip0Id = b;
    act = Actor_FindByKind(0);
    if (act) Master_SetEquip(act, 0, a, b, (g_GameState.flags & 0x40) != 0);
    return 1;
}
