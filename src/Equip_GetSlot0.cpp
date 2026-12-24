#include "game/save.h"
extern "C" int Equip_Find(int, int);

extern "C" int Equip_GetSlot0(void)
{
    int result = Equip_Find(g_Save.equip0Category, g_Save.equip0Id);
    return result;
}
