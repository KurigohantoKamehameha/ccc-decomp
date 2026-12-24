#include "game/funcs.h"
extern "C" int Item_IsInFlag42List();

extern "C" int DungeonMenu_IsBlockedByFlag42(int arg0, int arg1)
{
    int r0 = Item_IsInFlag42List();
    if (r0 == 0) {
        return 0;
    }
    int r1 = Flag_Get(0x42);
    if (r1 == 0) {
        return 0;
    }
    return 1;
}
