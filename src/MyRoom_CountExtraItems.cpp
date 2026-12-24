#include "game/funcs.h"

struct Item {
    int kind;
    int id;
};

extern "C" Item *Item_GetOwnedInCategory(int, int, int *);
extern "C" int Item_IsRoomExtra(int, int, int);

extern "C" int MyRoom_CountExtraItems(int mode)
{
    int n = 0;
    int count = Item_CountOwnedInCategory(2);
    for (int i = 0; i < count; i++) {
        int extra = 0;
        Item *item = Item_GetOwnedInCategory(i, 2, &extra);
        if (!item)
            continue;
        if (mode == 0) {
            if (Item_IsRoomExtra(item->kind, item->id, 0))
                n++;
        } else if (mode == 1) {
            if (Item_IsRoomExtra(item->kind, item->id, 1))
                n++;
        }
    }
    return n;
}
