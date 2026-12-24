#include "game/item_funcs.h"
#include "game/item_param_funcs.h"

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

void *Item_GetInv(int kind, int id)
{
    int i = ItemParam_IndexOf(kind, id);
    if (i != -1)
        return &g_Save.inv[i];
    return 0;
}
}
