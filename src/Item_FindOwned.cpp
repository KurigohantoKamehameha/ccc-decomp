#include "game/item_funcs.h"

extern "C" {
typedef struct Entry
{
    int group;
    int id;
} Entry;

int Item_FindOwned(int group, int id, const Entry **entry, int *quantity)
{
    const Entry *selected = (const Entry *)Item_Find(group, id);
    if (selected == 0) {
        *entry = selected;
        *quantity = 0;
        return 1;
    }

    const Entry *owned = 0;
    int count = 0;
    int length = Item_CountOwned();
    int index = 0;
    if (index < length) {
        do {
            if (Item_GetOwned(index, (const ItemParam **)&owned, &count) && selected->group == owned->group && selected->id == owned->id) {
                *entry = owned;
                *quantity = count;
                return 1;
            }
            ++index;
        } while (index < length);
    }

    *entry = selected;
    *quantity = 0;
    return 1;
}
}
