#include "game/funcs.h"

extern "C" {
extern int *Item_GetOwnedInCategory(int, int, int *);
extern int Item_IsRoomCostume(int, int, int), Item_IsRoomExtra(int, int, int);

int MyRoom_CountOwnedCostumes(int mode)
{
    int count = 0;
    int total = Item_CountOwnedInCategory(2);
    int i = 0;
    int extra;

    for (; i < total; ++i) {
        extra = 0;
        int *item = Item_GetOwnedInCategory(i, 2, &extra);
        if (!item)
            continue;
        if (mode == 0) {
            if (Item_IsRoomCostume(item[0], item[1], 0))
                ++count;
            else if (Item_IsRoomExtra(item[0], item[1], 0))
                ++count;
        } else if (mode == 1) {
            if (Item_IsRoomCostume(item[0], item[1], 1))
                ++count;
            else if (Item_IsRoomExtra(item[0], item[1], 1))
                ++count;
        }
    }
    return count;
}
}
