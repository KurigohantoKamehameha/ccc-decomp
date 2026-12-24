#include "game/save.h"
extern "C" int Equip_Find(int, int);

extern "C" int Equip_GetSlot1(void)
{
    int result = Equip_Find(g_Save.equip1Category, g_Save.equip1Id);
    return result;
}
