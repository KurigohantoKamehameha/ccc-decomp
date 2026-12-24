#include "game/item_funcs.h"

extern "C" {
typedef struct ItemView
{
    int group;
    int id;
} ItemView;

int Item_FindOwned(int group, int id, const ItemView **entry, int *quantity)
{
    const ItemView *selected = (const ItemView *)Item_Find(group, id);
    if (selected == 0) {
        *((const ItemView **)entry) = selected;
        *quantity = 0;
        return 1;
    }

    const ItemView *owned = 0;
    int count = 0;
    int length = Item_CountOwned();
    int index = 0;
    if (index < length) {
        do {
            if (Item_GetOwned(index, (const ItemParam **)&owned, &count) && selected->group == owned->group && selected->id == owned->id) {
                *((const ItemView **)entry) = owned;
                *quantity = count;
                return 1;
            }
            ++index;
        } while (index < length);
    }

    *((const ItemView **)entry) = selected;
    *quantity = 0;
    return 1;
}
}
