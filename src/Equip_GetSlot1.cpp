#include "game/save.h"
struct S1 { char pad0[0xCD2]; short fCD2; short fCD4; };
extern "C" int Equip_Find(int, int);
extern "C" int Equip_GetSlot1(void)
{
    int result = Equip_Find(g_Save.equip1Category, g_Save.equip1Id);
    return result;
}
