#include "game/funcs.h"
extern int *Item_GetOwnedInCategory(int, int, int *);
extern int Item_IsPlayerCostume(int, int, int);
extern int Item_IsServantCostume(int, int, int);

int MyRoom_CountCostumes(int mode)
{
    int count = 0;
    int total = Item_CountOwnedInCategory(2);
    int index = 0;
    int itemMetadata;
    for (; index < total; ++index) {
        itemMetadata = 0;
        int *item = Item_GetOwnedInCategory(index, 2, &itemMetadata);
        if (!item)
            continue;
        if (mode == 0 || mode == 1) {
            if (Item_IsPlayerCostume(item[0], item[1], mode))
                ++count;
        } else if (mode == 0x11 || mode == 0x12 || mode == 0x13 ||
                   mode == 0x14) {
            if (Item_IsServantCostume(item[0], item[1], mode))
                ++count;
        }
    }
    return count;
}
