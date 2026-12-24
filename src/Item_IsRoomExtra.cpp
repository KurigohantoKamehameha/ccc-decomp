#include "game/item_funcs.h"

extern "C" int g_RoomExtraItem0[1];
extern "C" int g_RoomExtraItem1[1];

int Item_IsRoomExtra(int a, int b, int w)
{
    int k = (a << 16) | b;
    if (w == 0) {
        for (unsigned i = 0; i < 1; i++)
            if (g_RoomExtraItem0[i] == k)
                return 1;
        return 0;
    }
    if (w == 1) {
        for (unsigned i = 0; i < 1; i++)
            if (g_RoomExtraItem1[i] == k)
                return 1;
    }
    return 0;
}
