#include "game/save.h"
#include "game/equip_funcs.h"

int Equip_GetSlot1(void)
{
    int result = (int)Equip_Find(g_Save.equip1Category, g_Save.equip1Id);
    return result;
}
