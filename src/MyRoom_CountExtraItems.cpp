#include "game/item_funcs.h"
#include "game/my_room_funcs.h"

struct Item {
    int kind;
    int id;
};

int MyRoom_CountExtraItems(int mode)
{
    int n = 0;
    int count = Item_CountOwnedInCategory(2);
    for (int i = 0; i < count; i++) {
        int extra = 0;
        Item *item = (Item *)Item_GetOwnedInCategory(i, 2, &extra);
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
