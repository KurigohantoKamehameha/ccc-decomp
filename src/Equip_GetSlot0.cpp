#include "game/save.h"
#include "game/equip_funcs.h"

int Equip_GetSlot0(void)
{
    int result = (int)Equip_Find(g_Save.equip0Category, g_Save.equip0Id);
    return result;
}
