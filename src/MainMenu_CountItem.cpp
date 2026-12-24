#include "game/item_param.h"

extern "C" {
extern int Item_CountOwnedInCategory(int);
extern ItemParam *Item_GetOwnedInCategory(int, int, int *);

int MainMenu_CountItem(void *s, int kind, int id)
{
    int n = 0, count = Item_CountOwnedInCategory(2), i;
    for (i = 0; i < count; i++) {
        int owned = 0;
        ItemParam *item = Item_GetOwnedInCategory(i, 2, &owned);
        if (item && owned > 0 && item->category == kind && item->id == id)
            n++;
    }
    return n;
}
}
