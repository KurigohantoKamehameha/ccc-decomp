#include "game/funcs.h"
#include "game/item_param.h"

extern "C" {
typedef struct Inv {
    unsigned int flags;
    int count;
} Inv;

typedef struct Save {
    char p[0xC4];
    Inv inv[1];
} Save;

extern Save g_Save;
extern int UseScope_Matches(int, int);

int Item_CountOwnedInCategory(int cat)
{
    int n = Item_Count();
    int i, k = 0;
    for (i = 0; i < n; i++) {
        ItemParam *e;
        if (g_Save.inv[i].count && (e = (ItemParam *)Item_GetByIndex(i)) && UseScope_Matches(cat, ((int *)e)[0x15]))
            k++;
    }
    return k;
}
}
