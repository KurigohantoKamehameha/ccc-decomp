#include "game/inventory_funcs.h"
#include "game/item_param_funcs.h"
#include "game/save.h"

extern "C" {
typedef struct GE {
    int a;
    int b;
} GE;

typedef struct G {
    char p[0xC8];
    GE e[1];
} G;

void Inventory_SetCount(int kind, int id, int v)
{
    int i = ItemParam_IndexOf(kind, id);
    if (i != -1)
        ((G *)&g_Save)->e[i].a = v;
}
}
