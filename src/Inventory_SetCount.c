#include "game/funcs.h"
typedef struct GE { int a; int b; } GE;
typedef struct G { char p[0xC8]; GE e[1]; } G;
extern G g_Save;
void Inventory_SetCount(int a, int b, int v)
{
    int i = ItemParam_IndexOf(a, b);
    if (i != -1) g_Save.e[i].a = v;
}
