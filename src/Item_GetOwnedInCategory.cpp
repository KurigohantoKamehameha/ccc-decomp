#include "game/save.h"

extern "C" {
typedef struct Item
{
    char p[0x54];
    int kind;
} Item;

extern int Item_Count(void);
extern Item *Item_GetByIndex(int);
extern int UseScope_Matches(int, int);

void *Item_GetOwnedInCategory(int n, int category, int *count)
{
    int end = Item_Count();
    int i, k = 0;
    for (i = 0; i < end; i++) {
        if (g_Save.inv[i].count) {
            Item *item = Item_GetByIndex(i);
            if (item && UseScope_Matches(category, item->kind)) {
                if (k == n) {
                    if (count)
                        *count = g_Save.inv[i].count;
                    return item;
                }
                k++;
            }
        }
    }
    return 0;
}
}
