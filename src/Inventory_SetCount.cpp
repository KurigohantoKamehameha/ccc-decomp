#include "game/inventory_funcs.h"
#include "game/item_param_funcs.h"

extern "C" {
typedef struct GE {
    int a;
    int b;
} GE;

typedef struct G {
    char p[0xC8];
    GE e[1];
} G;

extern G g_Save;

void Inventory_SetCount(int kind, int id, int v)
{
    int i = ItemParam_IndexOf(kind, id);
    if (i != -1)
        g_Save.e[i].a = v;
}
}
